/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 05_EXTI_Button                                    */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : B1 (blue button) on PC13, LD1 (green) on PB0      */
/****************************************************************/
/* Acceptance test for the EXTI driver: each press of B1 raises
 * EXTI13 (IRQ 40) and its handler toggles LD1. */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "NVIC_interface.h"
#include "EXTI_interface.h"

int main(void)
{
    /* 01. Clocks: GPIOB, GPIOC, SYSCFG */
    RCC_voidInitSysClock();
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOB);
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOC);
    RCC_voidEnableClock(RCC_APB2, RCC_APB2_SYSCFG);

    /* 02. PB0 output, PC13 input */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);
    GPIO_voidSetPinDirection(GPIO_PORTC, GPIO_PIN13, GPIO_INPUT_FLOATING);

    /* 03. EXTI line 13: port, trigger, enable */
    EXTI_voidSetPort(GPIO_PIN13, GPIO_PORTC);
    EXTI_voidSetTrigger(GPIO_PIN13, EXTI_RISING);
    EXTI_voidEnableLine(GPIO_PIN13);

    /* 04. NVIC: enable IRQ 40 */
    NVIC_voidEnableInterrupt(40);

    while (1)
    {
    }
}

/* Shared by EXTI lines 10..15 */
void EXTI15_10_IRQHandler(void)
{
    EXTI_voidClearPendingFlag(13);
    GPIO_voidTogglePin(GPIO_PORTB, GPIO_PIN0);
}
