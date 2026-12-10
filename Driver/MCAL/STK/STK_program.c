/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : STK_program.c                                     */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : PM0253 - Section 4.4 (SysTick timer)              */
/****************************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "STK_interface.h"
#include "STK_config.h"
#include "STK_private.h"

/*------------------ 01. Init ------------------*/
void STK_voidInit(void)
{
    /* 01. Clock source from config */
#if STK_CLK_SOURCE == STK_CLK_AHB
    SET_BIT(STK_CTRL, STK_CTRL_CLKSOURCE);      /* 1: processor clock */
#elif STK_CLK_SOURCE == STK_CLK_AHB_DIV8
    CLR_BIT(STK_CTRL, STK_CTRL_CLKSOURCE);      /* 0: HCLK / 8 */
#else
#error "STK: wrong clock source"
#endif

    /* 02. Counter and interrupt off until a function needs them */
    CLR_BIT(STK_CTRL, STK_CTRL_ENABLE);
    CLR_BIT(STK_CTRL, STK_CTRL_TICKINT);
}

/*------------------ 02. Busy Wait ------------------*/
void STK_voidSetBusyWait(u32 Copy_u32Ticks)
{
    /* 01. Range check - the counter is 24 bits wide */
    if ((Copy_u32Ticks > 0x00FFFFFFUL) || (Copy_u32Ticks == 0))
    {
        return; /* TODO: error */
    }

    /* 02. Load N - 1: the counter counts LOAD .. 0, i.e. LOAD + 1 ticks */
    STK_LOAD = Copy_u32Ticks - 1;

    /* 03. Any write to VAL clears it and COUNTFLAG */
    STK_VAL = 0;

    /* 04. Start, wait for the counter to reach zero, stop */
    SET_BIT(STK_CTRL, STK_CTRL_ENABLE);
    while (GET_BIT(STK_CTRL, STK_CTRL_COUNTFLAG) == 0)
    {
    }
    CLR_BIT(STK_CTRL, STK_CTRL_ENABLE);
}

/*------------------ 03. Delay in Milliseconds ------------------*/
void STK_voidDelayMs(u32 Copy_u32Ms)
{
    u32 Local_u32Count;

    /* Wait 1 ms, Copy_u32Ms times - no 24-bit limit on the total */
    for (Local_u32Count = 0; Local_u32Count < Copy_u32Ms; Local_u32Count++)
    {
        STK_voidSetBusyWait(STK_TICKS_PER_MS);
    }
}

