/* LUI.h
 * Local User Interface API — display, buttons, and menu navigation.
 *
 * The home screen (default view) is rendered by LUI_HomeScreen_Render().
 * The caller assembles a HomeScreenData_t from current application state
 * and passes it in; this function translates it into HAL_LCD calls.
 *
 * See Docs/Design_LUI.md for the full home-screen segment map and data-flow
 * description.
 */

#ifndef LUI_H
#define LUI_H

#include "common.h"

void LUI_Time_Init(void);
void LUI_Time_Clear(void);

void LUI_Time_WriteTime(uint8_t hour, uint8_t minute, uint8_t second);
void LUI_Time_SetColon(uint8_t on);

/*
 * Reads RTC and updates time display once per second.
 * Call this from Home screen task or LUI_Task().
 */
void LUI_Time_Task(void);

/*
 * Debug helpers.
 */
void LUI_Time_DebugShow_08_08_08(void);
void LUI_Time_DebugWalkDigits(uint32_t delay_count);
void LUI_Time_DebugDelay(uint32_t delay_count);

#ifdef __cplusplus
}
#endif

#endif /* LUI_TIME_H */
