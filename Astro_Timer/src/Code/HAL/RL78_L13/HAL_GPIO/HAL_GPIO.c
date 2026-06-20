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
  HAL_GPIO_SetPinDirection(RELAY1_PORT, RELAY1_PIN, GPIO_DIRECTION_OUTPUT);
  HAL_GPIO_SetPinDirection(RELAY2_PORT, RELAY2_PIN, GPIO_DIRECTION_OUTPUT);

  // Set Relay 1 to low (off) and Relay 2 to high (on) at startup for testing
  HAL_GPIO_SetPinState(RELAY1_PORT, RELAY1_PIN, GPIO_PIN_LOW);
  HAL_GPIO_SetPinState(RELAY2_PORT, RELAY2_PIN, GPIO_PIN_HIGH);
}

void HAL_GPIO_SetPinState(uint8_t port, uint8_t pin, GPIO_Pin_State state)
{
  if (state == GPIO_PIN_HIGH)
  {
    GPIO_SET(port, pin);
  }
  else
  {
    GPIO_CLR(port, pin);
  }
}

void HAL_GPIO_TogglePinState(uint8_t port, uint8_t pin)
{
  GPIO_TOGGLE(port, pin);
}

GPIO_Pin_State HAL_GPIO_GetPinState(uint8_t port, uint8_t pin)
{
  return GPIO_GET(port, pin) ? GPIO_PIN_HIGH : GPIO_PIN_LOW;
}

void HAL_GPIO_SetPinDirection(uint8_t port, uint8_t pin, GPIO_Pin_Direction direction)
{
  volatile uint8_t *port_dir_reg;
  switch (port)
  {
    case 0:
      port_dir_reg = &PORT_0_DIR;
      break;
    case 1:
      port_dir_reg = &PORT_1_DIR;
      break;
    case 2:
      port_dir_reg = &PORT_2_DIR;
      break;
    case 3:
      port_dir_reg = &PORT_3_DIR;
      break;
    case 4:
      port_dir_reg = &PORT_4_DIR;
      break;
    case 5:
      port_dir_reg = &PORT_5_DIR;
      break;
    case 6:
      port_dir_reg = &PORT_6_DIR;
      break;
    case 7:
      port_dir_reg = &PORT_7_DIR;
      break;
    case 12:
      port_dir_reg = &PORT_12_DIR;
      break;
    case 13:
      port_dir_reg = &PORT_13_DIR;
      break; // valid ports
    default:
      assert (false);
      return; // invalid port, do nothing
  }
  if (direction == GPIO_DIRECTION_OUTPUT)
  {
      GPIO_SET_OUTPUT(*port_dir_reg, pin);
  }
  else
  {
      GPIO_SET_INPUT(*port_dir_reg, pin);
  }
}
