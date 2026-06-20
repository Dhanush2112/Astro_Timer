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

#include "App/Astro/Astro.h"
#include "App/CfgDataStore/ParameterBlock.h"
#include "App/DateTime/DateTime.h"
#include "App/LUI/LUI.h"
#include "App/Scheduler.h"
#include "HAL_GPIO/HAL_GPIO.h"
#include "HAL_LCD/HAL_LCD.h"
#include "HAL_NVM/HAL_NVM.h"
#include "HAL_TMR/HAL_TMR.h"
#include "HAL_RTC/HAL_RTC.h"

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
  HAL_NVM_Init();
  HAL_TMR_Init(); /* starts 5-second timer interrupt */
  HAL_RTC_Init(); /* starts RTC + enables 1-minute periodic interrupt      */
  HAL_GPIO_Init();
  HAL_LCD_Init(); /* starts LCD mux timer */

  /* --- Application module initialisation --------------------------------- */
  ParameterBlock_Init(); /* loads config from NVM; defaults: Munich lat/lon */
  DateTime_Init();
  Astro_Init();
  Scheduler_Init();
  LUI_Init();

  /* Render the home screen once at startup so the display shows 00:00
   * immediately rather than waiting for the first 1-minute tick. */
  // LUI_Poll();

  /* --- Main loop --------------------------------------------------------- */
  while (1)
  {
    //if (g_OneMinuteFlag)
    //{
    //  g_OneMinuteFlag = false;

      /* Run scheduled tasks (Astro recalculation, output channel logic) */
    //  Scheduler_RunMinuteTick();

      /* Refresh the home screen with the updated time */
    //  LUI_Poll();
    //}

    if (g_FiveSecondFlag)
    {
      g_FiveSecondFlag = false;

      /* Run scheduled tasks that need to happen every 5 seconds */
      Scheduler_RunFiveSecondTick();
    }
  }
}
