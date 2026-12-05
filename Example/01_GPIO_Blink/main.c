/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 01_GPIO_Blink                                     */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : LD1 (green) on PB0                                */
/****************************************************************/
/* Acceptance test for the RCC and GPIO drivers: if LD1 blinks,
 * both drivers work. This file stays as it is; the drivers are
 * written to make it run. */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"

void Delay(void);

int main(void)
{
    /* 01. System clock (HSI 16 MHz) and GPIOB clock */
    RCC_voidInitSysClock();
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOB);

    /* 02. PB0 as push-pull output */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);

    /* 03. Blink */
    while (1)
    {
        GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN0, GPIO_HIGH);
        Delay();
        GPIO_voidSetPinValue(GPIO_PORTB, GPIO_PIN0, GPIO_LOW);
        Delay();
    }
}

/* Busy-wait delay. Not calibrated: the time depends on the clock,
 * the compiler and its optimisation level. Replaced by the STK
 * (SysTick) driver, which measures time exactly. */
void Delay(void)
{
    u32 Local_u32Counter = 0;

    for (Local_u32Counter = 0; Local_u32Counter < 1000000UL; Local_u32Counter++)
    {
        __asm("NOP");
    }
}
