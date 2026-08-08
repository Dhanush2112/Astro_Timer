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

#include "HAL_Common.h"

/* LCDM0 bits */
#define LCDM0_MDSET_INTERNAL_BOOST (0x40U) /* MDSET1:MDSET0 = 01b */
#define LCDM0_WAVEFORM_A           (0x00U) /* LWAVE = 0 */
#define LCDM0_8_TIME_SLICE         (0x14U) /* LDTY2:LDTY1:LDTY0 = 101b */
#define LCDM0_1_4_BIAS             (0x02U) /* LBAS1:LBAS0 = 10b */

/*
 * LCDM0 = 0x56:
 * bit7:6 = 01 -> internal voltage boosting
 * bit5   = 0  -> waveform A
 * bit4:2 = 101 -> 8-time-slice
 * bit1:0 = 10 -> 1/4 bias
 */
#define LCDM0_INIT_VALUE                                                                           \
  (LCDM0_MDSET_INTERNAL_BOOST | LCDM0_WAVEFORM_A | LCDM0_8_TIME_SLICE | LCDM0_1_4_BIAS)

/* LCDM1 bits */
#define LCDM1_LCDON  (0x80U)
#define LCDM1_SCOC   (0x40U)
#define LCDM1_VLCON  (0x20U)
#define LCDM1_BLON   (0x10U)
#define LCDM1_LCDSEL (0x08U)
#define LCDM1_LCDVLM (0x01U)

/*
 * LCDC0:
 * 0x18 = fMAIN / 2^15
 * With HOCO/fMAIN = 16 MHz:
 * LCDCL = 16000000 / 32768 = 488.28125 Hz
 *
 * This is suitable for debug and avoids dependency on 32.768 kHz subclock.
 */
#define LCDC0_FMAIN_DIV_32768 (0x18U)

/*
 * VLCD default/reference setting.
 * Manual reset value is 0x04.
 * For 1/4 bias this corresponds to VL4 around 4.00 V when using internal boost.
 * Tune later for contrast after LCD is confirmed alive.
 */
#define VLCD_DEFAULT_VALUE (0x04U)

#define LCD_RAM_USE_PROHIBITED_OFFSET (0x1AU)

/*
 * LCD glass:
 *  - 34 segment pins
 *  - 8 COM lines
 *
 * Logical frame format:
 *
 * frame[0]  -> LCD physical SEG pin 1
 * frame[1]  -> LCD physical SEG pin 2
 * ...
 * frame[33] -> LCD physical SEG pin 34
 *
 * Each byte:
 *
 * bit0 -> COM1
 * bit1 -> COM2
 * bit2 -> COM3
 * bit3 -> COM4
 * bit4 -> COM5
 * bit5 -> COM6
 * bit6 -> COM7
 * bit7 -> COM8
 */

#define HAL_LCD_SEG_PIN_COUNT (34U)
#define HAL_LCD_COM_COUNT     (8U)
#define HAL_LCD_FRAME_SIZE    (HAL_LCD_SEG_PIN_COUNT)

#define HAL_LCD_COM1_MASK (0x01U)
#define HAL_LCD_COM2_MASK (0x02U)
#define HAL_LCD_COM3_MASK (0x04U)
#define HAL_LCD_COM4_MASK (0x08U)
#define HAL_LCD_COM5_MASK (0x10U)
#define HAL_LCD_COM6_MASK (0x20U)
#define HAL_LCD_COM7_MASK (0x40U)
#define HAL_LCD_COM8_MASK (0x80U)

typedef uint8_t HAL_LCD_Frame_t[HAL_LCD_FRAME_SIZE];

typedef struct
{
  uint8_t lcd_pin; /* LCD physical SEG pin: 1 to 34 */
  uint8_t com;     /* LCD COM number: 1 to 8 */
} HAL_LCD_Segment_t;

void HAL_LCD_Init(void);
void LCD_Clear_Display_RAM(void);

/* --------------------------------------------------------------------------
 * Frame helper APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_ClearFrame(HAL_LCD_Frame_t frame);
void HAL_LCD_AllOnFrame(HAL_LCD_Frame_t frame);

/* --------------------------------------------------------------------------
 * LCD RAM write APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_WriteFrame(const HAL_LCD_Frame_t frame);
void HAL_LCD_WriteRaw(const uint8_t *buffer, uint8_t length);

/* --------------------------------------------------------------------------
 * Direct display APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_Clear(void);
void HAL_LCD_AllOn(void);

/* --------------------------------------------------------------------------
 * Crosspoint APIs
 *
 * lcd_pin: 1 to 34
 * com    : 1 to 8
 * -------------------------------------------------------------------------- */

void HAL_LCD_SetCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com);
void HAL_LCD_ClearCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com);
void HAL_LCD_WriteCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com, uint8_t on);

/* --------------------------------------------------------------------------
 * Segment APIs
 *
 * These work with {lcd_pin, com}.
 * Later, application-layer code can name segments like T1, Auto, OFF, etc.
 * -------------------------------------------------------------------------- */

void HAL_LCD_SetSegmentInFrame(HAL_LCD_Frame_t frame, const HAL_LCD_Segment_t *segment);
void HAL_LCD_ClearSegmentInFrame(HAL_LCD_Frame_t frame, const HAL_LCD_Segment_t *segment);
void HAL_LCD_WriteSegmentInFrame(HAL_LCD_Frame_t frame,
                                 const HAL_LCD_Segment_t *segment,
                                 uint8_t on);

/* --------------------------------------------------------------------------
 * Optional direct LCD RAM segment APIs
 *
 * These immediately modify LCD RAM, not the frame buffer.
 * Use mostly for quick debug.
 * -------------------------------------------------------------------------- */

void HAL_LCD_SetCrossPoint(uint8_t lcd_pin, uint8_t com);
void HAL_LCD_ClearCrossPoint(uint8_t lcd_pin, uint8_t com);
void HAL_LCD_WriteCrossPoint(uint8_t lcd_pin, uint8_t com, uint8_t on);

#endif /* HAL_LCD_H */
