/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : STK_config.h                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.4 (SysTick timer)            */
/****************************************************************/
#ifndef STK_CONFIG_H
#define STK_CONFIG_H

/*------------------ 01. Clock Source ------------------*/
/* Options: STK_CLK_AHB      -> 16 MHz, one tick = 62.5 ns, max ~1.05 s
 *          STK_CLK_AHB_DIV8 ->  2 MHz, one tick = 0.5 us,  max ~8.4 s  */
#define STK_CLK_SOURCE      STK_CLK_AHB_DIV8

#endif
