/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 04_NVIC_Test                                      */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : LD1 (green) on PB0, LD2 (blue) on PB7             */
/****************************************************************/
/* Acceptance test for the NVIC driver, no button needed:
 * EXTI0 (IRQ 6) is triggered in software and blinks LD1, then it
 * triggers EXTI1 (IRQ 7), which turns LD2 on.
 * EXTI1 more urgent -> LD1 and LD2 alternate (preemption)
 * EXTI0 more urgent -> LD2 looks off: EXTI1 waits for EXTI0 to end,
 *                      then the next EXTI0 turns LD2 off at once */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "STK_interface.h"
#include "NVIC_interface.h"

int main(void)
{
    /* 01. Clocks */
    RCC_voidInitSysClock();
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOB);

    /* 02. PB0 and PB7 as push-pull outputs */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN7, GPIO_OUTPUT_PUSHPULL);

    /* 03. SysTick for the delay */
    STK_voidInit();

    /* 04. Priorities first, then enable (0 = highest) */
    NVIC_voidSetPriority(6, 5);
    NVIC_voidSetPriority(7, 2);
    NVIC_voidEnableInterrupt(6);
    NVIC_voidEnableInterrupt(7);

    /* 05. Trigger EXTI0 in software, the delays are in its handler */
    while (1)
    {
        NVIC_voidSetPendingFlag(6);
    }
}

/* Long on purpose, to make the preemption visible */
void EXTI0_IRQHandler(void)
{
    GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN7, GPIO_LOW);
    GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN0, GPIO_HIGH);
    STK_voidDelayMs(1000);
    GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN0, GPIO_LOW);
    NVIC_voidSetPendingFlag(7);
    STK_voidDelayMs(1000);
}

void EXTI1_IRQHandler(void)
{
    GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN7, GPIO_HIGH);
}
