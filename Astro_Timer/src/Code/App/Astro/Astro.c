/* Astro/Astro.c
 *
 * ------------------------------------------------------------------------------
 *
 * Author: Loga Subramanian
 *
 * Implementation of the NOAA Solar Calculator (Meeus-based)
 *
 * Year: 2026
 *
 * ------------------------------------------------------------------------------
 */

#include "Astro.h"

// -------------------------------------------------------------------------
// Module constants
// -------------------------------------------------------------------------

// Solar horizon: 90° geometric + 0.5667° refraction + 0.2665° disc
#define SOLAR_HORIZON_IN_DEG (90.833f)

// Julian Day Number for the standard astronomical reference epoch (2000-Jan-01 noon)
#define JDN_OF_J2000 ((int32_t)2451545)

// Number of days in one Julian century
#define DAYS_PER_JULIAN_CENTURY (36525.0f)

// Maximum minutes in a day
#define MAX_MINS_IN_DAY ((int32_t)1439)

// Default sunrise/sunset
#define DEFAULT_SUNRISE_MINUTES (360U)   // 06:00
#define DEFAULT_SUNSET_MINUTES  (1080U)  // 18:00

// Julian Day Number integer algorithm constants (proleptic Gregorian calendar)
// floor(365.25 * n)  == (JDN_DAYS_PER_4_YEARS * n) / 4  for positive n
// floor(30.6001 * n) == (JDN_MONTH_SCALE_NUM   * n) / JDN_MONTH_SCALE_DEN  for positive n
#define JDN_DAYS_PER_4_YEARS ((int32_t)1461)    // 4 * 365 + 1: days in a 4-year Julian cycle
#define JDN_YEAR_BASE_OFFSET ((int32_t)4716)    // Julian calendar year epoch offset
#define JDN_MONTH_SCALE_NUM  ((int32_t)306001)  // floor(30.6001 * 10000), month factor numerator
#define JDN_MONTH_SCALE_DEN  ((int32_t)10000)   // month factor denominator
#define JDN_DAY_OFFSET       ((int32_t)1524)    // Julian Day base offset

// Geometric Mean Longitude of the Sun (degrees)
// Geometric Mean Longitude = GML
#define GML_AT_EPOCH              (280.46646f)    // L0 at J2000.0 epoch
#define GML_RATE_PER_JC           (36000.76983f)  // L0 rate per Julian century
#define GML_SCND_ORD_CRCT_CEN_SQR (0.0003032f)    // L0 second-order correction per century^2

// Step 3: Geometric Mean Anomaly of the Sun (degrees)
// Geometric Mean AN
#define GMA_AT_EPOCH              (357.52911f)    // M at J2000.0 epoch
#define GMA_RATE_PER_JC           (35999.05029f)  // M rate per Julian century
#define GMA_SCND_ORD_CRCT_CEN_SQR (0.0001537f)    // M second-order correction per century^2

// Step 4: Earth's orbital eccentricity (dimensionless)
#define EOE_AT_EPOCH               (0.016708634f)   // e at J2000.0 epoch
#define EOE_FIRST_ORD_RATE_PER_CEN (0.000042037f)   // e first-order rate per century
#define EOE_SCND_ORD_CRCT_CEN_SQR  (0.0000001267f)  // e second-order correction per century^2

// Step 5: Sun's Equation of Center coefficients (degrees)
#define EOC_FHA_AT_EPOCH           (1.914602f)  // first harmonic amplitude at J2000.0 epoch
#define EOC_FH_FO_RATE_PER_CEN     (0.004817f)  // first harmonic first-order rate per century
#define EOC_FH_SO_RATE_PER_CEN_SQR (0.000014f)  // first harmonic second-order rate per century^2
#define EOC_SHA_AT_EPOCH           (0.019993f)  // second harmonic amplitude at J2000.0 epoch
#define EOC_SH_FO_RATE_PER_CEN     (0.000101f)  // second harmonic first-order rate per century
#define EOC_THA                    (0.000289f)  // third harmonic amplitude

// Step 6: Moon's ascending node longitude (degrees)
#define OMEGA_AT_EPOCH (125.04f)    // ascending node at J2000.0 epoch
#define OMEGA_PER_JC   (1934.136f)  // ascending node rate per Julian century

// Step 6: Apparent Longitude aberration/nutation corrections (degrees)
#define SOLAR_ABERRATION    (0.00569f)  // solar aberration correction
#define NUTATION_CRCT_COEFF (0.00478f)  // nutation correction coefficient

// Step 7: Mean Obliquity of the Ecliptic (degrees / arc-minutes / arc-seconds)
#define MEAN_OBL_AT_EPOCH_DEG      (23.0f)      // mean obliquity at epoch in degrees
#define MEAN_OBL_AT_EPOCH_ARCMIN   (26.0f)      // mean obliquity at epoch in arc-minutes
#define MEAN_OBL_AT_EPOCH_ARCSEC   (21.448f)    // mean obliquity at epoch in arc-seconds
#define FO_RATE_PER_CEN_ARCSEC     (46.8150f)   // arc-seconds first-order rate per century
#define SO_RATE_PER_CEN_SQR_ARCSEC (0.05620f)   // arc-seconds second-order rate per century^2
#define TO_RATE_PER_CEN_CUB_ARCSEC (0.001813f)  // arc-seconds third-order rate per century^3
#define OBL_NUTATION               (0.00256f)  // nutation correction to corrected obliquity (degrees)
#define ARCMIN_PER_DEG             (60.0f)  // arc-minutes per degree (also arc-seconds per arc-minute)

// Step 9: Equation of Time harmonic scale factors
#define EOT_MIN_PER_DEG   (4.0f)   // minutes of time per degree (360° / 24 h = 4 min/°)
#define EOT_ECC_FO_COEFF  (2.0f)   // eccentricity first-order term coefficient
#define EOT_ECC_SO_COEFF  (4.0f)   // eccentricity second-order term coefficient
#define EOT_OBL_SQR_COEFF (0.5f)   // obliquity-squared term coefficient
#define EOT_ECC_SQR_COEFF (1.25f)  // eccentricity-squared term coefficient

// Step 11: Solar noon and rise/set time conversion
#define SOLAR_NOON_BASE_MIN       (720.0f)  // 12:00 noon expressed in minutes from midnight
#define MINUTES_PER_DEG_LONGITUDE (4.0f)    // 4 min per degree of longitude (360° in 1440 min)
#define MINUTES_PER_HOUR          (60.0f)   // minutes per hour (for timezone offset conversion)

// -------------------------------------------------------------------------
// Module-private type: shared NOAA algorithm intermediate results.
// Computed once per call to Astro_UpdateForDate() and passed by pointer
// to both ComputeSolarDeclination() and ComputeEquationOfTime() so that
// Steps 2–7 are evaluated exactly once per date update.
// -------------------------------------------------------------------------
typedef struct
{
  float32_t mean_longitude_deg;       // Step 2: geometric mean longitude of the Sun
  float32_t mean_anomaly_deg;         // Step 3: geometric mean anomaly of the Sun
  float32_t orbit_eccentricity;       // Step 4: eccentricity of Earth's orbit
  float32_t ascending_node_deg;       // Step 6: Moon's ascending node longitude
  float32_t corrected_obliquity_deg;  // Step 7: corrected obliquity of the ecliptic
} NOAA_Data;

// -------------------------------------------------------------------------
// Variables.
// -------------------------------------------------------------------------
static float32_t g_Latitude = 0.0f;
static float32_t g_Longitude = 0.0f;
static int8_t g_Timezone = 0;
static uint16_t g_SunriseMinutes = DEFAULT_SUNRISE_MINUTES;
static uint16_t g_SunsetMinutes = DEFAULT_SUNSET_MINUTES;

//----------------------------------------------------------------------------------------------
// deg2rad - Converts degrees to radians
//
// Parameters:
//   deg - Angle in degrees
//
// Returns: Angle in radians
//
static inline float32_t deg2rad(float32_t deg)
{
  float32_t retval = deg * (float32_t)(3.14159265358979323846 / 180.0);
  return retval;
}

//----------------------------------------------------------------------------------------------
// rad2deg - Converts radians to degrees
//
// Parameters:
//   rad - Angle in radians
//
// Returns: Angle in degrees
//
static inline float32_t rad2deg(float32_t rad)
{
  float32_t retval = rad * (float32_t)(180.0 / 3.14159265358979323846);
  return retval;
}

//----------------------------------------------------------------------------------------------
// Computes Julian Day Number for noon of the given date
//
// Parameters:
//   year  - 4-digit calendar year (recommended range: 1950–2050)
//   month - Month of year, 1–12
//   day   - Day of month, 1–31
//
// Returns: Julian Day Number for noon of the given date
//
static int32_t ComputeJulianDayNumber(uint16_t year, uint8_t month, uint8_t day)
{
  int32_t adjusted_year;
  int32_t adjusted_month;
  int32_t century;
  int32_t gregorian_correction;
  int32_t julian_day_number;

  // Treat January and February as months 13 and 14 of the previous year
  if (month <= (uint8_t)2U)
  {
    adjusted_year = (int32_t)year - (int32_t)1;
    adjusted_month = (int32_t)month + (int32_t)12;
  }
  else
  {
    adjusted_year = (int32_t)year;
    adjusted_month = (int32_t)month;
  }

  century = adjusted_year / (int32_t)100;
  gregorian_correction = (int32_t)2 - century + (century / (int32_t)4);

  // floor(365.25 * n)  == (1461 * n) / 4          for positive integer n
  // floor(30.6001 * n) == (306001 * n) / 10000    for positive integer n
  julian_day_number = (JDN_DAYS_PER_4_YEARS * (adjusted_year + JDN_YEAR_BASE_OFFSET)) / (int32_t)4
                      + (JDN_MONTH_SCALE_NUM * (adjusted_month + (int32_t)1)) / JDN_MONTH_SCALE_DEN
                      + (int32_t)day + gregorian_correction - JDN_DAY_OFFSET;

  return julian_day_number;
}

//----------------------------------------------------------------------------------------------
// Converts a Julian Day Number to Julian Century T (J2000.0 epoch)
//
// Parameters:
//   jdn - Julian Day Number
//
// Returns: Julian Century T relative to J2000.0
//
static float32_t ConvertJulianDay2JulianCentury(int32_t jdn)
{
  float32_t retval = (float32_t)(jdn - JDN_OF_J2000) / DAYS_PER_JULIAN_CENTURY;
  return retval;
}

//----------------------------------------------------------------------------------------------
// Reduces an angle to [0°, 360°) using fmodf
//
// Parameters:
//   deg - Angle in degrees (any value)
//
// Returns: Equivalent angle in the range [0°, 360°)
//
static float32_t AngleCorrection(float32_t deg)
{
  float32_t normalized_deg = fmodf(deg, 360.0f);
  if (normalized_deg < 0.0f)
  {
    normalized_deg += 360.0f;
  }
  assert((normalized_deg >= 0.0f) && (normalized_deg < 360.0f));
  return normalized_deg;
}

//----------------------------------------------------------------------------------------------
// Rounds and clamps a minute value to [0, 1439]
//
// Parameters:
//   minutes - Time in minutes from midnight
//
// Returns: Rounded and clamped value
//
static uint16_t ClampMinutes(float32_t minutes)
{
  int32_t rounded_minutes = (int32_t)roundf(minutes);

  if (rounded_minutes < (int32_t)0)
  {
    rounded_minutes = (int32_t)0;
  }
  else if (rounded_minutes > MAX_MINS_IN_DAY)
  {
    rounded_minutes = MAX_MINS_IN_DAY;
  }
  else
  {
    // Value already within [0, 1439];
  }

  assert((rounded_minutes >= (int32_t)0) && (rounded_minutes <= MAX_MINS_IN_DAY));
  return (uint16_t)rounded_minutes;
}

//----------------------------------------------------------------------------------------------
// Initialises the module; resets sunrise/sunset to safe defaults and clears location
//
// Parameters: None
//
// Returns: None
//
void Astro_Init(void)
{
  g_Latitude = 0.0f;
  g_Longitude = 0.0f;
  g_Timezone = 0;
  g_SunriseMinutes = DEFAULT_SUNRISE_MINUTES;
  g_SunsetMinutes = DEFAULT_SUNSET_MINUTES;
}

//----------------------------------------------------------------------------------------------
// Stores the observer location and UTC offset for subsequent calculations
//
// Does not trigger a recalculation; the new location takes effect on the next
// Astro_UpdateForDate() call.
//
// Parameters:
//   latitude  - Observer latitude in degrees, -90.0 (South) to +90.0 (North)
//   longitude - Observer longitude in degrees, -180.0 (West) to +180.0 (East)
//   timezone  - UTC offset in whole hours, -12 to +14
//
// Returns: None
//
// TODO: Add input range validation once the system-level error-handling strategy is decided.
//
void Astro_SetLocation(float32_t latitude, float32_t longitude, int8_t timezone)
{
  g_Latitude = latitude;
  g_Longitude = longitude;
  g_Timezone = timezone;
}

//----------------------------------------------------------------------------------------------
// ComputeGeometricMeanLongitude - Computes the geometric mean longitude of the Sun (Step 2)
//
// Parameters:
//   julian_century - Julian century T relative to J2000.0
//
// Returns: Geometric mean longitude in degrees, reduced to [0°, 360°)
//
static float32_t ComputeGeometricMeanLongitude(float32_t julian_century)
{
  float32_t jc_squared = julian_century * julian_century;
  float32_t retval = AngleCorrection(GML_AT_EPOCH + (GML_RATE_PER_JC * julian_century)
                                     + (GML_SCND_ORD_CRCT_CEN_SQR * jc_squared));
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeGeometricMeanAnomaly - Computes the geometric mean anomaly of the Sun (Step 3)
//
// Parameters:
//   julian_century - Julian century T relative to J2000.0
//
// Returns: Geometric mean anomaly in degrees, reduced to [0°, 360°)
//
static float32_t ComputeGeometricMeanAnomaly(float32_t julian_century)
{
  float32_t jc_squared = julian_century * julian_century;
  float32_t retval = AngleCorrection(GMA_AT_EPOCH + (GMA_RATE_PER_JC * julian_century)
                                     - (GMA_SCND_ORD_CRCT_CEN_SQR * jc_squared));
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeOrbitEccentricity - Computes the eccentricity of Earth's orbit (Step 4)
//
// Parameters:
//   julian_century - Julian century T relative to J2000.0
//
// Returns: Orbit eccentricity (dimensionless)
//
static float32_t ComputeOrbitEccentricity(float32_t julian_century)
{
  float32_t jc_squared = julian_century * julian_century;
  float32_t retval = EOE_AT_EPOCH - (EOE_FIRST_ORD_RATE_PER_CEN * julian_century)
                     - (EOE_SCND_ORD_CRCT_CEN_SQR * jc_squared);
  // Earth's orbital eccentricity is strictly positive for all dates in the valid range
  assert(retval > 0.0f);
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeAscendingNodeDeg - Computes the longitude of the Moon's ascending node (Step 6)
//
// Parameters:
//   julian_century - Julian century T relative to J2000.0
//
// Returns: Ascending node longitude in degrees
//
static float32_t ComputeAscendingNodeDeg(float32_t julian_century)
{
  float32_t retval = OMEGA_AT_EPOCH - (OMEGA_PER_JC * julian_century);
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeCorrectedObliquity - Computes the corrected obliquity of the ecliptic (Step 7)
//
// Parameters:
//   julian_century    - Julian century T relative to J2000.0
//   ascending_node_deg - Ascending node longitude in degrees (from ComputeAscendingNodeDeg)
//
// Returns: Corrected obliquity of the ecliptic in degrees
//
static float32_t ComputeCorrectedObliquity(float32_t julian_century, float32_t ascending_node_deg)
{
  float32_t obliquity_arc_seconds =
    MEAN_OBL_AT_EPOCH_ARCSEC
    - (julian_century
       * (FO_RATE_PER_CEN_ARCSEC
          + (julian_century
             * (SO_RATE_PER_CEN_SQR_ARCSEC - (julian_century * TO_RATE_PER_CEN_CUB_ARCSEC)))));
  float32_t mean_obliquity_deg =
    MEAN_OBL_AT_EPOCH_DEG
    + (MEAN_OBL_AT_EPOCH_ARCMIN + (obliquity_arc_seconds / ARCMIN_PER_DEG)) / ARCMIN_PER_DEG;
  float32_t retval = mean_obliquity_deg + (OBL_NUTATION * cosf(deg2rad(ascending_node_deg)));
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeSolarDeclination - Computes the solar declination angle for a given Julian century
//
// Executes NOAA algorithm steps 5, 6 (apparent longitude), and 8.
// Steps 2, 3, 6 (ascending node), and 7 are pre-computed in p.
//
// Parameters:
//   julian_century - Julian century T relative to J2000.0
//   p              - Pre-computed shared intermediates (steps 2, 3, 6, 7)
//
// Returns: Solar declination in degrees
//
static float32_t ComputeSolarDeclination(float32_t julian_century, const NOAA_Data *p)
{
  // Step 5: Sun's Equation of Center (degrees)
  float32_t jc_squared = julian_century * julian_century;
  float32_t mean_anomaly_rad = deg2rad(p->mean_anomaly_deg);

  float32_t eoc_term1 = (EOC_FHA_AT_EPOCH - (EOC_FH_FO_RATE_PER_CEN * julian_century)
                         - (EOC_FH_SO_RATE_PER_CEN_SQR * jc_squared))
                        * sinf(mean_anomaly_rad);
  float32_t eoc_term2 =
    (EOC_SHA_AT_EPOCH - (EOC_SH_FO_RATE_PER_CEN * julian_century)) * sinf(2.0f * mean_anomaly_rad);
  float32_t eoc_term3 = EOC_THA * sinf(3.0f * mean_anomaly_rad);

  float32_t equation_of_center_deg = eoc_term1 + eoc_term2 + eoc_term3;

  // Step 6: Apparent Longitude (degrees)
  float32_t true_longitude_deg = p->mean_longitude_deg + equation_of_center_deg;
  float32_t apparent_longitude_deg = true_longitude_deg - SOLAR_ABERRATION
                                     - (NUTATION_CRCT_COEFF * sinf(deg2rad(p->ascending_node_deg)));

  // Step 8: Solar Declination (degrees)
  // Product of two sinf() values is always in [-1, 1]; asinf() is well-defined
  float32_t sin_declination =
    sinf(deg2rad(p->corrected_obliquity_deg)) * sinf(deg2rad(apparent_longitude_deg));
  assert((sin_declination >= -1.0f) && (sin_declination <= 1.0f));
  float32_t retval = rad2deg(asinf(sin_declination));
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeEquationOfTime - Computes the equation of time for a given Julian century
//
// Executes NOAA algorithm step 9.
// Steps 2, 3, 4, 6, and 7 are pre-computed in p.
//
// Parameters:
//   p - Pre-computed shared intermediates (steps 2, 3, 4, 6, 7)
//
// Returns: Equation of time in minutes
//
static float32_t ComputeEquationOfTime(const NOAA_Data *p)
{
  float32_t mean_anomaly_rad = deg2rad(p->mean_anomaly_deg);

  // Step 9: Equation of Time (minutes)
  // obliquity_factor = tan^2(corrected_obliquity/2); value is bounded, no overflow
  float32_t obliquity_factor = tanf(deg2rad(p->corrected_obliquity_deg / 2.0f));
  obliquity_factor = obliquity_factor * obliquity_factor;

  float32_t eot_term1 = obliquity_factor * sinf(deg2rad(2.0f * p->mean_longitude_deg));
  float32_t eot_term2 = -EOT_ECC_FO_COEFF * p->orbit_eccentricity * sinf(mean_anomaly_rad);
  float32_t eot_term3 = EOT_ECC_SO_COEFF * p->orbit_eccentricity * obliquity_factor
                        * sinf(mean_anomaly_rad) * cosf(deg2rad(2.0f * p->mean_longitude_deg));
  float32_t eot_term4 = -EOT_OBL_SQR_COEFF * obliquity_factor * obliquity_factor
                        * sinf(deg2rad(4.0f * p->mean_longitude_deg));
  float32_t eot_term5 = -EOT_ECC_SQR_COEFF * p->orbit_eccentricity * p->orbit_eccentricity
                        * sinf(deg2rad(2.0f * p->mean_anomaly_deg));

  float32_t retval =
    EOT_MIN_PER_DEG * rad2deg(eot_term1 + eot_term2 + eot_term3 + eot_term4 + eot_term5);
  return retval;
}

//----------------------------------------------------------------------------------------------
// ComputeSunriseHourAngle - Computes the sunrise/sunset hour angle for a given location
//
// At ±90° latitude cosf(latitude) is near zero; IEEE 754 division produces ±infinity
// which correctly satisfies the polar condition check below, so no explicit
// division-by-zero guard is required.
//
// Parameters:
//   latitude_deg          - Observer latitude in degrees, -90.0 to +90.0
//   solar_declination_deg - Solar declination in degrees
//   hour_angle_deg        - Output: hour angle in degrees (valid only when false is returned)
//
// Returns: true if a polar condition exists (no sunrise or no sunset), false otherwise
//
static bool ComputeSunriseHourAngle(float32_t latitude_deg,
                                    float32_t solar_declination_deg,
                                    float32_t *hour_angle_deg)
{
  float32_t cosine_latitude = cosf(deg2rad(latitude_deg));
  float32_t cosine_declination = cosf(deg2rad(solar_declination_deg));
  float32_t cosine_horizon = cosf(deg2rad(SOLAR_HORIZON_IN_DEG));
  float32_t sine_lat = sinf(deg2rad(latitude_deg));
  float32_t sine_decl = sinf(deg2rad(solar_declination_deg));
  float32_t cosine_hour_angle =
    (cosine_horizon - (sine_lat * sine_decl)) / (cosine_latitude * cosine_declination);

  // Outside [-1, 1]: polar night (> 1) or polar day (< -1)
  bool retval = (cosine_hour_angle > 1.0f) || (cosine_hour_angle < -1.0f);

  if (!retval)
  {
    // cosine_hour_angle is in [-1, 1]; acosf() is well-defined
    *hour_angle_deg = rad2deg(acosf(cosine_hour_angle));  // 0° < result < 180°
  }

  return retval;
}

//----------------------------------------------------------------------------------------------
// Astro_UpdateForDate - Runs the NOAA solar calculation for the given date
//
// Uses the stored location set by Astro_SetLocation(). If Astro_SetLocation() has not been
// called, defaults of 0°N, 0°E, UTC+0 are used. Results are stored internally and retrieved
// via Astro_GetSunriseMinutes() / Astro_GetSunsetMinutes().
//
// Parameters:
//   year  - 4-digit calendar year (recommended range: 1950–2050)
//   month - Month of year, 1–12
//   day   - Day of month, 1–31
//
// Returns: None
//
void Astro_UpdateForDate(uint16_t year, uint8_t month, uint8_t day)
{
  int32_t julian_day_number = ComputeJulianDayNumber(year, month, day);
  float32_t julian_century = ConvertJulianDay2JulianCentury(julian_day_number);

  // Compute Steps 2–7 once; both ComputeSolarDeclination() and
  // ComputeEquationOfTime() consume these values without recomputing them.
  NOAA_Data data;
  data.mean_longitude_deg = ComputeGeometricMeanLongitude(julian_century);
  data.mean_anomaly_deg = ComputeGeometricMeanAnomaly(julian_century);
  data.orbit_eccentricity = ComputeOrbitEccentricity(julian_century);
  data.ascending_node_deg = ComputeAscendingNodeDeg(julian_century);
  data.corrected_obliquity_deg = ComputeCorrectedObliquity(julian_century, data.ascending_node_deg);

  float32_t solar_declination_deg = ComputeSolarDeclination(julian_century, &data);
  float32_t equation_of_time_min = ComputeEquationOfTime(&data);

  float32_t hour_angle_deg = 0.0f;
  bool is_polar = ComputeSunriseHourAngle(g_Latitude, solar_declination_deg, &hour_angle_deg);

  if (is_polar)
  {
    g_SunriseMinutes = ASTRO_SUNRISE_NONE;
    g_SunsetMinutes = ASTRO_SUNSET_NONE;
  }
  else
  {
    float32_t solar_noon_utc_min =
      SOLAR_NOON_BASE_MIN - (MINUTES_PER_DEG_LONGITUDE * g_Longitude) - equation_of_time_min;
    float32_t timezone_offset_min = (float32_t)g_Timezone * MINUTES_PER_HOUR;

    g_SunriseMinutes =
      ClampMinutes(solar_noon_utc_min - (MINUTES_PER_DEG_LONGITUDE * hour_angle_deg)
                   + timezone_offset_min);
    g_SunsetMinutes = ClampMinutes(solar_noon_utc_min + (MINUTES_PER_DEG_LONGITUDE * hour_angle_deg)
                                   + timezone_offset_min);
  }
}

//----------------------------------------------------------------------------------------------
// Returns the sunrise time from the most recent Astro_UpdateForDate()
//
// Parameters: None
//
// Returns: Sunrise time in local minutes from midnight, 0–1439.
//          Returns ASTRO_SUNRISE_NONE (0xFFFF) if the sun does not rise on that date.
//
uint16_t Astro_GetSunriseMinutes(void)
{
  uint16_t retval = g_SunriseMinutes;
  return retval;
}

//----------------------------------------------------------------------------------------------
// Returns the sunset time from the most recent Astro_UpdateForDate()
//
// Parameters: None
//
// Returns: Sunset time in local minutes from midnight, 0–1439.
//          Returns ASTRO_SUNSET_NONE (0xFFFF) if the sun does not set on that date.
//
uint16_t Astro_GetSunsetMinutes(void)
{
  uint16_t retval = g_SunsetMinutes;
  return retval;
}
