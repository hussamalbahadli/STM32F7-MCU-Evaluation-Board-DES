/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 04_NVIC_Test                                      */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : LD1 (green) on PB0                                */
/****************************************************************/
/* Acceptance test for the NVIC driver: enable EXTI0 (IRQ 6),
 * trigger it in software with SetPending, and toggle LD1 from
 * EXTI0_IRQHandler - no button needed. */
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

    /* 02. PB0 as push-pull output */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);

    /* 03. SysTick for the delay */
    STK_voidInit();

    /* 04. Enable EXTI0 (IRQ 6) */
    NVIC_voidEnableInterrupt(6);

    /* 05. Trigger EXTI0 in software once a second */
    while (1)
    {
        NVIC_voidSetPendingFlag(6);
        STK_voidDelayMs(500);
    }
}

/* Runs when IRQ 6 is pending and enabled - keep it short */
void EXTI0_IRQHandler(void)
{
    GPIO_voidTogglePin(GPIO_PORTB, GPIO_PIN0);
}
