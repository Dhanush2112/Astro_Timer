/* Test_Astro.c
 * Unit tests for the Astro module (sunrise/sunset calculation).
 */

#include "Test_Common.h"

#include "Astro/Astro.h"

TEST_GROUP(Astro);

TEST_SETUP(Astro)
{
  Astro_Init();
}

TEST_TEAR_DOWN(Astro)
{
}

TEST(Astro, DefaultValues)
{
  Astro_UpdateForDate(2026, 4, 9);
  int16_t sr = Astro_GetSunriseMinutes();
  int16_t ss = Astro_GetSunsetMinutes();
  /* NOAA-computed values for 0°N, 0°E, UTC+0 on 2026-04-09.
   * Solar horizon 90.833° gives hour_angle ≈ 90.84°; solar declination ≈ 7.5°.
   * sunrise = 358 (05:58 UTC), sunset = 1085 (18:05 UTC). */
  TEST_ASSERT_EQUAL_INT16(358, sr);
  TEST_ASSERT_EQUAL_INT16(1085, ss);
  TEST_ASSERT_TRUE(sr < ss);
}

TEST(Astro, PolarNight)
{
  /* 21 Dec 2026, northern Norway area: 70°N, 25°E, UTC+2.
   * Solar declination ≈ −23.4°.
   * cos_HA = (cos(90.833°) − sin(70°)·sin(−23.4°)) / (cos(70°)·cos(−23.4°)) ≈ +1.15 > 1.
   * Polar night: both sentinels must be returned. */
  Astro_SetLocation(70.0f, 25.0f, 2);
  Astro_UpdateForDate(2026, 12, 21);
  TEST_ASSERT_EQUAL_UINT16(ASTRO_SUNRISE_NONE, Astro_GetSunriseMinutes());
  TEST_ASSERT_EQUAL_UINT16(ASTRO_SUNSET_NONE, Astro_GetSunsetMinutes());
}

TEST(Astro, PolarDay)
{
  /* 21 Jun 2026, northern Norway area: 70°N, 25°E, UTC+2.
   * Solar declination ≈ +23.4°.
   * cos_HA = (cos(90.833°) − sin(70°)·sin(+23.4°)) / (cos(70°)·cos(+23.4°)) ≈ −1.24 < −1.
   * Polar day: both sentinels must be returned. */
  Astro_SetLocation(70.0f, 25.0f, 2);
  Astro_UpdateForDate(2026, 6, 21);
  TEST_ASSERT_EQUAL_UINT16(ASTRO_SUNRISE_NONE, Astro_GetSunriseMinutes());
  TEST_ASSERT_EQUAL_UINT16(ASTRO_SUNSET_NONE, Astro_GetSunsetMinutes());
}

TEST(Astro, JanuaryDate)
{
  /* 15 Jan 2026, Munich: 48.1°N, 11.6°E, UTC+1.
   * month=1 ≤ 2 exercises the Jan/Feb branch in ComputeJulianDayNumber.
   * NOAA reference: sunrise ≈ 07:59 local (479 min), sunset ≈ 16:47 local (1007 min). */
  Astro_SetLocation(48.1f, 11.6f, 1);
  Astro_UpdateForDate(2026, 1, 15);
  TEST_ASSERT_INT_WITHIN(3, 479, Astro_GetSunriseMinutes());
  TEST_ASSERT_INT_WITHIN(3, 1007, Astro_GetSunsetMinutes());
}

TEST(Astro, Pre2KYear)
{
  /* 15 Jun 1950, equator: 0°N, 0°E, UTC+0. T ≈ −0.497 (pre-J2000.0).
   * Negative T makes raw GML and GMA deeply negative; fmodf returns a
   * negative remainder, exercising the normalized_deg < 0 branch in
   * AngleCorrection. Normal sunrise/sunset expected. */
  Astro_SetLocation(0.0f, 0.0f, 0);
  Astro_UpdateForDate(1950, 6, 15);
  TEST_ASSERT_INT_WITHIN(3, 357, Astro_GetSunriseMinutes());
  TEST_ASSERT_INT_WITHIN(3, 1085, Astro_GetSunsetMinutes());
}

TEST(Astro, ClampSunrise)
{
  /* 2026-04-09, equator: 0°N, 0°E, UTC-12.
   * Raw sunrise = 358 - 720 = -362 min → ClampMinutes returns 0.
   * Exercises the rounded_minutes < 0 branch in ClampMinutes. */
  Astro_SetLocation(0.0f, 0.0f, -12);
  Astro_UpdateForDate(2026, 4, 9);
  TEST_ASSERT_EQUAL_UINT16(0, Astro_GetSunriseMinutes());
  TEST_ASSERT_INT_WITHIN(2, 365, Astro_GetSunsetMinutes());
}

TEST(Astro, ClampSunset)
{
  /* 2026-04-09, equator: 0°N, 0°E, UTC+14.
   * Raw sunset = 1085 + 840 = 1925 min → ClampMinutes returns 1439.
   * Exercises the rounded_minutes > 1439 branch in ClampMinutes. */
  Astro_SetLocation(0.0f, 0.0f, 14);
  Astro_UpdateForDate(2026, 4, 9);
  TEST_ASSERT_INT_WITHIN(2, 1198, Astro_GetSunriseMinutes());
  TEST_ASSERT_EQUAL_UINT16(1439, Astro_GetSunsetMinutes());
}

void RunAllTests(void)
{
  RUN_TEST_CASE(Astro, DefaultValues);
  RUN_TEST_CASE(Astro, PolarNight);
  RUN_TEST_CASE(Astro, PolarDay);
  RUN_TEST_CASE(Astro, JanuaryDate);
  RUN_TEST_CASE(Astro, Pre2KYear);
  RUN_TEST_CASE(Astro, ClampSunrise);
  RUN_TEST_CASE(Astro, ClampSunset);
}
