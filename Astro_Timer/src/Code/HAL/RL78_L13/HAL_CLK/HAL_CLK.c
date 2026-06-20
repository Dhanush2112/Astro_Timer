/* HAL_CLK.c
 * Hardware abstraction for the Clock peripheral — RL78/L13 implementation.
 */

#include "HAL_CLK.h"

void HAL_CLK_Init(void)
{
  /* Enable XT1 oscillator */
  CMC |= (1U << 6);     // XT1EN = 1

  /* Set stabilization time */
  OSTS = 0x06U;         // 2^14 cycles

  /* Wait for stabilization */
  while (OSTC != 0U)
  {
      ;
  }

  /* Select XT1 as main clock */
  MCM0 = 0x01U;

  /* Optional: stop high-speed oscillator */
  CSC |= (1U << 0);     // HIOSTOP = 1
}
