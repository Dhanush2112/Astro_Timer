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
  /* Supply clock to TAU0 */
  TAU0EN = 1U;
  NOP();

  /* Stop channel 0 */
  TT0 |= 0x0001U;

  /*
    * CKM0 = fCLK / 32768
    *
    * TPS0
    * PRS0 = 15
    */
  TPS0 = 0x000FU;

  /*
    * Channel 0:
    * Interval timer mode
    * Clock source = CKM0
    */
  TMR00 = 0x0000U;

  /*
    * 5-second period
    *
    * Period = (TDR00 + 1) / (16MHz / 32768)
    */
  TDR00 = 2440U;

  /* Clear interrupt flag */
  TMIF00 = 0U;

  /* Enable interrupt */
  TMMK00 = 0U;

  /* Optional priority */
  TMPR100 = 1U;
  TMPR000 = 1U;

  /* Start timer */
  TS0 |= 0x0001U;
}

