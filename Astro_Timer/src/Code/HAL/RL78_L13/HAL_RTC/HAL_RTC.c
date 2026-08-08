#include "HAL_RTC.h"

#define RTCWEN_BIT        (0x80U) /* PER0 bit7 */
#define OSMC_WUTMMCK0_BIT (0x10U) /* 0 = fSUB, 1 = fIL */

#define RTCC0_RTCE_BIT (0x80U)
#define RTCC0_AMPM_BIT (0x08U)
#define RTCC0_CT_NONE  (0x00U)

#define RTCC1_WAFG_BIT  (0x10U)
#define RTCC1_RIFG_BIT  (0x08U)
#define RTCC1_RWST_BIT  (0x02U)
#define RTCC1_RWAIT_BIT (0x01U)

#define RTC_WAIT_TIMEOUT (60000UL)

static uint8_t Decimal_To_BCD(uint8_t value)
{
  uint8_t bcd;

  bcd = (uint8_t)(((value / 10U) << 4U) | (value % 10U));
  return bcd;
}

static uint8_t BCD_To_Decimal(uint8_t bcd)
{
  uint8_t dec;

  dec = (uint8_t)(((bcd >> 4U) * 10U) + (bcd & 0x0FU));
  return dec;
}

static void HAL_RTC_EnableRegisterAccess(void)
{
  PER0 |= RTCWEN_BIT;
}

static void HAL_RTC_DisableRegisterAccess(void)
{
  PER0 &= (uint8_t)~RTCWEN_BIT;
}

static void HAL_RTC_SetRWAIT(bool enable)
{
  uint8_t value;

  value = RTCC1;
  value |= (RTCC1_WAFG_BIT | RTCC1_RIFG_BIT);
  value &= (uint8_t)~0x04U; /* bit2 must be 0 */

  if (enable)
  {
    value |= RTCC1_RWAIT_BIT;
  }
  else
  {
    value &= (uint8_t)~RTCC1_RWAIT_BIT;
  }

  RTCC1 = value;
}

static bool HAL_RTC_WaitForRWST(bool expected_set)
{
  volatile uint32_t timeout;
  bool matched;

  timeout = RTC_WAIT_TIMEOUT;
  matched = false;

  while ((timeout != 0UL) && (matched == false))
  {
    timeout--;

    if (expected_set)
    {
      matched = ((RTCC1 & RTCC1_RWST_BIT) != 0U);
    }
    else
    {
      matched = ((RTCC1 & RTCC1_RWST_BIT) == 0U);
    }
  }

  return matched;
}

static void HAL_RTC_ShortDelayAfterStart(void)
{
  volatile uint16_t count;

  count = 2000U;
  while (count != 0U)
  {
    count--;
    NOP();
  }
}

static bool HAL_RTC_IsValidDateTime(const HAL_RTC_DateTime_t *date_time)
{
  bool is_valid;

  is_valid = true;

  if (date_time == NULL)
  {
    is_valid = false;
  }
  else
  {
    if (date_time->year > 99U)
    {
      is_valid = false;
    }
    if ((date_time->month < 1U) || (date_time->month > 12U))
    {
      is_valid = false;
    }
    if ((date_time->day < 1U) || (date_time->day > 31U))
    {
      is_valid = false;
    }
    if (date_time->week > 6U)
    {
      is_valid = false;
    }
    if (date_time->hour > 23U)
    {
      is_valid = false;
    }
    if (date_time->minute > 59U)
    {
      is_valid = false;
    }
    if (date_time->second > 59U)
    {
      is_valid = false;
    }
  }

  return is_valid;
}

void HAL_RTC_Init(const HAL_RTC_DateTime_t *initial_time)
{
  HAL_RTC_DateTime_t default_time;
  bool do_init;

  do_init = true;

  if (initial_time == NULL)
  {
    default_time.year = 26U;
    default_time.month = 1U;
    default_time.day = 1U;
    default_time.week = 4U;
    default_time.hour = 0U;
    default_time.minute = 0U;
    default_time.second = 0U;
    initial_time = &default_time;
  }

  if (HAL_RTC_IsValidDateTime(initial_time) == false)
  {
    do_init = false;
  }

  if (do_init)
  {
    OSMC &= (uint8_t)~OSMC_WUTMMCK0_BIT;

    HAL_RTC_EnableRegisterAccess();

    RTCC0 = RTCC0_AMPM_BIT | RTCC0_CT_NONE;
    RTCC1 = 0x00U;

    SEC = Decimal_To_BCD(initial_time->second);
    MIN = Decimal_To_BCD(initial_time->minute);
    HOUR = Decimal_To_BCD(initial_time->hour);
    WEEK = Decimal_To_BCD(initial_time->week);
    DAY = Decimal_To_BCD(initial_time->day);
    MONTH = Decimal_To_BCD(initial_time->month);
    YEAR = Decimal_To_BCD(initial_time->year);

    SUBCUD = 0x0020U;

    RTCIF = 0U;
    RTITIF = 0U;
    RTCMK = 1U;
    RTITMK = 1U;

    RTCC0 = (RTCC0_RTCE_BIT | RTCC0_AMPM_BIT | RTCC0_CT_NONE);

    HAL_RTC_ShortDelayAfterStart();
    HAL_RTC_DisableRegisterAccess();
  }
}

bool HAL_RTC_SetDateTime(const HAL_RTC_DateTime_t *date_time)
{
  bool success;
  bool rtc_running;
  bool result;

  success = HAL_RTC_IsValidDateTime(date_time);
  result = false;

  if (success)
  {
    RTCMK = 1U;
    HAL_RTC_EnableRegisterAccess();

    rtc_running = ((RTCC0 & RTCC0_RTCE_BIT) != 0U);

    if (rtc_running)
    {
      HAL_RTC_SetRWAIT(true);
      success = HAL_RTC_WaitForRWST(true);
    }

    if (success)
    {
      SEC = Decimal_To_BCD(date_time->second);
      MIN = Decimal_To_BCD(date_time->minute);
      HOUR = Decimal_To_BCD(date_time->hour);
      WEEK = Decimal_To_BCD(date_time->week);
      DAY = Decimal_To_BCD(date_time->day);
      MONTH = Decimal_To_BCD(date_time->month);
      YEAR = Decimal_To_BCD(date_time->year);

      if (rtc_running)
      {
        HAL_RTC_SetRWAIT(false);
        success = HAL_RTC_WaitForRWST(false);
      }
    }

    if (success)
    {
      RTCC1 &= (uint8_t) ~(RTCC1_WAFG_BIT | RTCC1_RIFG_BIT);
      RTCIF = 0U;
      result = true;
    }

    HAL_RTC_DisableRegisterAccess();
  }

  return result;
}

bool HAL_RTC_GetDateTime(HAL_RTC_DateTime_t *date_time)
{
  uint8_t sec_bcd;
  uint8_t min_bcd;
  uint8_t hour_bcd;
  uint8_t week_bcd;
  uint8_t day_bcd;
  uint8_t month_bcd;
  uint8_t year_bcd;
  bool success;
  bool result;

  sec_bcd = 0U;
  min_bcd = 0U;
  hour_bcd = 0U;
  week_bcd = 0U;
  day_bcd = 0U;
  month_bcd = 0U;
  year_bcd = 0U;

  success = (date_time != NULL);
  result = false;

  if (success)
  {
    HAL_RTC_EnableRegisterAccess();

    success = ((RTCC0 & RTCC0_RTCE_BIT) != 0U);

    if (success)
    {
      HAL_RTC_SetRWAIT(true);
      success = HAL_RTC_WaitForRWST(true);
    }

    if (success)
    {
      sec_bcd = SEC;
      min_bcd = MIN;
      hour_bcd = HOUR;
      week_bcd = WEEK;
      day_bcd = DAY;
      month_bcd = MONTH;
      year_bcd = YEAR;

      HAL_RTC_SetRWAIT(false);
      success = HAL_RTC_WaitForRWST(false);
    }

    HAL_RTC_DisableRegisterAccess();

    if (success)
    {
      date_time->second = BCD_To_Decimal((uint8_t)(sec_bcd & 0x7FU));
      date_time->minute = BCD_To_Decimal((uint8_t)(min_bcd & 0x7FU));
      date_time->hour = BCD_To_Decimal((uint8_t)(hour_bcd & 0x3FU));
      date_time->week = BCD_To_Decimal((uint8_t)(week_bcd & 0x07U));
      date_time->day = BCD_To_Decimal((uint8_t)(day_bcd & 0x3FU));
      date_time->month = BCD_To_Decimal((uint8_t)(month_bcd & 0x1FU));
      date_time->year = BCD_To_Decimal(year_bcd);
      result = true;
    }
  }

  return result;
}
