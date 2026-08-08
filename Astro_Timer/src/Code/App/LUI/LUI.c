/* LUI.c
 * Local User Interface implementation.
 * Handles button input, display updates, and menu navigation.
 *
 * Current state: home-screen rendering is implemented; menu navigation and
 * button input are deferred (see Design_LUI.md open items).
 */

#include "LUI.h"
#include "HAL_LCD/HAL_LCD.h"
#include "LUI_GlassMap.h"
#include "HAL_RTC.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

#define LUI_DIG_A       (0x01U)
#define LUI_DIG_B       (0x02U)
#define LUI_DIG_C       (0x04U)
#define LUI_DIG_D       (0x08U)
#define LUI_DIG_E       (0x10U)
#define LUI_DIG_F       (0x20U)
#define LUI_DIG_G       (0x40U)

/*
 * IMPORTANT:
 *
 * Current generated glass map does not yet contain LCD_SEG_14C
 * because that designator was ambiguous in the LCD table extraction.
 *
 * For now, keep 14C disabled.
 * After hardware walking test identifies 14C, replace this with the
 * correct LCD_SEG_xxx value.
 */
#define LUI_TIME_SEG_14C       LCD_SEG_INVALID

typedef struct
{
    LUI_GlassSegmentId_t A;
    LUI_GlassSegmentId_t B;
    LUI_GlassSegmentId_t C;
    LUI_GlassSegmentId_t D;
    LUI_GlassSegmentId_t E;
    LUI_GlassSegmentId_t F;
    LUI_GlassSegmentId_t G;
} LUI_TimeDigit_t;


/*
 * Time display digit assignment:
 *
 * Digit 10 -> Hour tens
 * Digit 11 -> Hour ones
 * Digit 12 -> Minute tens
 * Digit 13 -> Minute ones
 * Digit 14 -> Second tens
 * Digit 15 -> Second ones
 */
static const LUI_TimeDigit_t s_timeDigits[6] =
{
    /*
     * Digit 10
     */
    {
        LCD_SEG_10A,
        LCD_SEG_10B,
        LCD_SEG_10C,
        LCD_SEG_10D,
        LCD_SEG_10E,
        LCD_SEG_10F,
        LCD_SEG_10G
    },

    /*
     * Digit 11
     */
    {
        LCD_SEG_11A,
        LCD_SEG_11B,
        LCD_SEG_11C,
        LCD_SEG_11D,
        LCD_SEG_11E,
        LCD_SEG_11F,
        LCD_SEG_11G
    },

    /*
     * Digit 12
     */
    {
        LCD_SEG_12A,
        LCD_SEG_12B,
        LCD_SEG_12C,
        LCD_SEG_12D,
        LCD_SEG_12E,
        LCD_SEG_12F,
        LCD_SEG_12G
    },

    /*
     * Digit 13
     */
    {
        LCD_SEG_13A,
        LCD_SEG_13B,
        LCD_SEG_13C,
        LCD_SEG_13D,
        LCD_SEG_13E,
        LCD_SEG_13F,
        LCD_SEG_13G
    },

    /*
     * Digit 14
     *
     * 14C is pending verification.
     */
    {
        LCD_SEG_14A,
        LCD_SEG_14B,
        LCD_SEG_14C,
        LCD_SEG_14D,
        LCD_SEG_14E,
        LCD_SEG_14F,
        LCD_SEG_14G
    },

    /*
     * Digit 15
     */
    {
        LCD_SEG_15A,
        LCD_SEG_15B,
        LCD_SEG_15C,
        LCD_SEG_15D,
        LCD_SEG_15E,
        LCD_SEG_15F,
        LCD_SEG_15G
    }
};


/*
 * Seven-segment digit font.
 *
 * bit0 -> A
 * bit1 -> B
 * bit2 -> C
 * bit3 -> D
 * bit4 -> E
 * bit5 -> F
 * bit6 -> G
 */
static const uint8_t s_digitFont[10] =
{
    /* 0 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_C |
             LUI_DIG_D | LUI_DIG_E | LUI_DIG_F),

    /* 1 */ (LUI_DIG_B | LUI_DIG_C),

    /* 2 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_D |
             LUI_DIG_E | LUI_DIG_G),

    /* 3 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_C |
             LUI_DIG_D | LUI_DIG_G),

    /* 4 */ (LUI_DIG_B | LUI_DIG_C |
             LUI_DIG_F | LUI_DIG_G),

    /* 5 */ (LUI_DIG_A | LUI_DIG_C | LUI_DIG_D |
             LUI_DIG_F | LUI_DIG_G),

    /* 6 */ (LUI_DIG_A | LUI_DIG_C | LUI_DIG_D |
             LUI_DIG_E | LUI_DIG_F | LUI_DIG_G),

    /* 7 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_C),

    /* 8 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_C |
             LUI_DIG_D | LUI_DIG_E | LUI_DIG_F |
             LUI_DIG_G),

    /* 9 */ (LUI_DIG_A | LUI_DIG_B | LUI_DIG_C |
             LUI_DIG_D | LUI_DIG_F | LUI_DIG_G)
};


static void LUI_Time_WriteSegment(LUI_GlassSegmentId_t segment, uint8_t on)
{
    if (segment == LCD_SEG_INVALID)
    {
        return;
    }

    LUI_Glass_Write(segment, on);
}


static void LUI_Time_ClearDigit(uint8_t digit_index)
{
    const LUI_TimeDigit_t *digit;

    if (digit_index >= 6U)
    {
        return;
    }

    digit = &s_timeDigits[digit_index];

    LUI_Time_WriteSegment(digit->A, 0U);
    LUI_Time_WriteSegment(digit->B, 0U);
    LUI_Time_WriteSegment(digit->C, 0U);
    LUI_Time_WriteSegment(digit->D, 0U);
    LUI_Time_WriteSegment(digit->E, 0U);
    LUI_Time_WriteSegment(digit->F, 0U);
    LUI_Time_WriteSegment(digit->G, 0U);
}


static void LUI_Time_WriteDigit(uint8_t digit_index, uint8_t value)
{
    const LUI_TimeDigit_t *digit;
    uint8_t pattern;

    if (digit_index >= 6U)
    {
        return;
    }

    if (value > 9U)
    {
        return;
    }

    digit = &s_timeDigits[digit_index];
    pattern = s_digitFont[value];

    LUI_Time_WriteSegment(digit->A, (uint8_t)(pattern & LUI_DIG_A));
    LUI_Time_WriteSegment(digit->B, (uint8_t)(pattern & LUI_DIG_B));
    LUI_Time_WriteSegment(digit->C, (uint8_t)(pattern & LUI_DIG_C));
    LUI_Time_WriteSegment(digit->D, (uint8_t)(pattern & LUI_DIG_D));
    LUI_Time_WriteSegment(digit->E, (uint8_t)(pattern & LUI_DIG_E));
    LUI_Time_WriteSegment(digit->F, (uint8_t)(pattern & LUI_DIG_F));
    LUI_Time_WriteSegment(digit->G, (uint8_t)(pattern & LUI_DIG_G));
}


void LUI_Time_Init(void)
{
  LCD_Clear_Display_RAM();
  LUI_Time_Clear();
}


void LUI_Time_Clear(void)
{
    uint8_t i;

    for (i = 0U; i < 6U; i++)
    {
        LUI_Time_ClearDigit(i);
    }

    LUI_Time_SetColon(0U);
}


void LUI_Time_SetColon(uint8_t on)
{
    /*
     * Colon / separator points identified by user:
     * Y9, Y11, Y12
     */
    LUI_Glass_Write(LCD_SEG_Y9, on);
    LUI_Glass_Write(LCD_SEG_Y11, on);
    LUI_Glass_Write(LCD_SEG_Y12, on);
}


void LUI_Time_WriteTime(uint8_t hour, uint8_t minute, uint8_t second)
{
    uint8_t h10;
    uint8_t h1;
    uint8_t m10;
    uint8_t m1;
    uint8_t s10;
    uint8_t s1;

    if (hour > 23U)
    {
        hour = 0U;
    }

    if (minute > 59U)
    {
        minute = 0U;
    }

    if (second > 59U)
    {
        second = 0U;
    }

    h10 = (uint8_t)(hour / 10U);
    h1  = (uint8_t)(hour % 10U);

    m10 = (uint8_t)(minute / 10U);
    m1  = (uint8_t)(minute % 10U);

    s10 = (uint8_t)(second / 10U);
    s1  = (uint8_t)(second % 10U);

    /*
     * Clear only time digits before re-writing time.
     * This avoids disturbing other Home screen symbols.
     */
    LUI_Time_Clear();

    /*
     * HH:MM:ss
     *
     * 10 11 : 12 13 : 14 15
     */
    LUI_Time_WriteDigit(0U, h10);
    LUI_Time_WriteDigit(1U, h1);

    LUI_Time_WriteDigit(2U, m10);
    LUI_Time_WriteDigit(3U, m1);

    LUI_Time_WriteDigit(4U, s10);
    LUI_Time_WriteDigit(5U, s1);

    LUI_Time_SetColon(1U);
}


void LUI_Time_Task(void)
{
    static uint8_t s_lastSecond = 0xFFU;

    HAL_RTC_DateTime_t now;

    if (HAL_RTC_GetDateTime(&now) == 0U)
    {
        return;
    }

    /*
     * Update only when second changes.
     */
    if (now.second == s_lastSecond)
    {
        return;
    }

    s_lastSecond = now.second;

    LUI_Time_WriteTime(now.hour, now.minute, now.second);
}


void LUI_Time_DebugShow_08_08_08(void)
{
    LUI_Time_WriteTime(8U, 8U, 8U);
}


void LUI_Time_DebugDelay(uint32_t delay_count)
{
    while (delay_count-- != 0UL)
    {
        NOP();
    }
}


static void LUI_Time_DebugWalkOneDigit(uint8_t digit_index,
                                       uint32_t delay_count)
{
    const LUI_TimeDigit_t *digit;

    if (digit_index >= 6U)
    {
        return;
    }

    digit = &s_timeDigits[digit_index];

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->A, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->B, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->C, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->D, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->E, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->F, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Time_WriteSegment(digit->G, 1U);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
}


void LUI_Time_DebugWalkDigits(uint32_t delay_count)
{
    uint8_t i;

    for (i = 0U; i < 6U; i++)
    {
        LUI_Time_DebugWalkOneDigit(i, delay_count);
    }

    /*
     * Walk colon segments also.
     */
    LUI_Time_Clear();

    LUI_Glass_Set(LCD_SEG_Y9);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Glass_Set(LCD_SEG_Y11);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
    LUI_Glass_Set(LCD_SEG_Y12);
    LUI_Time_DebugDelay(delay_count);

    LUI_Time_Clear();
}
