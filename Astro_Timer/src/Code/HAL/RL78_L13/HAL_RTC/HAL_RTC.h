/* HAL_RTC.h
 * Hardware abstraction for the real-time clock peripheral.
 */

#ifndef HAL_RTC_H
#define HAL_RTC_H

#include "common.h"

void HAL_RTC_Init(void);

/* Callbacks — implement in the caller (main.c).
 * HAL_RTC_5sCallback  : called every 5 seconds from the interval timer ISR.
 * HAL_RTC_MinuteCallback : called every 1 minute from the RTC periodic interrupt. */
void HAL_RTC_5sCallback(void);
void HAL_RTC_MinuteCallback(void);
/* day_of_week: 1 = Monday … 7 = Sunday (mirrors the RL78 RTC WEEK register convention) */
void HAL_RTC_GetTime(int16_t *year,
                     uint8_t *month,
                     uint8_t *day,
                     uint8_t *hour,
                     uint8_t *minute,
                     uint8_t *second,
	                 uint8_t *day_of_week);
void HAL_RTC_SetTime(int16_t year,
                     uint8_t month,
                     uint8_t day,
                     uint8_t hour,
                     uint8_t minute,
                     uint8_t second,
	                 uint8_t day_of_week);

#endif /* HAL_RTC_H */
