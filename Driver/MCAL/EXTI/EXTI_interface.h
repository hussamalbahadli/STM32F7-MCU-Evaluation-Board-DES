/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : EXTI_interface.h                                  */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - EXTI and SYSCFG                          */
/****************************************************************/
#ifndef EXTI_INTERFACE_H
#define EXTI_INTERFACE_H

#include "STD_TYPES.h"

/*------------------ 01. Trigger Options ------------------*/
#define EXTI_RISING         0
#define EXTI_FALLING        1
#define EXTI_BOTH           2

/*------------------ 02. Function Prototypes ------------------*/
void EXTI_voidSetPort(u8 Copy_u8Line, u8 Copy_u8PortId);
void EXTI_voidSetTrigger(u8 Copy_u8Line, u8 Copy_u8Trigger);
void EXTI_voidEnableLine(u8 Copy_u8Line);
void EXTI_voidDisableLine(u8 Copy_u8Line);
void EXTI_voidClearPendingFlag(u8 Copy_u8Line);

#endif
