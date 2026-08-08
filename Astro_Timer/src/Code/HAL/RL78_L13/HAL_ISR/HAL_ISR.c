/* HAL_ISR.c
 * Interrupt Service Routines for the RL78/L13 platform.
 */

#include "HAL_ISR.h"

void TAU_Channel0_ISR(void)
{
  /* Clear interrupt flag */
  TMIF00 = 0U;

  /* Set flag for 5-second interval event */
  HAL_TMR_5sCallback();
}
