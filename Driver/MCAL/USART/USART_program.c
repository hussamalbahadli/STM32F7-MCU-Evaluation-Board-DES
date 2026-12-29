/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : USART_program.c                                   */
/* Target   : STM32F746ZG (Cortex-M7)                           */
/* Ref      : RM0385 - Section 31 (USART)                       */
/****************************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "USART_interface.h"
#include "USART_config.h"
#include "USART_private.h"

/*------------------ 01. Init ------------------*/
void USART3_voidInit(void)
{
    /* 01. Disable first - BRR is only writable while UE = 0 */
    CLR_BIT(USART3_CR1, USART_CR1_UE);

    /* 02. Baud rate = clock / baud, rounded to nearest */
    USART3_BRR = (USART_CLK_HZ + (USART_BAUD_RATE / 2)) / USART_BAUD_RATE;

    /* 03. Transmitter and receiver */
    SET_BIT(USART3_CR1, USART_CR1_TE);
    SET_BIT(USART3_CR1, USART_CR1_RE);

    /* 04. Enable last */
    SET_BIT(USART3_CR1, USART_CR1_UE);
}
