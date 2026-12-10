/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : STK_private.h                                     */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.4 (SysTick timer)              */
/****************************************************************/
#ifndef STK_PRIVATE_H
#define STK_PRIVATE_H

/*------------------ 01. Base Address ------------------*/
#define STK_BASE_ADDRESS    0xE000E010UL

/*------------------ 02. Register Definitions ------------------*/
#define STK_CTRL            (*(volatile u32 *)(STK_BASE_ADDRESS + 0x00))
#define STK_LOAD            (*(volatile u32 *)(STK_BASE_ADDRESS + 0x04))
#define STK_VAL             (*(volatile u32 *)(STK_BASE_ADDRESS + 0x08))
#define STK_CALIB           (*(volatile u32 *)(STK_BASE_ADDRESS + 0x0C))

/*------------------ 03. STK_CTRL Bits ------------------*/
#define STK_CTRL_ENABLE     0
#define STK_CTRL_TICKINT    1
#define STK_CTRL_CLKSOURCE  2
#define STK_CTRL_COUNTFLAG  16

/*------------------ 04. Clock Source Options ------------------*/
#define STK_CLK_AHB         1   /* CLKSOURCE = 1: processor clock (HCLK) */
#define STK_CLK_AHB_DIV8    2   /* CLKSOURCE = 0: HCLK / 8 (external ref) */

/*------------------ 05. Ticks per Millisecond ------------------*/
/* Needs STK_config.h included before this file (for STK_CLK_SOURCE). */
#if STK_CLK_SOURCE == STK_CLK_AHB
#define STK_TICKS_PER_MS    16000UL     /* 16 MHz x 1 ms */
#elif STK_CLK_SOURCE == STK_CLK_AHB_DIV8
#define STK_TICKS_PER_MS    2000UL      /*  2 MHz x 1 ms */
#else
#error "STK: STK_CLK_SOURCE not defined - include STK_config.h before STK_private.h"
#endif

#endif
