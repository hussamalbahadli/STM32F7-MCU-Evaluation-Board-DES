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

/*------------------ 02. Register Offsets ------------------*/
#define GPIO_MODER_OFFSET   0x00UL
#define GPIO_OTYPER_OFFSET  0x04UL
#define GPIO_OSPEEDR_OFFSET 0x08UL
#define GPIO_PUPDR_OFFSET   0x0CUL
#define GPIO_IDR_OFFSET     0x10UL
#define GPIO_ODR_OFFSET     0x14UL
#define GPIO_BSRR_OFFSET    0x18UL

/*------------------ 03. Register Definitions ------------------*/
#define GPIO_MODER(PORT)    (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_MODER_OFFSET))
#define GPIO_OTYPER(PORT)   (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_OTYPER_OFFSET))
#define GPIO_OSPEEDR(PORT)  (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_OSPEEDR_OFFSET))
#define GPIO_PUPDR(PORT)    (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_PUPDR_OFFSET))
#define GPIO_IDR(PORT)      (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_IDR_OFFSET))
#define GPIO_ODR(PORT)      (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_ODR_OFFSET))
#define GPIO_BSRR(PORT)     (*(volatile u32 *)(GPIO_BASE(PORT) + GPIO_BSRR_OFFSET))

/*------------------ 04. Output Speed Values (OSPEEDR) ------------------*/
#define GPIO_SPEED_LOW          0x0     /* 00 */
#define GPIO_SPEED_MEDIUM       0x1     /* 01 */
#define GPIO_SPEED_HIGH         0x2     /* 10 */
#define GPIO_SPEED_VERY_HIGH    0x3     /* 11 */

#endif
