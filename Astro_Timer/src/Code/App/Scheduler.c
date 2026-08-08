/* Scheduler.c
 * Evaluates CfgDataStore rules, Astro times, and mode filters each minute tick
 * and drives HAL_GPIO channel outputs accordingly.
 */

#include "Scheduler.h"

void Scheduler_Init(void)
{
  /* placeholder */
}

void Scheduler_RunMinuteTick(void)
{
  /* TODO:
   *   1. Read current date/time from DateTime
   *   2. Read mode from ReadCfgDataStore
   *   3. If MODE_MANUAL  -> apply manual channel states, return
   *   4. If MODE_HOLIDAY -> suppress all switching, return
   *   5. Evaluate astro events (Astro_GetSunriseMinutes / Astro_GetSunsetMinutes)
   *      against ChannelAstroMode per channel
   *   6. Evaluate time programs from ReadCfgDataStore
   *   7. If MODE_RANDOM  -> apply random interval override
   *   8. Drive HAL_GPIO per resolved channel state
   */
}

void Scheduler_RunFiveSecondTick(void)
{
  GPIO_TOGGLE(RELAY1_PORT, RELAY1_PIN);
  GPIO_TOGGLE(RELAY2_PORT, RELAY2_PIN);
  // HAL_LCD_AllSegmentsToggle();
}
