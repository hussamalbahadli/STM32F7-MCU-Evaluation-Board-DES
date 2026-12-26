/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : EXTI_program.c                                    */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - EXTI and SYSCFG                          */
/****************************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "EXTI_interface.h"
#include "EXTI_config.h"
#include "EXTI_private.h"

/*------------------ 01. Set Port ------------------*/
void EXTI_voidSetPort(u8 Copy_u8Line, u8 Copy_u8PortId)
{
    if (Copy_u8Line >= EXTI_LINE_COUNT || Copy_u8PortId > EXTI_PORT_MAX)
    {
        return;
    }

    u8 Local_u8Shift = (Copy_u8Line % 4) * 4;   /* 4 bits per line */

    SYSCFG_EXTICR(Copy_u8Line / 4) &= ~(0x0000000FUL << Local_u8Shift);
    SYSCFG_EXTICR(Copy_u8Line / 4) |=  ((u32)Copy_u8PortId << Local_u8Shift);
}

/*------------------ 02. Set Trigger ------------------*/
void EXTI_voidSetTrigger(u8 Copy_u8Line, u8 Copy_u8Trigger)
{
    if (Copy_u8Line >= EXTI_LINE_COUNT || Copy_u8Trigger > EXTI_BOTH)
    {
        return;
    }

    /* Clear the old choice first */
    CLR_BIT(EXTI_RTSR, Copy_u8Line);
    CLR_BIT(EXTI_FTSR, Copy_u8Line);

    if (Copy_u8Trigger != EXTI_FALLING)     /* RISING or BOTH */
    {
        SET_BIT(EXTI_RTSR, Copy_u8Line);
    }

    if (Copy_u8Trigger != EXTI_RISING)      /* FALLING or BOTH */
    {
        SET_BIT(EXTI_FTSR, Copy_u8Line);
    }
}

/*------------------ 03. Enable Line ------------------*/
void EXTI_voidEnableLine(u8 Copy_u8Line)
{
    if (Copy_u8Line >= EXTI_LINE_COUNT)
    {
        return;
    }

    SET_BIT(EXTI_IMR, Copy_u8Line);
}

/*------------------ 04. Disable Line ------------------*/
void EXTI_voidDisableLine(u8 Copy_u8Line)
{
    if (Copy_u8Line >= EXTI_LINE_COUNT)
    {
        return;
    }

    CLR_BIT(EXTI_IMR, Copy_u8Line);
}

/*------------------ 05. Clear Pending Flag ------------------*/
void EXTI_voidClearPendingFlag(u8 Copy_u8Line)
{
    if (Copy_u8Line >= EXTI_LINE_COUNT)
    {
        return;
    }

    EXTI_PR = 1UL << Copy_u8Line;   /* write-1: zeros do nothing */
}
