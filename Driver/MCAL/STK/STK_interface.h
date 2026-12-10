/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : STK_interface.h                                 */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.4 (SysTick timer)            */
/****************************************************************/
#ifndef STK_INTERFACE_H
#define STK_INTERFACE_H

#include "STD_TYPES.h"

/*------------------ 01. Function Prototypes ------------------*/
void STK_voidInit(void);
void STK_voidSetBusyWait(u32 Copy_u32Ticks);
void STK_voidDelayMs(u32 Copy_u32Ms);
void STK_voidSetIntervalPeriodic(u32 Copy_u32Ticks, void (*Copy_pvFunc)(void));
void STK_voidSetIntervalPeriodicMs(u32 Copy_u32Ms, void (*Copy_pvFunc)(void));
#endif
