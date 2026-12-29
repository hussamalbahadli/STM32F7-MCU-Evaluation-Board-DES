/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : GPIO_interface.h                                  */
/* Target   : STM32F746ZG                                       */
/* Ref      : RM0385 - Section 6.4                              */
/****************************************************************/
#ifndef GPIO_INTERFACE_H
#define GPIO_INTERFACE_H

#include "STD_TYPES.h"
#include "BIT_MATH.h"

/*------------------ 01. Port IDs ------------------*/
#define GPIO_PORTA  0
#define GPIO_PORTB  1
#define GPIO_PORTC  2
#define GPIO_PORTD  3
#define GPIO_PORTE  4
#define GPIO_PORTF  5
#define GPIO_PORTG  6
#define GPIO_PORTH  7
#define GPIO_PORTI  8
#define GPIO_PORTJ  9
#define GPIO_PORTK  10

/*------------------ 02. Pin IDs ------------------*/
#define GPIO_PIN0   0
#define GPIO_PIN1   1
#define GPIO_PIN2   2
#define GPIO_PIN3   3
#define GPIO_PIN4   4
#define GPIO_PIN5   5
#define GPIO_PIN6   6
#define GPIO_PIN7   7
#define GPIO_PIN8   8
#define GPIO_PIN9   9
#define GPIO_PIN10  10
#define GPIO_PIN11  11
#define GPIO_PIN12  12
#define GPIO_PIN13  13
#define GPIO_PIN14  14
#define GPIO_PIN15  15

/*------------------ 03. Pin Values ------------------*/
#define GPIO_HIGH   1
#define GPIO_LOW    0

/*------------------ 04. Pin Modes ------------------*/
/* u8 layout: bits 7:5 unused | bits 4:3 MODER | bit 2 OTYPER | bits 1:0 PUPDR */
#define GPIO_INPUT_FLOATING     0x00    /* 000 00 0 00 */
#define GPIO_INPUT_PULLUP       0x01    /* 000 00 0 01 */
#define GPIO_INPUT_PULLDOWN     0x02    /* 000 00 0 10 */
#define GPIO_OUTPUT_PUSHPULL    0x08    /* 000 01 0 00 */
#define GPIO_OUTPUT_OPENDRAIN   0x0C    /* 000 01 1 00 */
#define GPIO_AF_PUSHPULL        0x10    /* 000 10 0 00 */
#define GPIO_ANALOG             0x18    /* 000 11 0 00 */

/*------------------ 05. Function Prototypes ------------------*/
void GPIO_voidSetPinDirection(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8Mode);
void GPIO_voidSetPinValue(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8Value);
u8   GPIO_u8GetPinValue(u8 Copy_u8PortId, u8 Copy_u8PinId);
void GPIO_voidTogglePin(u8 Copy_u8PortId, u8 Copy_u8PinId);
void GPIO_voidSetAlternateFunction(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8AfId);

#endif
