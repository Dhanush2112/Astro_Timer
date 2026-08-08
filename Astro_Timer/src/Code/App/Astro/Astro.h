/* Astro/Astro.h
 * 
 * ------------------------------------------------------------------------------
 *
 * Author: Loga Subramanian
 *
 * Header for Astro.c
 * 
 * Year: 2026
 *
 * ------------------------------------------------------------------------------
 */

#ifndef ASTRO_H
#define ASTRO_H

#include "common.h"

// Sentinel returned by the Get functions when no sunrise or sunset occurs
// on the given date (polar night / polar day).
// Value 0xFFFF is unambiguous because valid minutes are bounded to [0, 1439].
// Callers MUST check for this value before acting on the result.
#define ASTRO_SUNRISE_NONE ((uint16_t)0xFFFFU)
#define ASTRO_SUNSET_NONE  ((uint16_t)0xFFFFU)

void Astro_Init(void);
void Astro_SetLocation(float32_t latitude, float32_t longitude, int8_t timezone);
void Astro_UpdateForDate(uint16_t year, uint8_t month, uint8_t day);
uint16_t Astro_GetSunriseMinutes(void);
uint16_t Astro_GetSunsetMinutes(void);

#endif  // ASTRO_H
