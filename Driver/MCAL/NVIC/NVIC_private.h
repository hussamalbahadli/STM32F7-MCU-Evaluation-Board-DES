/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : NVIC_private.h                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.2 (NVIC)                       */
/****************************************************************/
#ifndef NVIC_PRIVATE_H
#define NVIC_PRIVATE_H

/*------------------ 01. Base Address ------------------*/
#define NVIC_BASE_ADDRESS   0xE000E100UL

/*------------------ 02. Register Offsets ------------------*/
#define NVIC_ISER_OFFSET    0x000UL     /* 0xE000E100 - 0xE000E100 */
#define NVIC_ICER_OFFSET    0x080UL     /* 0xE000E180 - 0xE000E100 */
#define NVIC_ISPR_OFFSET    0x100UL     /* 0xE000E200 - 0xE000E100 */
#define NVIC_ICPR_OFFSET    0x180UL     /* 0xE000E280 - 0xE000E100 */
#define NVIC_IABR_OFFSET    0x200UL     /* 0xE000E300 - 0xE000E100 */
#define NVIC_IPR_OFFSET     0x300UL     /* 0xE000E400 - 0xE000E100 */

/*------------------ 03. Register Definitions ------------------*/
/* ISER..IABR: n = register index (IRQn / 32), bit = IRQn % 32 */
#define NVIC_ISER(n)    (*(volatile u32 *)(NVIC_BASE_ADDRESS + NVIC_ISER_OFFSET + ((n) * 4)))
#define NVIC_ICER(n)    (*(volatile u32 *)(NVIC_BASE_ADDRESS + NVIC_ICER_OFFSET + ((n) * 4)))
#define NVIC_ISPR(n)    (*(volatile u32 *)(NVIC_BASE_ADDRESS + NVIC_ISPR_OFFSET + ((n) * 4)))
#define NVIC_ICPR(n)    (*(volatile u32 *)(NVIC_BASE_ADDRESS + NVIC_ICPR_OFFSET + ((n) * 4)))
#define NVIC_IABR(n)    (*(volatile u32 *)(NVIC_BASE_ADDRESS + NVIC_IABR_OFFSET + ((n) * 4)))
#define NVIC_IPR(n)     (*(volatile u8  *)(NVIC_BASE_ADDRESS + NVIC_IPR_OFFSET  + (n)))         /* n = IRQ number, one byte each */

/*------------------ 04. Interrupt Count ------------------*/
#define NVIC_IRQ_COUNT      98          /* IRQ 0..97 on STM32F746 */

/*------------------ 05. Priority ------------------*/
/* IPR byte: bits 7:4 = priority, bits 3:0 not implemented on STM32F7 */
#define NVIC_PRIORITY_SHIFT 4
#define NVIC_PRIORITY_MAX   15          /* 0 = highest, 15 = lowest */

#endif
