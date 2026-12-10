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

/*------------------ 00. Callback ------------------*/
static void (*STK_pvCallback)(void) = NULL;   /* function the handler calls */
static volatile u32 STK_u32MsCount  = 0;      /* ms counted so far          */
static u32          STK_u32MsTarget = 0;      /* 0 = tick mode              */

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

/*------------------ 04. Periodic Interval ------------------*/
void STK_voidSetIntervalPeriodic(u32 Copy_u32Ticks, void (*Copy_pvFunc)(void))
{
    /* 01. Range check */
    if ((Copy_u32Ticks > 0x00FFFFFFUL) || (Copy_u32Ticks == 0) || (Copy_pvFunc == NULL))
    {
        return; /* TODO: error */
    }

    /* 02. Callback, tick mode (no software counting) */
    STK_pvCallback  = Copy_pvFunc;
    STK_u32MsTarget = 0;

    /* 03. Period */
    STK_LOAD = Copy_u32Ticks - 1;
    STK_VAL  = 0;

    /* 04. Interrupt on every reload, then start */
    SET_BIT(STK_CTRL, STK_CTRL_TICKINT);
    SET_BIT(STK_CTRL, STK_CTRL_ENABLE);
}

/*------------------ 05. Periodic Interval in Milliseconds ------------------*/
void STK_voidSetIntervalPeriodicMs(u32 Copy_u32Ms, void (*Copy_pvFunc)(void))
{
    /* 01. Range check - any u32 is fine, the count is in software */
    if ((Copy_u32Ms == 0) || (Copy_pvFunc == NULL))
    {
        return; /* TODO: error */
    }

    /* 02. Callback and software counter */
    STK_pvCallback  = Copy_pvFunc;
    STK_u32MsTarget = Copy_u32Ms;
    STK_u32MsCount  = 0;

    /* 03. Hardware period: 1 ms */
    STK_LOAD = STK_TICKS_PER_MS - 1;
    STK_VAL  = 0;

    /* 04. Interrupt on every reload, then start */
    SET_BIT(STK_CTRL, STK_CTRL_TICKINT);
    SET_BIT(STK_CTRL, STK_CTRL_ENABLE);
}

/*------------------ 06. SysTick Handler ------------------*/
/* Replaces the weak SysTick_Handler in the startup file (vector 15). */
void SysTick_Handler(void)
{
    if (STK_u32MsTarget != 0)              /* ms mode: count first */
    {
        STK_u32MsCount++;
        if (STK_u32MsCount < STK_u32MsTarget)
        {
            return;                        /* not yet */
        }
        STK_u32MsCount = 0;
    }

    if (STK_pvCallback != NULL)
    {
        STK_pvCallback();
    }
}
