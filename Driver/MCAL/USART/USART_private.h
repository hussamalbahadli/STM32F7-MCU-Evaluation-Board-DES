/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : USART_private.h                                   */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - Section 31 (USART)                       */
/****************************************************************/
#ifndef USART_PRIVATE_H
#define USART_PRIVATE_H

/*------------------ 01. Base Address ------------------*/
#define USART3_BASE_ADDRESS 0x40004800UL

/*------------------ 02. Register Offsets ------------------*/
#define USART_CR1_OFFSET    0x00UL      /* control: enable, TX, RX */
#define USART_BRR_OFFSET    0x0CUL      /* baud rate               */
#define USART_ISR_OFFSET    0x1CUL      /* status flags            */
#define USART_RDR_OFFSET    0x24UL      /* received byte           */
#define USART_TDR_OFFSET    0x28UL      /* byte to send            */

/*------------------ 03. Register Definitions ------------------*/
#define USART3_CR1          (*(volatile u32 *)(USART3_BASE_ADDRESS + USART_CR1_OFFSET))
#define USART3_BRR          (*(volatile u32 *)(USART3_BASE_ADDRESS + USART_BRR_OFFSET))
#define USART3_ISR          (*(volatile u32 *)(USART3_BASE_ADDRESS + USART_ISR_OFFSET))
#define USART3_RDR          (*(volatile u32 *)(USART3_BASE_ADDRESS + USART_RDR_OFFSET))
#define USART3_TDR          (*(volatile u32 *)(USART3_BASE_ADDRESS + USART_TDR_OFFSET))

/*------------------ 04. Bit Numbers ------------------*/
#define USART_CR1_UE        0       /* USART enable    */
#define USART_CR1_RE        2       /* receiver enable */
#define USART_CR1_TE        3       /* transmitter     */
#define USART_ISR_RXNE      5       /* byte received   */
#define USART_ISR_TXE       7       /* TDR is empty    */

#endif
