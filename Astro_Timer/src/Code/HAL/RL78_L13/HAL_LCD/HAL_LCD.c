/* HAL_LCD.c
 * Hardware abstraction for the custom segmented LCD — RL78/L13 implementation.
 *
 * Implementation notes (to be completed at schematic sign-off):
 *   - The segment buffer holds one bit per named segment and one 7-segment
 *     encoding per digit position.
 *   - HAL_LCD_Update() copies the pending buffer to the active buffer so the
 *     mux ISR always reads a consistent snapshot.
 *   - The mux ISR (not yet wired to a timer) iterates through COM lines,
 *     drives the active SEG pattern for each COM phase, and then advances
 *     to the next COM.
 *
 * TODO (hardware bring-up):
 *   - Fill in the COM/SEG pin mapping table (g_SegPinMap).
 *   - Wire HAL_LCD_MuxIsr() to the chosen interval timer.
 *   - Configure the interval timer period for the target refresh rate.
 */

#include "HAL_LCD.h"

/* =========================================================================
 * 7-segment encoding table
 *
 * Bit layout:  bit6=g  bit5=f  bit4=e  bit3=d  bit2=c  bit1=b  bit0=a
 *
 *      aaa
 *     f   b
 *     f   b
 *      ggg
 *     e   c
 *     e   c
 *      ddd
 * ========================================================================= */

static const uint8_t k_SegEncoding[10] =
{
    0x3Fu, /* 0 — a b c d e f   */
    0x06u, /* 1 —   b c         */
    0x5Bu, /* 2 — a b   d e   g */
    0x4Fu, /* 3 — a b c d     g */
    0x66u, /* 4 —   b c     f g */
    0x6Du, /* 5 — a   c d   f g */
    0x7Du, /* 6 — a   c d e f g */
    0x07u, /* 7 — a b c         */
    0x7Fu, /* 8 — a b c d e f g */
    0x6Fu  /* 9 — a b c d   f g */
};

/* =========================================================================
 * Segment buffer
 *
 * g_SegBuf_Pending  — written by SetSegment / SetTimeDigit
 * g_SegBuf_Active   — read by the mux ISR; swapped by Update()
 *
 * Each byte holds the on/off state of one named segment (0 or 1).
 * The four digit entries hold a 7-bit encoding from k_SegEncoding[].
 * ========================================================================= */

static uint8_t g_SegBuf_Pending[LCD_SEG_COUNT];
static uint8_t g_SegBuf_Active[LCD_SEG_COUNT];
static uint8_t g_DigitBuf_Pending[LCD_DIGIT_COUNT];
static uint8_t g_DigitBuf_Active[LCD_DIGIT_COUNT];

/* =========================================================================
 * COM / SEG pin mapping
 *
 * Populated once the hardware schematic is available.
 * Each entry gives the port register address and bit mask for one named
 * segment.  The mux ISR uses this table to set/clear individual SEG pins
 * during the COM phase that corresponds to that segment.
 *
 * TODO: fill in actual port/pin values.
 * ========================================================================= */

typedef struct
{
    volatile uint8_t *port; /* Pointer to port output-latch register */
    uint8_t           pin;  /* Bit mask within that register         */
    uint8_t           com;  /* COM line index (0-based)              */
} SegPinEntry_t;

/* Placeholder — all entries zero until schematic is confirmed */
static const SegPinEntry_t g_SegPinMap[LCD_SEG_COUNT] =
{
    /* LCD_SEG_DOW_1 … LCD_SEG_TIME_COLON — TODO: fill from schematic */
    { NULL, 0u, 0u } /* first entry; remaining entries are zero-initialised by C99 rules */
};

/* =========================================================================
 * Public functions
 * ========================================================================= */

void HAL_LCD_Init(void)
{
    /* Clear both buffers */
    (void)memset(g_SegBuf_Pending,  0, sizeof(g_SegBuf_Pending));
    (void)memset(g_SegBuf_Active,   0, sizeof(g_SegBuf_Active));
    (void)memset(g_DigitBuf_Pending, 0, sizeof(g_DigitBuf_Pending));
    (void)memset(g_DigitBuf_Active,  0, sizeof(g_DigitBuf_Active));

    /* TODO: configure COM/SEG port pins as outputs (PORT*_DIR registers) */
    /* TODO: start interval timer for mux refresh (≥50 Hz) */
}

void HAL_LCD_SetSegment(LcdSegment_t segment, bool on)
{
    if (segment < LCD_SEG_COUNT)
    {
        g_SegBuf_Pending[(uint8_t)segment] = on ? 1u : 0u;
    }
}

void HAL_LCD_SetTimeDigit(LcdTimeDigitPos_t pos, uint8_t value)
{
    if (pos < LCD_DIGIT_COUNT)
    {
        if (value == LCD_DIGIT_BLANK)
        {
            g_DigitBuf_Pending[(uint8_t)pos] = 0x00u; /* all segments off */
        }
        else if (value <= 9u)
        {
            g_DigitBuf_Pending[(uint8_t)pos] = k_SegEncoding[value];
        }
        else
        {
            /* Invalid digit value — leave unchanged */
        }
    }
}

void HAL_LCD_Update(void)
{
    /* Atomic copy of pending → active buffers.
     * On the RL78 this must be performed with interrupts disabled if the mux
     * ISR is running, to prevent a torn read.
     *
     * TODO: disable/re-enable the mux timer interrupt around the copy. */
    (void)memcpy(g_SegBuf_Active,   g_SegBuf_Pending,   sizeof(g_SegBuf_Active));
    (void)memcpy(g_DigitBuf_Active, g_DigitBuf_Pending, sizeof(g_DigitBuf_Active));
}

/* =========================================================================
 * Mux refresh ISR (called by timer interrupt — not yet wired)
 *
 * Iterates through COM phases.  On each call it drives the SEG pins for the
 * current COM phase from g_SegBuf_Active / g_DigitBuf_Active, then advances
 * the COM phase counter.
 * ========================================================================= */

void HAL_LCD_MuxIsr(void)
{
    /* TODO: implement COM/SEG mux drive from g_SegBuf_Active and g_SegPinMap */
    (void)g_SegPinMap;
    (void)g_SegBuf_Active;
    (void)g_DigitBuf_Active;
}
