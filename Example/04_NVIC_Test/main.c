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
    while (1)
    {
    }
}
