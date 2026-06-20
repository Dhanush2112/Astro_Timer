/* HAL_LCD.h
 * Hardware abstraction for the custom segmented LCD.
 *
 * The LCD is driven directly by RL78/L13 port pins using a COM/SEG mux scheme.
 * This module owns the segment RAM buffer, the COM/SEG pin configuration, and
 * the mux refresh timer.  All higher-level code (LUI) drives the display only
 * through the functions declared here.
 *
 * Segment positions are identified by the LcdSegment_t enumeration; the
 * physical COM/SEG mapping is resolved internally in HAL_LCD.c.
 *
 * Seven-segment time digits are accessed via HAL_LCD_SetTimeDigit(); the
 * internal 7-segment encoding is handled by the implementation.
 */

#ifndef HAL_LCD_H
#define HAL_LCD_H

#include "common.h"

/* =========================================================================
 * Named segment identifiers
 * Numbering in comments refers to the home-screen annotation in Design_LUI.md
 * ========================================================================= */

typedef enum
{
    /* --- (9) Day-of-week indicators ---------------------------------------- */
    LCD_SEG_DOW_1 = 0,   /* Monday    */
    LCD_SEG_DOW_2,       /* Tuesday   */
    LCD_SEG_DOW_3,       /* Wednesday */
    LCD_SEG_DOW_4,       /* Thursday  */
    LCD_SEG_DOW_5,       /* Friday    */
    LCD_SEG_DOW_6,       /* Saturday  */
    LCD_SEG_DOW_7,       /* Sunday    */

    /* --- (17) Operating-mode indicators ------------------------------------- */
    LCD_SEG_MODE_AUTO,      /* Automatic mode             */
    LCD_SEG_MODE_RANDOM,    /* Random switching mode      */
    LCD_SEG_MODE_HOLIDAY,   /* Holiday / block mode       */
    LCD_SEG_MODE_MANUAL,    /* Manual override mode       */

    /* --- (18) Format and astronomical-direction icons ----------------------- */
    LCD_SEG_FMT_24H,        /* Lit = 24 h format; absent = 12 h format */
    LCD_SEG_ASTRO_RISE,     /* Sunrise icon                             */
    LCD_SEG_ASTRO_SET,      /* Sunset icon                              */

    /* --- (10) Channel 1 state ---------------------------------------------- */
    LCD_SEG_CH1_ON,         /* Channel 1 relay currently ON   */
    LCD_SEG_CH1_OFF,        /* Channel 1 relay currently OFF  */
    LCD_SEG_CH1_ASTRO,      /* Astronomical switching enabled */
    LCD_SEG_CH1_PROG,       /* Time program active            */

    /* --- (19) Channel 1 weekday program slots (bit 0 = Mon, bit 6 = Sun) --- */
    LCD_SEG_CH1_WEEK_1,     /* Monday    */
    LCD_SEG_CH1_WEEK_2,     /* Tuesday   */
    LCD_SEG_CH1_WEEK_3,     /* Wednesday */
    LCD_SEG_CH1_WEEK_4,     /* Thursday  */
    LCD_SEG_CH1_WEEK_5,     /* Friday    */
    LCD_SEG_CH1_WEEK_6,     /* Saturday  */
    LCD_SEG_CH1_WEEK_7,     /* Sunday    */

    /* --- (11) Channel 2 state ---------------------------------------------- */
    LCD_SEG_CH2_ON,
    LCD_SEG_CH2_OFF,
    LCD_SEG_CH2_ASTRO,
    LCD_SEG_CH2_PROG,

    /* --- (19) Channel 2 weekday program slots ------------------------------- */
    LCD_SEG_CH2_WEEK_1,
    LCD_SEG_CH2_WEEK_2,
    LCD_SEG_CH2_WEEK_3,
    LCD_SEG_CH2_WEEK_4,
    LCD_SEG_CH2_WEEK_5,
    LCD_SEG_CH2_WEEK_6,
    LCD_SEG_CH2_WEEK_7,

    /* --- (12) Date / setting-menu icon ------------------------------------- */
    LCD_SEG_CALENDAR,

    /* --- (13) Time display ------------------------------------------------- */
    LCD_SEG_TIME_COLON,     /* The ':' separator between HH and MM */

    LCD_SEG_COUNT           /* Sentinel — number of named segments  */
} LcdSegment_t;

/* =========================================================================
 * Seven-segment digit positions (item 13 — large time display)
 * ========================================================================= */

typedef enum
{
    LCD_DIGIT_HOUR_TENS  = 0, /* Leftmost  — tens of hours   */
    LCD_DIGIT_HOUR_UNITS = 1, /* Second    — units of hours  */
    LCD_DIGIT_MIN_TENS   = 2, /* Third     — tens of minutes */
    LCD_DIGIT_MIN_UNITS  = 3, /* Rightmost — units of minutes */
    LCD_DIGIT_COUNT      = 4
} LcdTimeDigitPos_t;

/* Pass as 'value' to HAL_LCD_SetTimeDigit to extinguish all sub-segments */
#define LCD_DIGIT_BLANK  (0xFFu)

/* =========================================================================
 * Public API
 * ========================================================================= */

/* Initialise COM/SEG port pins and start the mux refresh timer.
 * Must be called once at startup before any other HAL_LCD function. */
void HAL_LCD_Init(void);

/* Set or clear a single named segment in the RAM buffer.
 * Changes are not visible until the next HAL_LCD_Update() call. */
void HAL_LCD_SetSegment(LcdSegment_t segment, bool on);

/* Encode a decimal digit (0–9) into one of the four large time digit positions.
 * Pass LCD_DIGIT_BLANK to extinguish all sub-segments for that position.
 * Changes are not visible until the next HAL_LCD_Update() call. */
void HAL_LCD_SetTimeDigit(LcdTimeDigitPos_t pos, uint8_t value);

/* Commit the current segment buffer.  Call once after a complete group of
 * SetSegment / SetTimeDigit calls to apply all changes simultaneously. */
void HAL_LCD_Update(void);

#endif /* HAL_LCD_H */
