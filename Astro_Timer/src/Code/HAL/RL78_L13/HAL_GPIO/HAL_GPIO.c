/* HAL_GPIO.c
 * Hardware abstraction for digital output channels (relays) — RL78/L13 implementation.
 */

#include "HAL_GPIO.h"

/* Channel index mapping:
 *   channel 0 → Relay 1 (P30)
 *   channel 1 → Relay 2 (P77) */

void HAL_GPIO_Init(void)
{
  // Set Relay pins as outputs
  GPIO_SET_OUTPUT(RELAY1_DIR, RELAY1_PIN);
  GPIO_SET_OUTPUT(RELAY2_DIR, RELAY2_PIN);

  // Set Backlight pin as output
  GPIO_SET_OUTPUT(BACKLIGHT_DIR, BACKLIGHT_PIN);

  // Set Relay 1 to low (off) and Relay 2 to high (on) at startup for testing
  //GPIO_CLR(RELAY1_PORT, RELAY1_PIN);
  //GPIO_SET(RELAY2_PORT, RELAY2_PIN);

  // Set Backlight to high (ON) at startup
  //GPIO_CLR(BACKLIGHT_PORT, BACKLIGHT_PIN);
}
