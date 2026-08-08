/* main.c
 * Platform entry point for RL78/L13 (R5F10WMG).
 * Initialises all hardware peripherals, then all application modules,
 * then runs the bare-metal main loop.
 *
 * Main loop behaviour
 * -------------------
 * The RTC fires a 1-minute periodic interrupt.  The ISR (rtc_periodic_isr
 * in HAL_RTC.c) calls HAL_RTC_MinuteCallback(), which sets g_OneMinuteFlag.
 * On each set of that flag the main loop:
 *   1. Runs the application scheduler tick (Astro calculations etc.)
 *   2. Calls LUI_Poll() to read the current time/config and refresh the LCD
 *
 * Initial display
 * ---------------
 * LUI_Poll() is also called once before entering the loop so the home
 * screen shows HH:MM immediately at power-on (defaults to 00:00 until the
 * RTC is set).
 */

#include "HAL_Common.h"
#include "iodefine.h"

#include "App/Astro/Astro.h"
#include "App/CfgDataStore/ParameterBlock.h"
#include "App/DateTime/DateTime.h"
#include "App/LUI/LUI.h"
#include "App/LUI/LUI_GlassMap.h"
#include "App/Scheduler.h"
#include "HAL_CLK/HAL_CLK.h"
#include "HAL_GPIO/HAL_GPIO.h"
#include "HAL_LCD/HAL_LCD.h"
#include "HAL_NVM/HAL_NVM.h"
#include "HAL_RTC/HAL_RTC.h"
#include "HAL_TMR/HAL_TMR.h"


/* Set to true by the RTC 1-minute periodic callback (called from ISR) */
static volatile bool g_OneMinuteFlag = false;

static volatile bool g_FiveSecondFlag = false;

/* Called from rtc_periodic_isr via HAL_RTC.c every 1 minute.
 * Non-weak override of the default stub in HAL_RTC.c. */
void HAL_RTC_MinuteCallback(void)
{
  g_OneMinuteFlag = true;
}

void HAL_TMR_5sCallback(void)
{
  g_FiveSecondFlag = true;
}

int main(void)
{
  /* --- Hardware initialisation ------------------------------------------ */
  __asm__("DI");  // Disable global interrupts

  HAL_CLK_Init();
  HAL_NVM_Init();
  HAL_TMR_Init(); /* starts 5-second timer interrupt */

  HAL_RTC_DateTime_t startTime;
  startTime.year = 26U;
  startTime.month = 7U;
  startTime.day = 14U;
  startTime.week = 2U;
  startTime.hour = 12U;
  startTime.minute = 38U;
  startTime.second = 48U;
  HAL_RTC_Init(&startTime); /* starts RTC */
  HAL_GPIO_Init();
  HAL_LCD_Init(); /* starts LCD mux timer */
  // LUI_Glass_ClearAllMapped();

  __asm__("EI");  // Enable global interrupts

  /* --- Application module initialisation --------------------------------- */
  ParameterBlock_Init(); /* loads config from NVM; defaults: Munich lat/lon */
  DateTime_Init();
  Astro_Init();
  Scheduler_Init();
  LUI_Time_Init();


  /* Render the home screen once at startup so the display shows 00:00
   * immediately rather than waiting for the first 1-minute tick. */
  // LUI_Task();

  /* --- Main loop --------------------------------------------------------- */
  while (1)
  {
    // LUI_Glass_DebugWalkAll(1000000UL);
    HAL_RTC_GetDateTime(&startTime);
    LUI_Time_WriteTime(startTime.hour, startTime.minute, startTime.second);
    //LUI_Time_Clear();

    /*SEG7 |= (uint8_t)0x10U;
    LUI_Time_DebugDelay(1000000UL);
    SEG7 &= (uint8_t)~0x10U;
    LUI_Time_DebugDelay(1000000UL);*/
    if (g_FiveSecondFlag)
    {
      g_FiveSecondFlag = false;

      //GPIO_TOGGLE(RELAY1_PORT, RELAY1_PIN);
      //GPIO_TOGGLE(RELAY2_PORT, RELAY2_PIN);
      //GPIO_TOGGLE(BACKLIGHT_PORT, BACKLIGHT_PIN);

      

      // HAL_LCD_AllSegmentsToggle();

      /* Run scheduled tasks that need to happen every 5 seconds */
      // Scheduler_RunFiveSecondTick();
    }
    // LUI_Task();


  }
}
