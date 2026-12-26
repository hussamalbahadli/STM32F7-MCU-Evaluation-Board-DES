/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : EXTI_private.h                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - EXTI and SYSCFG                          */
/****************************************************************/
#ifndef EXTI_PRIVATE_H
#define EXTI_PRIVATE_H

/*------------------ 01. Base Addresses ------------------*/
#define EXTI_BASE_ADDRESS   0x40013C00UL
#define SYSCFG_BASE_ADDRESS 0x40013800UL

/*------------------ 02. Register Offsets ------------------*/
#define EXTI_IMR_OFFSET     0x00UL      /* interrupt mask            */
#define EXTI_RTSR_OFFSET    0x08UL      /* rising edge trigger       */
#define EXTI_FTSR_OFFSET    0x0CUL      /* falling edge trigger      */
#define EXTI_SWIER_OFFSET   0x10UL      /* software trigger          */
#define EXTI_PR_OFFSET      0x14UL      /* pending, write 1 to clear */
#define SYSCFG_EXTICR_OFFSET 0x08UL     /* EXTICR1, port select     */

/*------------------ 03. Register Definitions ------------------*/
#define EXTI_IMR            (*(volatile u32 *)(EXTI_BASE_ADDRESS + EXTI_IMR_OFFSET))
#define EXTI_RTSR           (*(volatile u32 *)(EXTI_BASE_ADDRESS + EXTI_RTSR_OFFSET))
#define EXTI_FTSR           (*(volatile u32 *)(EXTI_BASE_ADDRESS + EXTI_FTSR_OFFSET))
#define EXTI_SWIER          (*(volatile u32 *)(EXTI_BASE_ADDRESS + EXTI_SWIER_OFFSET))
#define EXTI_PR             (*(volatile u32 *)(EXTI_BASE_ADDRESS + EXTI_PR_OFFSET))
/* n = line / 4 (0..3), field = line % 4, 4 bits each */
#define SYSCFG_EXTICR(n)    (*(volatile u32 *)(SYSCFG_BASE_ADDRESS + SYSCFG_EXTICR_OFFSET + ((n) * 4)))

/*------------------ 04. Limits ------------------*/
#define EXTI_LINE_COUNT     16          /* GPIO lines 0..15   */
#define EXTI_PORT_MAX       10          /* last port is PORTK */

#endif
