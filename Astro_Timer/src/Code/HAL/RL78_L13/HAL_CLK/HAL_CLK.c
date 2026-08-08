/* HAL_CLK.c
 * Hardware abstraction for the Clock peripheral — RL78/L13 implementation.
 */

#include "HAL_CLK.h"

/*
 * CMC register bit summary:
 *
 * bit7 EXCLK   = 0 : X2 used for crystal/resonator, not external clock input
 * bit6 OSCSEL  = 1 : X1 oscillation mode
 *
 * bit5 EXCLKS  = 0 : XT2 used for crystal, not external subsystem clock input
 * bit4 OSCSELS = 1 : XT1 oscillation mode
 *
 * bit3 Reserved = 0
 *
 * bit2 AMPHS1  = 0 : XT1 normal oscillation
 * bit1 AMPHS0  = 1 : XT1 normal oscillation
 *
 * bit0 AMPH    = 1 : X1 frequency > 10 MHz and <= 20 MHz
 *
 * For 16 MHz X1 crystal + 32.768 kHz XT1 crystal:
 * CMC = 0b0101_0011 = 0x53
 */

// We will be using 16 MHz X1 crystal and 32.768 kHz XT1 crystal, so set CMC accordingly.
#define CMC_VALUE (0x53U)

/*
 * CKC Register bit summary:
 *
 * bit7 CLS: Read Only - Gives status of CPU/peripheral hardware clock selection.
 * bit6 CSS  = 0 :If set to 0, then Main system clock is selected as CPU/peripheral hardware clock.
 *                If set to 1, then Subsystem clock is selected as CPU/peripheral hardware clock.
 * bit5 MCS: Read Only - Gives status of Main system clock selection.
 * bit4 MCM0 = 1 :If set to 0, then High Speed On Chip Oscillator (HOCO) is selected as main system
 * clock. If set to 1, then High Speed system clock is selected as main system clock.
 *
 * bits3 - 0 are reserved.
 */

// We are using High Speed system clock (fMX = 16MHz) as main system clock (fMAIN).
#define CKC_VALUE (0x10U)
#define MCS_MASK  (1U << 5U)
#define CLS_MASK  (1U << 7U)

/*
 * CSC Register bit summary:
 *
 * bit7 MSTOP  = 0 : X1 oscillator operating
 * bit6 XTSTOP = 0 : XT1 oscillator operating
 * bit5 - 1 : Reserved
 * bit0 HIOSTOP = 1 : HOCO stopped
 */
// We need to run HOCO initially to start the CPU, but we will stop it after switching to X1.
#define CSC_MSTOP   (0x80U)
#define CSC_XTSTOP  (0x40U)
#define CSC_HIOSTOP (0x01U)

/*
 * OSTS Register bit summary:
 *
 * bit7 - 3 : Reserved
 * bit2 OSTS2 = 1: Oscillation stabilization time
 * bit1 OSTS1 = 1: Oscillation stabilization time
 * bit0 OSTS0 = 1: Oscillation stabilization time
 */
// We will use the maximum stabilization time for safety. (2^18 / 16MHz = 16.384 ms)
#define OSTS_VALUE (0x07U)


/*
 * OSTC Register bit summary:
 *
 * bit8 - 0 : Oscillation stabilization time counter
 */
// We will wait until OSTC reaches 0xFF for debug-safe wait.
#define OSTC_VALUE (0xFFU)

/*
 * OSMC Register bit summary:
 *
 * bit7 RTCLPC
 * bit4 WUTMMCK0 = 0 : RTC2 / 12-bit interval timer / LCD controller use fSUB.
 */
#define OSMC_VALUE (0x10U)

static void DelayForStabilization(void)
{
  /*
   * XT1 stabilization is not checked by OSTC.
   * Manual says wait by software for subsystem clock stabilization.
   *
   * This is a conservative debug delay.
   * Replace later with board-characterized startup timing.
   */
  volatile uint32_t count = 200000UL;

  while (count-- != 0UL)
  {
    NOP();
  }
}

void HAL_CLK_Init(void)
{
  /*
   * IMPORTANT:
   * CMC can be written only once after reset.
   * Call this very early after reset, before starting X1/XT1.
   */
  CMC = CMC_VALUE;

  /*
   * Select X1 oscillation stabilization wait time.
   */
  OSTS = OSTS_VALUE;

  /*
   * Start X1 and XT1 oscillators.
   * Keep HOCO running for now because CPU is still running from HOCO.
   */
  CSC &= (uint8_t) ~(CSC_MSTOP | CSC_XTSTOP);

  /*
   * Wait for X1 oscillator stabilization.
   * OSTC is used for X1 stabilization status.
   */
  while (OSTC != OSTC_VALUE)
  {
    ;
  }

  /*
   * For XT1/Fsub we have to use Software Delay.
   */
  DelayForStabilization();

  /*
   * Select fSUB for RTC2, 12-bit interval timer, and LCD controller source group.
   * This is needed for RTC calendar operation.
   */
  OSMC &= (uint8_t)~OSMC_VALUE;

  /*
   * Select high-speed system clock fMX as main system clock fMAIN.
   * Keep CSS = 0, so fCLK = fMAIN.
   */
  CKC = CKC_VALUE;

  /*
   * Wait until main system clock status says fMAIN = fMX.
   * MCS = bit5.
   */
  while ((CKC & MCS_MASK) == 0U)
  {
    ;
  }

  /*
   * Confirm fCLK is main system clock, not subsystem clock.
   * CLS = bit7 should be 0.
   */
  while ((CKC & CLS_MASK) != 0U)
  {
    ;
  }

  /*
   * Now CPU/peripheral clock is external 16 MHz X1.
   * Stop HOCO to reduce current/noise.
   */
  CSC |= CSC_HIOSTOP;
}
