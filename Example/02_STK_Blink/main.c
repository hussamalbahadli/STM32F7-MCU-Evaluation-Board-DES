/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 02_STK_Blink                                      */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : LD1 (green) on PB0                                */
/****************************************************************/
/* Acceptance test for the STK driver: LD1 toggles every second,
 * timed by SysTick instead of a busy loop.
 * Clock: HSI 16 MHz, SysTick from HCLK / 8 = 2 MHz -> 2,000,000 ticks = 1 s.
 * Check with a stopwatch: 10 toggles should take 10 seconds. */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "STK_interface.h"

// #define ONE_SECOND_TICKS    2000000UL   /* 2 MHz x 1 s */

int main(void)
{
    /* 01. Clocks */
    RCC_voidInitSysClock();
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOB);

    /* 02. PB0 as push-pull output */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);

    /* 03. SysTick */
    STK_voidInit();

    /* 04. Toggle once per second */
    while (1)
    {
        GPIO_voidTogglePin(GPIO_PORTB, GPIO_PIN0);
        // STK_voidSetBusyWait(ONE_SECOND_TICKS);
		 	STK_voidDelayMs(10000);
    }
}
