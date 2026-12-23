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

/*------------------ 02. Disable Interrupt ------------------*/
void NVIC_voidDisableInterrupt(u8 Copy_u8IntId)
{
    if (Copy_u8IntId >= NVIC_IRQ_COUNT)
    {
        return;
    }

    NVIC_ICER(Copy_u8IntId / 32) = 1UL << (Copy_u8IntId % 32);
}

/*------------------ 03. Set Pending Flag ------------------*/
void NVIC_voidSetPendingFlag(u8 Copy_u8IntId)
{
    if (Copy_u8IntId >= NVIC_IRQ_COUNT)
    {
        return;
    }

    NVIC_ISPR(Copy_u8IntId / 32) = 1UL << (Copy_u8IntId % 32);
}

/*------------------ 04. Clear Pending Flag ------------------*/
void NVIC_voidClearPendingFlag(u8 Copy_u8IntId)
{
    if (Copy_u8IntId >= NVIC_IRQ_COUNT)
    {
        return;
    }

    NVIC_ICPR(Copy_u8IntId / 32) = 1UL << (Copy_u8IntId % 32);
}

/*------------------ 05. Set Priority ------------------*/
void NVIC_voidSetPriority(u8 Copy_u8IntId, u8 Copy_u8Priority)
{
    if (Copy_u8IntId >= NVIC_IRQ_COUNT || Copy_u8Priority > NVIC_PRIORITY_MAX)
    {
        return;
    }

    NVIC_IPR(Copy_u8IntId) = (Copy_u8Priority << NVIC_PRIORITY_SHIFT);
}
