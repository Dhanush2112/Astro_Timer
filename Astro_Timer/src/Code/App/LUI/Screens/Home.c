#include "common.h"

#include "HAL_LCD/HAL_LCD.h"
#include "HAL_RTC/HAL_RTC.h"

static uint8_t s_forceRefresh = 1U;
static uint8_t s_lastSecond = 0xFFU;

void LUI_Home_Init(void)
{
  s_forceRefresh = 1U;
  s_lastSecond = 0xFFU;
}

void LUI_Home_ForceRefresh(void)
{
  s_forceRefresh = 1U;
}

void LUI_Home_Task(void)
{
  HAL_RTC_DateTime_t now;
  HAL_LCD_Frame_t frame;
  uint8_t displayDay;

  if (HAL_RTC_GetDateTime(&now) == 0U)
  {
    return;
  }

  /*
    * Refresh once per second unless forced.
    */
  if ((s_forceRefresh == 0U) && (now.second == s_lastSecond))
  {
    return;
  }

  s_forceRefresh = 0U;
  s_lastSecond = now.second;

  HAL_LCD_ClearFrame(frame);

  /*
    * Show time HH:MM:ss
    */
  //LUI_SEG_Time_Write(frame, now.hour, now.minute, now.second);

  /*
    * RTC week convention:
    * 0 = Sunday
    * 1 = Monday
    * ...
    * 6 = Saturday
    *
    * LCD display convention:
    * 1 to 7
    */
  displayDay = (uint8_t)(now.week + 1U);

  if (displayDay > 7U)
  {
      displayDay = 1U;
  }

  // LUI_SEG_DOW_Select(frame, displayDay);

  HAL_LCD_WriteFrame(frame);
}
