/* LUI.c
 * Local User Interface implementation.
 * Handles button input, display updates, and menu navigation.
 *
 * Current state: home-screen rendering is implemented; menu navigation and
 * button input are deferred (see Design_LUI.md open items).
 */

#include "LUI.h"
#include "HAL_LCD/HAL_LCD.h"
#include "DateTime/DateTime.h"
#include "CfgDataStore/ParameterBlock.h"

/* =========================================================================
 * Internal helpers
 * ========================================================================= */

/* Drive all seven day-of-week segments, lighting only the current day. */
static void render_day_of_week(uint8_t day_of_week)
{
    /* day_of_week: 1 = Monday … 7 = Sunday.
     * LCD_SEG_DOW_1 corresponds to Monday, so the segment index offset
     * from LCD_SEG_DOW_1 is (day_of_week - 1). */
    for (uint8_t d = 0u; d < 7u; d++)
    {
        HAL_LCD_SetSegment((LcdSegment_t)(LCD_SEG_DOW_1 + d),
                           (d == (day_of_week - 1u)));
    }
}

/* Drive all four mode segments, lighting only the active mode. */
static void render_mode(OperatingMode_t mode)
{
    HAL_LCD_SetSegment(LCD_SEG_MODE_AUTO,    (mode == MODE_AUTO));
    HAL_LCD_SetSegment(LCD_SEG_MODE_RANDOM,  (mode == MODE_RANDOM));
    HAL_LCD_SetSegment(LCD_SEG_MODE_HOLIDAY, (mode == MODE_HOLIDAY));
    HAL_LCD_SetSegment(LCD_SEG_MODE_MANUAL,  (mode == MODE_MANUAL));
}

/* Drive channel state segments for one channel.
 * on_seg / off_seg : the ON and OFF label segments for this channel.
 * astro_seg / prog_seg : the mode-icon segments. */
static void render_channel(LcdSegment_t on_seg, LcdSegment_t off_seg,
                            LcdSegment_t astro_seg, LcdSegment_t prog_seg,
                            bool output_on, ChannelMode_t astro_mode,
                            bool prog_active)
{
    HAL_LCD_SetSegment(on_seg,    output_on);
    HAL_LCD_SetSegment(off_seg,  !output_on);
    HAL_LCD_SetSegment(astro_seg, (astro_mode != CHANNEL_MODE_DISABLED));
    HAL_LCD_SetSegment(prog_seg,  prog_active);
}

/* Drive the seven weekday-program slots for one channel from a bitmask.
 * week_1_seg : the LCD_SEG_CH*_WEEK_1 segment for this channel.
 * week_mask  : bit 0 = Monday … bit 6 = Sunday. */
static void render_week_mask(LcdSegment_t week_1_seg, uint8_t week_mask)
{
    for (uint8_t d = 0u; d < 7u; d++)
    {
        HAL_LCD_SetSegment((LcdSegment_t)(week_1_seg + d),
                           ((week_mask >> d) & 0x01u) != 0u);
    }
}

/* Drive the large HH:MM time display. */
static void render_time(uint8_t hour, uint8_t minute, bool colon_on, bool fmt_24h)
{
    uint8_t display_hour = hour;

    if (!fmt_24h)
    {
        /* Convert 24 h to 12 h: 0 → 12, 13–23 → 1–11 */
        if (display_hour == 0u)
        {
            display_hour = 12u;
        }
        else if (display_hour > 12u)
        {
            display_hour = display_hour - 12u;
        }
        else
        {
            /* 1–12 unchanged */
        }
    }

    uint8_t hour_tens  = display_hour / 10u;
    uint8_t hour_units = display_hour % 10u;
    uint8_t min_tens   = minute / 10u;
    uint8_t min_units  = minute % 10u;

    /* In 12 h format, suppress the leading zero on the tens-of-hours digit */
    HAL_LCD_SetTimeDigit(LCD_DIGIT_HOUR_TENS,
                         (!fmt_24h && (hour_tens == 0u)) ? LCD_DIGIT_BLANK
                                                         : hour_tens);
    HAL_LCD_SetTimeDigit(LCD_DIGIT_HOUR_UNITS, hour_units);
    HAL_LCD_SetTimeDigit(LCD_DIGIT_MIN_TENS,   min_tens);
    HAL_LCD_SetTimeDigit(LCD_DIGIT_MIN_UNITS,  min_units);
    HAL_LCD_SetSegment(LCD_SEG_TIME_COLON, colon_on);
}

/* =========================================================================
 * Public API
 * ========================================================================= */

void LUI_Init(void)
{
    HAL_LCD_Init();
    /* TODO: initialise button input GPIO via HAL_GPIO */
}

void LUI_Poll(void)
{
    /* TODO: scan buttons and drive menu state machine */

    HomeScreenData_t data;
    (void)memset(&data, 0, sizeof(data));

    /* --- Time and date from RTC ----------------------------------------- */
    {
        int16_t year;
        uint8_t month, day, second;
        DateTime_Get(&year, &month, &day,
                     &data.hour, &data.minute, &second,
                     &data.day_of_week);
        (void)year; (void)month; (void)day; (void)second;
    }

    /* --- Operating mode from CfgDataStore -------------------------------- */
    (void)ParameterBlock_GetParam(PARAM_MODE, &data.mode, sizeof(data.mode));

    /* --- Channel astronomical mode from CfgDataStore --------------------- */
    (void)ParameterBlock_GetParam(PARAM_CH0_ASTRO_MODE,
                                  &data.ch1_astro_mode,
                                  sizeof(data.ch1_astro_mode));
    (void)ParameterBlock_GetParam(PARAM_CH1_ASTRO_MODE,
                                  &data.ch2_astro_mode,
                                  sizeof(data.ch2_astro_mode));

    /* --- Channel output state -------------------------------------------- */
    /* TODO: data.ch1_output_on / ch2_output_on ← Scheduler_GetChannelOutputs() */

    /* --- Weekday program slots ------------------------------------------- */
    /* TODO: data.ch1_week_mask / ch2_week_mask ← program query API (TBD)   */

    /* --- Display format -------------------------------------------------- */
    data.fmt_24h = true; /* TODO: read from CfgDataStore once param exists   */

    /* --- Colon blink (steady ON until a 500 ms timer is available) ------- */
    data.colon_on = true; /* TODO: toggle from HAL_RTC_SecondCallback()      */

    LUI_HomeScreen_Render(&data);
}

void LUI_HomeScreen_Render(HomeScreenData_t const *pData)
{
    /* --- Item 9: Day of week -------------------------------------------- */
    render_day_of_week(pData->day_of_week);

    /* --- Item 17: Operating mode ---------------------------------------- */
    render_mode(pData->mode);

    /* --- Item 18: 24 h format + astronomical direction icons ------------- */
    HAL_LCD_SetSegment(LCD_SEG_FMT_24H, pData->fmt_24h);
    HAL_LCD_SetSegment(LCD_SEG_ASTRO_RISE,
                       (pData->ch1_astro_mode == CHANNEL_MODE_SUNRISE_ON) ||
                       (pData->ch2_astro_mode == CHANNEL_MODE_SUNRISE_ON));
    HAL_LCD_SetSegment(LCD_SEG_ASTRO_SET,
                       (pData->ch1_astro_mode == CHANNEL_MODE_SUNSET_ON) ||
                       (pData->ch2_astro_mode == CHANNEL_MODE_SUNSET_ON));

    /* --- Item 10: Channel 1 state --------------------------------------- */
    render_channel(LCD_SEG_CH1_ON, LCD_SEG_CH1_OFF,
                   LCD_SEG_CH1_ASTRO, LCD_SEG_CH1_PROG,
                   pData->ch1_output_on, pData->ch1_astro_mode,
                   pData->ch1_prog_active);

    /* --- Item 11: Channel 2 state --------------------------------------- */
    render_channel(LCD_SEG_CH2_ON, LCD_SEG_CH2_OFF,
                   LCD_SEG_CH2_ASTRO, LCD_SEG_CH2_PROG,
                   pData->ch2_output_on, pData->ch2_astro_mode,
                   pData->ch2_prog_active);

    /* --- Item 19: Weekday program slots --------------------------------- */
    render_week_mask(LCD_SEG_CH1_WEEK_1, pData->ch1_week_mask);
    render_week_mask(LCD_SEG_CH2_WEEK_1, pData->ch2_week_mask);

    /* --- Item 12: Calendar icon ----------------------------------------- */
    HAL_LCD_SetSegment(LCD_SEG_CALENDAR, pData->calendar_icon);

    /* --- Item 13: Time display ------------------------------------------ */
    render_time(pData->hour, pData->minute, pData->colon_on, pData->fmt_24h);

    /* Commit all changes to the active buffer */
    HAL_LCD_Update();
}

