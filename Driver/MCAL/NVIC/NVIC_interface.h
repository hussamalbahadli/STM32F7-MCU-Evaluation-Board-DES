/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : NVIC_interface.h                                  */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.2 (NVIC)                       */
/****************************************************************/
#ifndef NVIC_INTERFACE_H
#define NVIC_INTERFACE_H

#include "STD_TYPES.h"

/*------------------ 01. Function Prototypes ------------------*/
void NVIC_voidEnableInterrupt(u8 Copy_u8IntId);
void NVIC_voidDisableInterrupt(u8 Copy_u8IntId);
void NVIC_voidSetPendingFlag(u8 Copy_u8IntId);
void NVIC_voidClearPendingFlag(u8 Copy_u8IntId);
void NVIC_voidSetPriority(u8 Copy_u8IntId, u8 Copy_u8Priority);

#endif
