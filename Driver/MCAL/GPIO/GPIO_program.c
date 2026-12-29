/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : GPIO_program.c                                    */
/* Target   : STM32F746ZG                                       */
/* Ref      : RM0385 - Section 6.4                              */
/****************************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "GPIO_private.h"
#include "GPIO_interface.h"
#include "GPIO_config.h"

/*------------------ 01. Set Pin Direction ------------------*/
void GPIO_voidSetPinDirection(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8Mode)
{
    u8 Local_u8Mode;
    u8 Local_u8Type;
    u8 Local_u8Pull;

    /* 01. Range check */
    if ((Copy_u8PortId > GPIO_PORTK) || (Copy_u8PinId > GPIO_PIN15))
    {
        return; /* TODO: error */
    }

    /* 02. Unpack the mode byte */
    Local_u8Mode = (Copy_u8Mode >> 3) & 0x03;
    Local_u8Type = (Copy_u8Mode >> 2) & 0x01;
    Local_u8Pull =  Copy_u8Mode       & 0x03;

    /* 03. MODER - 2 bits per pin */
    GPIO_MODER(Copy_u8PortId) &= ~(0x00000003UL << (2 * Copy_u8PinId));
    GPIO_MODER(Copy_u8PortId) |=  ((u32)Local_u8Mode << (2 * Copy_u8PinId));

    /* 04. OTYPER - 1 bit per pin */
    GPIO_OTYPER(Copy_u8PortId) &= ~(0x00000001UL << Copy_u8PinId);
    GPIO_OTYPER(Copy_u8PortId) |=  ((u32)Local_u8Type << Copy_u8PinId);

    /* 05. OSPEEDR - 2 bits per pin, value from config */
    GPIO_OSPEEDR(Copy_u8PortId) &= ~(0x00000003UL << (2 * Copy_u8PinId));
    GPIO_OSPEEDR(Copy_u8PortId) |=  ((u32)GPIO_DEFAULT_SPEED << (2 * Copy_u8PinId));

    /* 06. PUPDR - 2 bits per pin */
    GPIO_PUPDR(Copy_u8PortId) &= ~(0x00000003UL << (2 * Copy_u8PinId));
    GPIO_PUPDR(Copy_u8PortId) |=  ((u32)Local_u8Pull << (2 * Copy_u8PinId));
}

/*------------------ 02. Set Pin Value ------------------*/
void GPIO_voidSetPinValue(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8Value)
{
    /* 01. Range check */
    if ((Copy_u8PortId > GPIO_PORTK) || (Copy_u8PinId > GPIO_PIN15))
    {
        return; /* TODO: error */
    }

    /* 02. Write through BSRR - bit n sets, bit n+16 resets */
    if (Copy_u8Value == GPIO_HIGH)
    {
        GPIO_BSRR(Copy_u8PortId) = (0x00000001UL << Copy_u8PinId);
    }
    else
    {
        GPIO_BSRR(Copy_u8PortId) = (0x00000001UL << (Copy_u8PinId + 16));
    }
}

/*------------------ 03. Get Pin Value ------------------*/
u8 GPIO_u8GetPinValue(u8 Copy_u8PortId, u8 Copy_u8PinId)
{
    u8 Local_u8Value = GPIO_LOW;

    /* 01. Range check */
    if ((Copy_u8PortId > GPIO_PORTK) || (Copy_u8PinId > GPIO_PIN15))
    {
        return Local_u8Value; /* TODO: error */
    }

    /* 02. Read the pin level from IDR */
    Local_u8Value = GET_BIT(GPIO_IDR(Copy_u8PortId), Copy_u8PinId);

    return Local_u8Value;
}

/*------------------ 04. Toggle Pin ------------------*/
void GPIO_voidTogglePin(u8 Copy_u8PortId, u8 Copy_u8PinId)
{
    /* 01. Range check */
    if ((Copy_u8PortId > GPIO_PORTK) || (Copy_u8PinId > GPIO_PIN15))
    {
        return; /* TODO: error */
    }

    /* 02. Read the output latch, write the opposite through BSRR */
    if (GET_BIT(GPIO_ODR(Copy_u8PortId), Copy_u8PinId) == GPIO_HIGH)
    {
        GPIO_BSRR(Copy_u8PortId) = (0x00000001UL << (Copy_u8PinId + 16));
    }
    else
    {
        GPIO_BSRR(Copy_u8PortId) = (0x00000001UL << Copy_u8PinId);
    }
}

/*------------------ 05. Set Alternate Function ------------------*/
void GPIO_voidSetAlternateFunction(u8 Copy_u8PortId, u8 Copy_u8PinId, u8 Copy_u8AfId)
{
    u8 Local_u8Shift;

    /* 01. Range check */
    if ((Copy_u8PortId > GPIO_PORTK) || (Copy_u8PinId > GPIO_PIN15) || (Copy_u8AfId > 15))
    {
        return; /* TODO: error */
    }

    /* 02. AFR - 4 bits per pin, 8 pins per register */
    Local_u8Shift = (Copy_u8PinId % 8) * 4;
    GPIO_AFR(Copy_u8PortId, Copy_u8PinId / 8) &= ~(0x0000000FUL << Local_u8Shift);
    GPIO_AFR(Copy_u8PortId, Copy_u8PinId / 8) |=  ((u32)Copy_u8AfId << Local_u8Shift);
}
