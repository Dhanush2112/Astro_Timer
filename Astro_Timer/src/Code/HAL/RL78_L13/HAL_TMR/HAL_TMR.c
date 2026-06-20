/* HAL_TMR.c
 * Hardware abstraction for the Timer peripheral — RL78/L13 implementation.
 */

#include "HAL_TMR.h"

void HAL_TMR_Init(void)
{
  HAL_TMR_TAU0_Init();
}

void HAL_TMR_TAU0_Init()
{
	/*
	 * TAU0 Channel 0
	 * Interval timer: 5 seconds
	 * fCLK = 32.768 KHz (external)
	 * Prescaler = /8 → 4096 Hz
	 * TDR00 = 20480
	 */

  /* Enable TAU0 module */
  TAU0EN = 1U;

  /* Stop channel 0 before configuration */
  TT0 |= (1U << 0);

  /* Disable interrupt during setup */
  TMMK00 = 1U;
  TMIF00 = 0U;

  /*
   * Prescaler setting:
   * CK00 = fCLK / 16384
   *
   * TPS0 bits:
   * PRS03..PRS00 = 0b0011 → /8
   */
  TPS0 = 0x0003U;

  /*
   * TMR00 configuration:
   * - CK00 selected
   * - Software trigger
   * - Interval timer mode
   * - No output
   */
  TMR00 = 0x0000U;

  /* Set compare value for 5 seconds */
  TDR00 = 20480;

  /* Clear & enable interrupt */
  TMIF00 = 0U;
  TMMK00 = 0U;

  /* Start TAU0 channel 0 */
  TS0 |= (1U << 0);
}

