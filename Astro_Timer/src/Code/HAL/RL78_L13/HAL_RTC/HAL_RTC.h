#ifndef HAL_RTC_H
#define HAL_RTC_H

#include "HAL_Common.h"

typedef struct
{
  uint8_t year;   /* 0..99 */
  uint8_t month;  /* 1..12 */
  uint8_t day;    /* 1..31 */
  uint8_t week;   /* 0..6 */
  uint8_t hour;   /* 0..23 */
  uint8_t minute; /* 0..59 */
  uint8_t second; /* 0..59 */
} HAL_RTC_DateTime_t;

void HAL_RTC_Init(const HAL_RTC_DateTime_t *initial_time);
bool HAL_RTC_SetDateTime(const HAL_RTC_DateTime_t *date_time);
bool HAL_RTC_GetDateTime(HAL_RTC_DateTime_t *date_time);

#endif /* HAL_RTC_H */
