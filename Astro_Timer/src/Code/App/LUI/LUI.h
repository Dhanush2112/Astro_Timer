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

#include "CfgDataStore/ParameterBlockTypes.h"


/* =========================================================================
 * Home screen data
 * ========================================================================= */

typedef struct
{
  /* --- Item 13: Time display ------------------------------------------- */
  uint8_t hour;   /* 0–23 (always stored in 24 h internally) */
  uint8_t minute; /* 0–59                                    */
  bool colon_on;  /* false during the OFF half of 1 s blink  */
  bool fmt_24h;   /* true = 24 h display, false = 12 h       */

  /* --- Item 9: Day of week -------------------------------------------- */
  uint8_t day_of_week; /* 1 = Monday … 7 = Sunday                 */

  /* --- Item 17: Operating mode ---------------------------------------- */
  OperatingMode_t mode;

  /* --- Items 10/11: Channel relay state -------------------------------- */
  bool ch1_output_on;
  bool ch2_output_on;

  /* --- Items 10/11: Channel astronomical switching configuration -------- */
  ChannelMode_t ch1_astro_mode; /* DISABLED / SUNSET_ON / SUNRISE_ON      */
  ChannelMode_t ch2_astro_mode;

  /* --- Item 19: Weekday program masks ---------------------------------- */
  /* Bit 0 = Monday … Bit 6 = Sunday.  Set = ≥1 daily program on that day. */
  uint8_t ch1_week_mask;
  uint8_t ch2_week_mask;

  /* --- Items 10/11: Time-program active flag --------------------------- */
  bool ch1_prog_active;
  bool ch2_prog_active;

  /* --- Item 12: Calendar / setting-menu context icon ------------------- */
  bool calendar_icon;
} HomeScreenData_t;

/* =========================================================================
 * Public API
 * ========================================================================= */

/* Initialise display and input peripherals via HAL_LCD / HAL_GPIO. */
void LUI_Init(void);

/* Call from the main loop on every iteration.
 * Collects application state, rebuilds HomeScreenData_t, and re-renders the
 * active screen. */
void LUI_Poll(void);

/* Render a single home-screen frame from a pre-populated snapshot.
 * Calls HAL_LCD_SetSegment / HAL_LCD_SetTimeDigit, then HAL_LCD_Update.
 * LUI_Poll() calls this internally; it is also exposed for direct use in
 * test code. */
void LUI_HomeScreen_Render(HomeScreenData_t const *pData);

#endif /* LUI_H */
