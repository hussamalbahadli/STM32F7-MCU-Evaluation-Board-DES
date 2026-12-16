/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : NVIC_program.c                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.2 (NVIC)                       */
/****************************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "NVIC_interface.h"
#include "NVIC_config.h"
#include "NVIC_private.h"

/*------------------ 01. Enable Interrupt ------------------*/
void NVIC_voidEnableInterrupt(u8 Copy_u8IntId)
{
    if (Copy_u8IntId >= NVIC_IRQ_COUNT)
    {
        return;
    }

    NVIC_ISER(Copy_u8IntId / 32) = 1UL << (Copy_u8IntId % 32);   /* write-1: zeros do nothing */
}
