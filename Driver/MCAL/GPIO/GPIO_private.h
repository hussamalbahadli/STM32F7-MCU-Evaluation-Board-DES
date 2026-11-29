/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : GPIO_private.h                                    */
/* Target   : STM32F746ZG                                       */
/* Ref      : RM0385 - Section 6.4                              */
/****************************************************************/
#ifndef GPIO_PRIVATE_H
#define GPIO_PRIVATE_H

/*------------------ 01. Base Address ------------------*/
#define GPIOA_BASE_ADDRESS  0x40020000UL
#define GPIO_PORT_SPACING   0x400UL
#define GPIO_BASE(PORT)     (GPIOA_BASE_ADDRESS + ((PORT) * GPIO_PORT_SPACING))

/* Reference only — computed by GPIO_BASE(PORT):
 *   GPIOB 0x40020400   GPIOC 0x40020800   GPIOD 0x40020C00
 *   GPIOE 0x40021000   GPIOF 0x40021400   GPIOG 0x40021800
 *   GPIOH 0x40021C00   GPIOI 0x40022000   GPIOJ 0x40022400
 *   GPIOK 0x40022800
 */

#endif
