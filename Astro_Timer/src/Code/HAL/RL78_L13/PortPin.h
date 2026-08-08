/* HAL/RL78_L13/PortPin.h
 *
 * ------------------------------------------------------------------------------
 *
 * Author: Loga Subramanian
 *
 * Definitions for RL78/L13 port and pin mappings, and GPIO convenience macros.
 *
 * Year: 2026
 *
 * ------------------------------------------------------------------------------
 */

#ifndef HAL_RL78_L13_PORTPIN_H_
#define HAL_RL78_L13_PORTPIN_H_

#include "iodefine.h"

// Port output-latch register aliases
#define PORT0                                   P0
#define PORT1                                   P1
#define PORT2                                   P2
#define PORT3                                   P3
#define PORT4                                   P4
#define PORT5                                   P5
#define PORT6                                   P6
#define PORT7                                   P7
#define PORT12                                  P12
#define PORT13                                  P13

// Port mode (direction) register aliases
#define PORT_0_DIR                               PM0
#define PORT_1_DIR                               PM1
#define PORT_2_DIR                               PM2
#define PORT_3_DIR                               PM3
#define PORT_4_DIR                               PM4
#define PORT_5_DIR                               PM5
#define PORT_6_DIR                               PM6
#define PORT_7_DIR                               PM7
#define PORT_12_DIR                              PM12
#define PORT_13_DIR                              PM13

// Pin bitmask constants
#define PIN_0                                   (1U << 0U)
#define PIN_1                                   (1U << 1U)
#define PIN_2                                   (1U << 2U)
#define PIN_3                                   (1U << 3U)
#define PIN_4                                   (1U << 4U)
#define PIN_5                                   (1U << 5U)
#define PIN_6                                   (1U << 6U)
#define PIN_7                                   (1U << 7U)

// Relay 1 output — P30, pin 32 (drives NPN Q2/BC847 base via R25)
#define RELAY1_PIN                              PIN_5
#define RELAY1_PORT                             PORT4
#define RELAY1_DIR                              PORT_4_DIR

// Relay 2 output — P77, pin 33 (drives NPN Q3/BC847 base via R26)
#define RELAY2_PIN                              PIN_4
#define RELAY2_PORT                             PORT4
#define RELAY2_DIR                              PORT_4_DIR

// Key inputs (active-low, pull-up resistors fitted)
#define KEY1_PIN                                PIN_6  // P76 / KR6, pin 34
#define KEY1_PORT                               PORT7
#define KEY1_DIR                                PORT_7_DIR

#define KEY2_PIN                                PIN_5  // P75 / KR5, pin 35
#define KEY2_PORT                               PORT7
#define KEY2_DIR                                PORT_7_DIR

#define KEY3_PIN                                PIN_4  // P74 / KR4, pin 36
#define KEY3_PORT                               PORT7
#define KEY3_DIR                                PORT_7_DIR

#define KEY4_PIN                                PIN_3  // P73 / KR3, pin 37
#define KEY4_PORT                               PORT7
#define KEY4_DIR                                PORT_7_DIR

#define KEY5_PIN                                PIN_3  // P33 / INTP4, pin 29
#define KEY5_PORT                               PORT3
#define KEY5_DIR                                PORT_3_DIR

// Backlight output — P41, pin 8 (gate drive for P-FET VB2470 via R7)
#define BACKLIGHT_PIN                           PIN_2
#define BACKLIGHT_PORT                          PORT4
#define BACKLIGHT_DIR                           PORT_4_DIR

// External interrupt input — P137 / INTP0, pin 13
#define INTP0_PIN                               PIN_7
#define INTP0_PORT                              PORT13
#define INTP0_DIR                               PORT_13_DIR

// ADC input — P21 / ANI0, pin 79 (battery / supply voltage monitor)
#define ADC1_PIN                                PIN_1
#define ADC1_PORT                               PORT2
#define ADC1_DIR                                PORT_2_DIR

// LCD controller reserved pin masks
// Pins below are driven by the LCD peripheral and must never be used as GPIO.
#define LCD_RESERVED_PORT0_PINS                 (0xFFU)                                     // P00-P07  = SEG43-SEG50
#define LCD_RESERVED_PORT1_PINS                 (0xFFU)                                     // P10-P17  = SEG35-SEG42
#define LCD_RESERVED_PORT2_PINS                 (PIN_2|PIN_3|PIN_4|PIN_5|PIN_6|PIN_7)       // P22-P27  = SEG29-SEG34
#define LCD_RESERVED_PORT3_PINS                 (PIN_1|PIN_2|PIN_4|PIN_5)                   // P31/P32/P34/P35 = SEG21-SEG25
#define LCD_RESERVED_PORT4_PINS                 (PIN_6|PIN_7)                               // P46/P47  = SEG26-SEG27
#define LCD_RESERVED_PORT5_PINS                 (0xFFU)                                     // P50-P57  = SEG4-SEG11
#define LCD_RESERVED_PORT6_PINS                 (0x00U)                                     // no LCD pins on PORT6
#define LCD_RESERVED_PORT7_PINS                 (PIN_0|PIN_1|PIN_2)                         // P70-P72  = SEG12-SEG14
#define LCD_RESERVED_PORT12_PINS                (0x00U)                                     // no LCD pins on PORT12
#define LCD_RESERVED_PORT13_PINS                (PIN_0)                                     // P130     = SEG28

#endif /* HAL_RL78_L13_PORTPIN_H_ */
