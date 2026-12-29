/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : USART_config.h                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - Section 31 (USART)                       */
/****************************************************************/
#ifndef USART_CONFIG_H
#define USART_CONFIG_H

/*------------------ 01. Baud Rate ------------------*/
#define USART_CLK_HZ        16000000UL  /* APB1 clock, must match the RCC driver */
#define USART_BAUD_RATE     115200UL    /* must match the PC terminal           */

#endif
