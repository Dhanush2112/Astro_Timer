/* DateTime.c
 * Date and time implementation.
 * Delegates to HAL_RTC for hardware access; applies configured clock correction.
 */

#include "DateTime.h"

#include "HAL_RTC/HAL_RTC.h"


/* =========================================================================
 * Internal helpers
 * ========================================================================= */


/* =========================================================================
 * Public API
 * ========================================================================= */

void DateTime_Init(void)
{
  /* TODO: call HAL_RTC_Init() once HAL_RTC is implemented */
}

void DateTime_Get(int16_t *year,
                  uint8_t *month,
                  uint8_t *day,
                  uint8_t *hour,
                  uint8_t *minute,
                  uint8_t *second,
                  uint8_t *day_of_week)
{
}

void DateTime_Set(int16_t year,
                  uint8_t month,
                  uint8_t day,
                  uint8_t hour,
                  uint8_t minute,
                  uint8_t second,
                  uint8_t day_of_week)
{
}
