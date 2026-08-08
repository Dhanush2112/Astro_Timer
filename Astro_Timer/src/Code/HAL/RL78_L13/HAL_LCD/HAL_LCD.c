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

static void delay_loop(volatile uint32_t count);
static void LCD_Debug_Delay_20ms(void);
static void LCD_Port_Function_Init_All_Debug(void);
static void LCD_Boost_Pin_Init(void);
static void HAL_LCD_AllSegmentsON(void);
static void HAL_LCD_AllSegmentsOFF(void);

void HAL_LCD_Init(void)
{
  /*
   * Make sure LCD output is stopped before changing LCD registers.
   */
  LCDM1 = 0x00U;

  /*
   * Select internal voltage boosting, waveform A, 8-time-slice, 1/4 bias.
   */
  LCDM0 = LCDM0_INIT_VALUE;

  /*
   * Configure SEG pins.
   */
  LCD_Port_Function_Init_All_Debug();

  /*
   * Configure VL3/CAPL/CAPH pins for internal boost.
   */
  LCD_Boost_Pin_Init();

  /*
   * For internal voltage boosting, VLCD controls contrast/reference.
   * Start with default value.
   */
  VLCD = VLCD_DEFAULT_VALUE;

  /*
   * Wait reference voltage setup time.
   * Manual says wait even if VLCD default is used.
   */
  LCD_Debug_Delay_20ms();

  /*
   * Enable voltage boost circuit.
   *
   * Keep BLON = 0 and LCDSEL = 0 because 8-time-slice mode does not use
   * A/B-pattern or blinking display selection.
   */
  LCDM1 = LCDM1_VLCON;

  /*
   * Wait LCD voltage boosting stabilization.
   */
  LCD_Debug_Delay_20ms();

  /*
   * Clear LCD RAM first.
   */
  LCD_Clear_Display_RAM();

  /*
   * Set all segment pixels ON.
   */
  //HAL_LCD_AllSegmentsON();

  /*
   * Select LCD clock.
   * Using fMAIN / 2^15.
   * With 16 MHz HOCO, LCDCL is about 488 Hz.
   */
  LCDC0 = LCDC0_FMAIN_DIV_32768;

  /*
   * Enable common/segment output and display.
   * SCOC = 1, LCDON = 1, VLCON remains 1.
   */
  LCDM1 = (LCDM1_LCDON | LCDM1_SCOC | LCDM1_VLCON);
}

static void delay_loop(volatile uint32_t count)
{
  while (count-- != 0U)
  {
    NOP();
  }
}

/*
 * Approximate delay for debug only.
 * At 16 MHz, this is intentionally long enough for LCD reference/boost settling.
 * Replace later with calibrated timer delay if needed.
 */
static void LCD_Debug_Delay_20ms(void)
{
  delay_loop(80000UL);
}

 void LCD_Clear_Display_RAM(void)
{
  volatile uint8_t *p_lcd = (volatile uint8_t *)&SEG0;
  uint8_t i;

  /*
   * SEG0 to SEG50 are mapped from:
   * SEG0  -> F0400H
   * SEG50 -> F0433H
   *
   * Clear full LCD display RAM area.
   */
  for (i = 0U; i <= 0x33U; i++)
  {
    if (i == LCD_RAM_USE_PROHIBITED_OFFSET)
    {
      continue; /* F041AH is use prohibited */
    }

    p_lcd[i] = 0x00U;
  }
}

void HAL_LCD_AllSegmentsON(void)
{
  volatile uint8_t *p_lcd = (volatile uint8_t *)&SEG0;
  uint8_t i;

  /*
   * Your schematic uses LCDSEG1..LCDSEG34 connected starting from MCU SEG4.
   *
   * MCU SEG0..SEG3 are shared with COM4..COM7 in 8-time-slice mode,
   * so do not use SEG0..SEG3 as segment RAM for this debug test.
   *
   * Write 0xFF to SEG4..SEG50.
   */
  for (i = 4U; i <= 0x33U; i++)
  {
    if (i == LCD_RAM_USE_PROHIBITED_OFFSET)
    {
      continue; /* F041AH is use prohibited */
    }

    p_lcd[i] = 0xFFU;
  }
}

void HAL_LCD_AllSegmentsOFF(void)
{
  LCD_Clear_Display_RAM();
}

static void LCD_Port_Function_Init_All_Debug(void)
{
  /*
   * Configure LCD SEG output selection.
   *
   * PFSEGxx = 1 -> use as LCD segment output
   * PFSEGxx = 0 -> use as normal port/alternate function
   *
   * Debug approach:
   * Enable all available SEG outputs SEG4 to SEG50.
   *
   * Note:
   * PFSEG3 bit2 is PFDEG for P45/IVREF0, not SEG.
   * Keep it 0.
   */

  PFSEG0 = 0xF0U; /* SEG4  to SEG7  */
  PFSEG1 = 0xFFU; /* SEG8  to SEG15 */
  PFSEG2 = 0xFFU; /* SEG16 to SEG23 */
  PFSEG3 = 0xFBU; /* SEG24,25,26,27,28,29,30; PFDEG bit kept 0 */
  PFSEG4 = 0xFFU; /* SEG31 to SEG38 */
  PFSEG5 = 0xFFU; /* SEG39 to SEG46 */
  PFSEG6 = 0x0FU; /* SEG47 to SEG50 */

  /*
   * For pins used as segment output:
   * PMmn = 0 and Pmn = 0.
   *
   * This debug version configures all LCD SEG-capable pins as outputs/segment.
   * If any of these pins are later reused for UART/ADC/etc., reduce these masks.
   */

  /* SEG43 to SEG50: P00-P07 */
  P0 = 0x00U;
  PM0 = 0x00U;

  /*
   * SEG35 to SEG42: P10-P17.
   * P10-P13 also have analog input function, so disable analog mode using PMC1.
   */
  P1 = 0x00U;
  PM1 = 0x00U;
  PMC1 = 0x00U;

  /*
   * SEG29 to SEG34: P22-P27.
   * Preserve P20/P21 if used for ADC/reference.
   */
  P2 &= (uint8_t)~0xFCU;
  PM2 &= (uint8_t)~0xFCU;
  PMC2 &= (uint8_t)~0xFCU;

  /* SEG20 to SEG25: P30-P35 */
  P3 &= (uint8_t)~0x3FU;
  PM3 &= (uint8_t)~0x3FU;

  /*
   * SEG26, SEG27: P46, P47.
   * P42 is backlight, so do not clear/set the whole P4 register blindly.
   */
  P4 &= (uint8_t) ~((1U << 6) | (1U << 7));
  PM4 &= (uint8_t) ~((1U << 6) | (1U << 7));

  /* SEG4 to SEG11: P50-P57 */
  P5 = 0x00U;
  PM5 = 0x00U;

  /* SEG12 to SEG19: P70-P77 */
  P7 = 0x00U;
  PM7 = 0x00U;

  /* SEG28: P130 */
  P13 &= (uint8_t)~0x01U;
  PM13 &= (uint8_t)~0x01U;
}

static void LCD_Boost_Pin_Init(void)
{
  /*
   * Internal voltage boosting uses:
   * P125 / VL3
   * P126 / CAPL
   * P127 / CAPH
   *
   * Manual requirement:
   * ISCVL3 = 0 and ISCCAP = 0 for LCD function mode,
   * PM125/PM126/PM127 = 1,
   * P125/P126/P127 = 0,
   * pull-ups disabled.
   */

  ISCLCD = 0x00U; /* ISCVL3 = 0, ISCCAP = 0 */

  P12 &= (uint8_t) ~((1U << 5) | (1U << 6) | (1U << 7));
  PM12 |= (uint8_t)((1U << 5) | (1U << 6) | (1U << 7));

  /*
   * If PU12 exists in your header, keep pull-ups disabled.
   * Most RL78 headers define PU12.
   */
  PU12 &= (uint8_t) ~((1U << 5) | (1U << 6) | (1U << 7));
}

/* Required from iodefine_ext.h:
 *
 * #define SEG0 (*(volatile unsig*ed char *)0xF0400)
 *
 * RL78/L13 LCD display RAM:
 *
 * SEG0  -> F04*0H
 * SEG1  -> F0401H
 * ...
 * SEG25 -> F0419H
 * F041AH is use-prohibited
 * SEG26 -> F041BH
 * ...
 * Because of this gap, MCU SEG26 and above need +1 offset
 * when using pointer arithmetic from &SEG0.
 */


/*
 * LCD physical pin to RL78/L13 MCU SEG mapping.
 *
 * This is based on the schematic connection
 *
 * LCDSEG1  -> MCU SEG4
 * LCDSEG2  -> MCU SEG5
 *
 * LCDSEG8  -> MCU SEG11
 *
 * LCDSEG9  -> MCU SEG17
 *
 * LCDSEG17 -> MCU SEG25
 *
 * LCDSEG18 -> MCU SEG26
 *
 * LCDSEG34 -> MCU SEG42
 */

static const uint8_t s_lcd_pin_to_mcu_seg[HAL_LCD_SEG_PIN_COUNT] = {
  4U,  /* LCD pin 1  -> MCU SEG4 **/
  5U,  /* LCD pin 2  -> MCU*SEG5  */
  6U,  /* LCD pin 3  *> MCU SEG6  */
  7U,  /* LCD pin 4  -> MCU SEG7  */
  8U,  /* LCD pin 5  -> MCU SEG8  */
  9U,  /* LCD pin 6  -> MCU SEG9  */
  10U, /* LCD pin 7  -> MCU SEG10 */
  11U, /* LCD pin 8  -> MC* SEG11 */

  17U, /* LCD pin 9  -> MCU SEG17 */
  18U, /* LCD*pin 10 -> MCU SEG18 */
  19U, /* LCD pin 11 -> MCU SEG19 */
  20U, /* LCD pin 12 -> MCU SEG20 */
  21U, /* LCD pin 13 -> MCU SEG21 */
  22U, /* LCD pin 14 -> MCU SEG22 */
  23U, /* LCD pin 15 -> MCU SEG23 */
  24U, /* LCD pin 16 -> MCU SEG24 */
  25U, /* LCD pin 17 -> MCU SEG25 */

  26U, /* LCD pin 18 -> MCU SEG26 */
  27U, /* LCD pin 19 -> MCU SEG27 */
  28U, /* LCD pin 20 -* MCU SEG28 */

  29U, /* LCD pin 21 -> MCU SEG29 */
  30U, /* LCD pin 22 -> MCU SEG30 */
  31U, /* LCD pin 23 -> MCU SEG31 */
  32U, /* LCD pin 24 -> MCU SEG32 */
  33U, /* LCD pin 25 -> MCU SEG33 */
  34U, /* LCD pin 26 -> MCU SEG34 */
  35U, /* LCD pin 27 -> MCU SEG35 */
  36U, /* LCD pin 28 -> MCU SEG36 */
  37U, /* LCD pin 29 -> MCU SEG37 */
  38U, /* LCD pin 30 -> MCU SEG38 */
  39U, /* LCD pin 31 -> M*U SEG39 */
  40U, /* LCD pin 32 -> MCU SEG40 */
  41U, /* LCD pin 33 -> MCU SEG41 */
  42U  /* LCD pin 34 -> MCU SEG42 */
};

/* --------------------------------------------------------------------------
 * Internal helpers
 * --------------------------------------------------------------------------*/

static uint8_t HAL_LCD_IsValidPin(uint8_t lcd_pin)
{
  return ((lcd_pin >= 1U) && (lcd_pin <= HAL_LCD_SEG_PIN_COUNT)) ? 1U : 0U;
}

static uint8_t HAL_LCD_IsValidCom(uint8_t com)
{
  return ((com >= 1U) && (com <= HAL_LCD_COM_COUNT)) ? 1U : 0U;
}

static uint8_t HAL_LCD_ComToMask(uint8_t com)
{
  return (uint8_t)(1U << (com - 1U));
}

static volatile uint8_t *HAL_LCD_GetMcuSegRegister(uint8_t mcu_seg)
{
  volatile uint8_t *base;
  volatile uint8_t *result;

  base = (volatile uint8_t *)&SEG0;

  if (mcu_seg <= 25U)
  {
    result = &base[mcu_seg];
  }
  else
  {
    result = &base[mcu_seg + 1U];
  }

  return result;
}

static volatile uint8_t *HAL_LCD_GetRegisterFromLcdPin(uint8_t lcd_pin)
{
  uint8_t mcu_seg;
  volatile uint8_t *result;

  if (HAL_LCD_IsValidPin(lcd_pin))
  {
    mcu_seg = s_lcd_pin_to_mcu_seg[lcd_pin - 1U];
    result = HAL_LCD_GetMcuSegRegister(mcu_seg);
  }
  else
  {
    result = (volatile uint8_t *)NULL;
  }

  return result;
}

/* --------------------------------------------------------------------------
 * Frame helper APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_ClearFrame(HAL_LCD_Frame_t frame)
{
  uint8_t i;

  if (frame != NULL)
  {
    for (i = 0U; i < HAL_LCD_FRAME_SIZE; i++)
    {
      frame[i] = 0x00U;
    }
  }
}

void HAL_LCD_AllOnFrame(HAL_LCD_Frame_t frame)
{
  uint8_t i;

  if (frame != NULL)
  {
    for (i = 0U; i < HAL_LCD_FRAME_SIZE; i++)
    {
      frame[i] = 0xFFU;
    };
  }
}

/* --------------------------------------------------------------------------
 * LCD RAM write APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_WriteFrame(const HAL_LCD_Frame_t frame)
{
  uint8_t lcd_pin;
  volatile uint8_t *seg_reg;

  if (frame != NULL)
  {
    for (lcd_pin = 1U; lcd_pin <= HAL_LCD_SEG_PIN_COUNT; lcd_pin++)
    {
      seg_reg = HAL_LCD_GetRegisterFromLcdPin(lcd_pin);

      if (seg_reg != (volatile uint8_t *)0)
      {
        *seg_reg = frame[lcd_pin - 1U];
      }
    }
  }
}

void HAL_LCD_WriteRaw(const uint8_t *buffer, uint8_t length)
{
  uint8_t lcd_pin;
  uint8_t clamped_length;
  volatile uint8_t *seg_reg;

  if (buffer != (const uint8_t *)NULL)
  {
    clamped_length = (length > HAL_LCD_SEG_PIN_COUNT) ? HAL_LCD_SEG_PIN_COUNT : length;

    for (lcd_pin = 1U; lcd_pin <= clamped_length; lcd_pin++)
    {
      seg_reg = HAL_LCD_GetRegisterFromLcdPin(lcd_pin);

      if (seg_reg != (volatile uint8_t *)NULL)
      {
        *seg_reg = buffer[lcd_pin - 1U];
      }
    }
  }
}

/* --------------------------------------------------------------------------
 * Direct display APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_Clear(void)
{
  HAL_LCD_Frame_t frame;

  HAL_LCD_ClearFrame(frame);
  HAL_LCD_WriteFrame(frame);
}

void HAL_LCD_AllOn(void)
{
  HAL_LCD_Frame_t frame;

  HAL_LCD_AllOnFrame(frame);
  HAL_LCD_WriteFrame(frame);
}

/* --------------------------------------------------------------------------
 * Frame crosspoint APIs
 * -------------------------------------------------------------------------- */
void HAL_LCD_SetCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com)
{
  uint8_t mask;

  if ((frame != NULL) && HAL_LCD_IsValidPin(lcd_pin) && HAL_LCD_IsValidCom(com))
  {
    mask = HAL_LCD_ComToMask(com);
    frame[lcd_pin - 1U] |= mask;
  }
}

void HAL_LCD_ClearCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com)
{
  uint8_t mask;

  if ((frame != NULL) && HAL_LCD_IsValidPin(lcd_pin) && HAL_LCD_IsValidCom(com))
  {
    mask = HAL_LCD_ComToMask(com);
    frame[lcd_pin - 1U] &= (uint8_t)~mask;
  }
}

void HAL_LCD_WriteCrossPointInFrame(HAL_LCD_Frame_t frame, uint8_t lcd_pin, uint8_t com, uint8_t on)
{
  if (on != 0U)
  {
    HAL_LCD_SetCrossPointInFrame(frame, lcd_pin, com);
  }
  else
  {
    HAL_LCD_ClearCrossPointInFrame(frame, lcd_pin, com);
  }
}

/* --------------------------------------------------------------------------
 * Frame segment API
 * -------------------------------------------------------------------------- */

void HAL_LCD_SetSegmentInFrame(HAL_LCD_Frame_t frame, const HAL_LCD_Segment_t *segment)
{
  if (segment != (const HAL_LCD_Segment_t *)NULL)
  {
    HAL_LCD_SetCrossPointInFrame(frame, segment->lcd_pin, segment->com);
  }
}

void HAL_LCD_ClearSegmentInFrame(HAL_LCD_Frame_t frame, const HAL_LCD_Segment_t *segment)
{
  if (segment != (const HAL_LCD_Segment_t *)NULL)
  {
    HAL_LCD_ClearCrossPointInFrame(frame, segment->lcd_pin, segment->com);
  }
}

void HAL_LCD_WriteSegmentInFrame(HAL_LCD_Frame_t frame,
                                 const HAL_LCD_Segment_t *segment,
                                 uint8_t on)
{
  if (on != 0U)
  {
    HAL_LCD_SetSegmentInFrame(frame, segment);
  }
  else
  {
    HAL_LCD_ClearSegmentInFrame(frame, segment);
  }
}

/* --------------------------------------------------------------------------
 * Direct LCD RAM crosspoint APIs
 * -------------------------------------------------------------------------- */

void HAL_LCD_SetCrossPoint(uint8_t lcd_pin, uint8_t com)
{
  volatile uint8_t *seg_reg;
  uint8_t mask;

  if (HAL_LCD_IsValidPin(lcd_pin) && HAL_LCD_IsValidCom(com))
  {
    seg_reg = HAL_LCD_GetRegisterFromLcdPin(lcd_pin);
    mask = HAL_LCD_ComToMask(com);

    if (seg_reg != (volatile uint8_t *)NULL)
    {
      *seg_reg |= mask;
    }
  }
}

void HAL_LCD_ClearCrossPoint(uint8_t lcd_pin, uint8_t com)
{
  volatile uint8_t *seg_reg;
  uint8_t mask;

  if (HAL_LCD_IsValidPin(lcd_pin) && HAL_LCD_IsValidCom(com))
  {
    seg_reg = HAL_LCD_GetRegisterFromLcdPin(lcd_pin);
    mask = HAL_LCD_ComToMask(com);

    if (seg_reg != (volatile uint8_t *)NULL)
    {
      *seg_reg &= (uint8_t)~mask;
    }
  }
}

void HAL_LCD_WriteCrossPoint(uint8_t lcd_pin, uint8_t com, uint8_t on)
{
  if (on != 0U)
  {
    HAL_LCD_SetCrossPoint(lcd_pin, com);
  }
  else
  {
    HAL_LCD_ClearCrossPoint(lcd_pin, com);
  }
}
