/* HAL_GPIO.h
 * Hardware abstraction for digital output channels (relays).
 */

#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include "HAL_Common.h"

// GPIO convenience macros

typedef enum GPIO_Pin_State_t
{
  GPIO_PIN_LOW = 0,
  GPIO_PIN_HIGH = 1
} GPIO_Pin_State;

typedef enum GPIO_Pin_Direction_t
{
  GPIO_DIRECTION_INPUT = 1,
  GPIO_DIRECTION_OUTPUT = 0
} GPIO_Pin_Direction;

#define GPIO_PORT_DIR(port)                     PORT_##port##_DIR

#define GPIO_SET(port, pin)                     ((port) |=  (uint8_t)(pin))
#define GPIO_CLR(port, pin)                     ((port) &= ~(uint8_t)(pin))
#define GPIO_TOGGLE(port, pin)                  ((port) ^=  (uint8_t)(pin))
#define GPIO_GET(port, pin)                     ((port) &   (uint8_t)(pin))
#define GPIO_SET_OUTPUT(dir, pin)               ((dir)  &= ~(uint8_t)(pin))
#define GPIO_SET_INPUT(dir, pin)                ((dir)  |=  (uint8_t)(pin))

void HAL_GPIO_Init(void);
void HAL_GPIO_SetPinState(uint8_t port, uint8_t pin, GPIO_Pin_State state);
GPIO_Pin_State HAL_GPIO_GetPinState(uint8_t port, uint8_t pin);
void HAL_GPIO_TogglePinState(uint8_t port, uint8_t pin);
void HAL_GPIO_SetPinDirection(uint8_t port, uint8_t pin, GPIO_Pin_Direction direction);

#endif /* HAL_GPIO_H */
