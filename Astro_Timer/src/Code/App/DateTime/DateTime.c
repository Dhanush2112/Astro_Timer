/* DateTime.c
 * Date and time implementation.
 * Delegates to HAL_RTC for hardware access; applies configured clock correction.
 */

#include "DateTime.h"

#include "HAL_RTC/HAL_RTC.h"


/* =========================================================================
 * Internal helpers
 * ========================================================================= */

/* Tomohiko Sakamoto's day-of-week algorithm.
 * Returns 1 = Monday … 7 = Sunday for any Gregorian date.
 * Used as a software fallback; the RL78 RTC WEEK register provides the same
 * value once HAL_RTC_GetTime is implemented. */
static uint8_t CalcDayOfWeek(int16_t year, uint8_t month, uint8_t day)
{
  static const uint8_t t[12] = {0u, 3u, 2u, 5u, 0u, 3u, 5u, 1u, 4u, 6u, 2u, 4u};
  int32_t y = (int32_t)year;
  if (month < 3u)
  {
    y--;
  }
  int32_t dow = (y + y / 4 - y / 100 + y / 400 + (int32_t)t[month - 1u] + (int32_t)day) % 7;
  if (dow < 0)
  {
    dow += 7;
  }
  /* Sakamoto: 0 = Sunday … 6 = Saturday — convert to 1 = Monday … 7 = Sunday */
  return (dow == 0) ? 7u : (uint8_t)dow;
}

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
  int16_t rtc_year = 2026;
  uint8_t rtc_month = 1u;
  uint8_t rtc_day = 1u;
  uint8_t rtc_hour = 0u;
  uint8_t rtc_minute = 0u;
  uint8_t rtc_second = 0u;
  uint8_t rtc_dow = 0u; /* 0 = not yet provided by hardware stub */

  HAL_RTC_GetTime(&rtc_year, &rtc_month, &rtc_day, &rtc_hour, &rtc_minute, &rtc_second, &rtc_dow);

  /* TODO: apply configured clock-correction offset to rtc_second */

  if (year)
    *year = rtc_year;
  if (month)
    *month = rtc_month;
  if (day)
    *day = rtc_day;
  if (hour)
    *hour = rtc_hour;
  if (minute)
    *minute = rtc_minute;
  if (second)
    *second = rtc_second;

  if (day_of_week)
  {
    /* Use the RTC WEEK register value when the HAL provides it (non-zero);
     * fall back to software computation from the date otherwise. */
    *day_of_week = (rtc_dow != 0u) ? rtc_dow : CalcDayOfWeek(rtc_year, rtc_month, rtc_day);
  }
}

void DateTime_Set(int16_t year,
                  uint8_t month,
                  uint8_t day,
                  uint8_t hour,
                  uint8_t minute,
                  uint8_t second,
                  uint8_t day_of_week)
{
  HAL_RTC_SetTime(year, month, day, hour, minute, second, day_of_week);
}
