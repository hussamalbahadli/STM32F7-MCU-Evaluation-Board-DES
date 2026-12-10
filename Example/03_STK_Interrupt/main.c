/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Example  : 03_STK_Interrupt                                  */
/* Target   : STM32F746ZG  (NUCLEO-F746ZG)                      */
/* Board    : LD1 (green) on PB0                                */
/****************************************************************/
/* Acceptance test for the SysTick interrupt: LD1 toggles every 10 s,
 * longer than the 24-bit counter allows (~8.4 s), so the time is
 * counted in software by STK_voidSetIntervalPeriodicMs.
 * The main loop is empty - the CPU is free, the timing comes from
 * the interrupt alone. */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "STK_interface.h"

#define BLINK_PERIOD_MS     1000UL     /* 10 s */

void Blink(void);

int main(void)
{
    /* 01. Clocks */
    RCC_voidInitSysClock();
    RCC_voidEnableClock(RCC_AHB1, RCC_AHB1_GPIOB);

    /* 02. PB0 as push-pull output */
    GPIO_voidSetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_OUTPUT_PUSHPULL);

    /* 03. SysTick: call Blink every 10 seconds */
    STK_voidInit();
    STK_voidSetIntervalPeriodicMs(BLINK_PERIOD_MS, Blink);

    /* 04. Nothing to do here - Blink runs from the interrupt */
    while (1)
    {
    }
}

/* Called from SysTick_Handler - keep it short */
void Blink(void)
{
    GPIO_voidTogglePin(GPIO_PORTB, GPIO_PIN0);
}
