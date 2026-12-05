/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : Startup                                           */
/* File     : startup_stm32f746zg.c                             */
/* Target   : STM32F746ZG                                       */
/* Ref      : RM0385 - Section 10 (Interrupts and events)       */
/*            PM0253 - Section 2.4 (Exception model)            */
/****************************************************************/
/* What happens at power-up:
 *   01. The core reads word 0 of the vector table -> initial SP.
 *   02. The core reads word 1 -> address of Reset_Handler, jumps there.
 *   03. Reset_Handler enables the FPU, then calls __main (Arm C library),
 *       which copies .data to RAM, zeroes .bss, and finally calls main().
 */
#include "STD_TYPES.h"

/*------------------ 01. Stack ------------------*/
/* The stack lives in DTCM (0x2000_0000 .. 0x2000_FFFF, 64 KB).
 * The linker places our variables in the main SRAM (from 0x2001_0000),
 * so DTCM is free and the stack never overlaps them.
 * The stack grows downwards, so SP starts at the top of DTCM. */
#define STACK_TOP           0x20010000UL

/* MicroLIB looks for this symbol to know where the stack starts. */
__asm(".global __initial_sp\n"
      ".equ    __initial_sp, 0x20010000\n");

/*------------------ 02. FPU Access (SCB_CPACR) ------------------*/
#define SCB_CPACR           (*(volatile u32 *)0xE000ED88UL)
#define SCB_CPACR_CP10_CP11 20          /* bit position of CP10/CP11 fields */
#define SCB_CPACR_FULL      0xF         /* 1111: full access for CP10 and CP11 */

/*------------------ 03. Handler Prototypes ------------------*/
extern void __main(void) __attribute__((noreturn));  /* Arm C library entry */

void Reset_Handler(void);
void Default_Handler(void);

/* Core exceptions. "weak" = a driver can define its own handler with the
 * same name later (e.g. SysTick_Handler in the STK driver) and it replaces
 * this one. Until then, every handler falls into Default_Handler. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)   __attribute__((weak, alias("Default_Handler")));

/* Peripheral interrupts (IRQ0 .. IRQ97) */
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_BRK_TIM12_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_UP_TIM13_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_TRG_COM_TIM14_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FMC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SDMMC1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM6_DAC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ETH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ETH_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_OUT_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_IN_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DCMI_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RNG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART8_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SAI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void LTDC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void LTDC_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2D_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SAI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void QUADSPI_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void LPTIM1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CEC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C4_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C4_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPDIF_RX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

/*------------------ 04. Vector Table ------------------*/
/* Must sit at address 0x0800_0000. The section name "RESET" is what the
 * Keil-generated scatter file puts first in flash. */
typedef void (*Handler_t)(void);

__attribute__((used, section("RESET")))
const Handler_t VectorTable[16 + 98] =
{
    (Handler_t)STACK_TOP,             /*  0  Initial SP */
    Reset_Handler,                    /*  1  Reset */
    NMI_Handler,                      /*  2  NMI */
    HardFault_Handler,                /*  3  HardFault */
    MemManage_Handler,                /*  4  MemManage */
    BusFault_Handler,                 /*  5  BusFault */
    UsageFault_Handler,               /*  6  UsageFault */
    0,                                /*  7  Reserved */
    0,                                /*  8  Reserved */
    0,                                /*  9  Reserved */
    0,                                /* 10  Reserved */
    SVC_Handler,                      /* 11  SVCall */
    DebugMon_Handler,                 /* 12  Debug Monitor */
    0,                                /* 13  Reserved */
    PendSV_Handler,                   /* 14  PendSV */
    SysTick_Handler,                  /* 15  SysTick */

    /* IRQ number */
    WWDG_IRQHandler,                  /*  0 */
    PVD_IRQHandler,                   /*  1 */
    TAMP_STAMP_IRQHandler,            /*  2 */
    RTC_WKUP_IRQHandler,              /*  3 */
    FLASH_IRQHandler,                 /*  4 */
    RCC_IRQHandler,                   /*  5 */
    EXTI0_IRQHandler,                 /*  6 */
    EXTI1_IRQHandler,                 /*  7 */
    EXTI2_IRQHandler,                 /*  8 */
    EXTI3_IRQHandler,                 /*  9 */
    EXTI4_IRQHandler,                 /* 10 */
    DMA1_Stream0_IRQHandler,          /* 11 */
    DMA1_Stream1_IRQHandler,          /* 12 */
    DMA1_Stream2_IRQHandler,          /* 13 */
    DMA1_Stream3_IRQHandler,          /* 14 */
    DMA1_Stream4_IRQHandler,          /* 15 */
    DMA1_Stream5_IRQHandler,          /* 16 */
    DMA1_Stream6_IRQHandler,          /* 17 */
    ADC_IRQHandler,                   /* 18 */
    CAN1_TX_IRQHandler,               /* 19 */
    CAN1_RX0_IRQHandler,              /* 20 */
    CAN1_RX1_IRQHandler,              /* 21 */
    CAN1_SCE_IRQHandler,              /* 22 */
    EXTI9_5_IRQHandler,               /* 23 */
    TIM1_BRK_TIM9_IRQHandler,         /* 24 */
    TIM1_UP_TIM10_IRQHandler,         /* 25 */
    TIM1_TRG_COM_TIM11_IRQHandler,    /* 26 */
    TIM1_CC_IRQHandler,               /* 27 */
    TIM2_IRQHandler,                  /* 28 */
    TIM3_IRQHandler,                  /* 29 */
    TIM4_IRQHandler,                  /* 30 */
    I2C1_EV_IRQHandler,               /* 31 */
    I2C1_ER_IRQHandler,               /* 32 */
    I2C2_EV_IRQHandler,               /* 33 */
    I2C2_ER_IRQHandler,               /* 34 */
    SPI1_IRQHandler,                  /* 35 */
    SPI2_IRQHandler,                  /* 36 */
    USART1_IRQHandler,                /* 37 */
    USART2_IRQHandler,                /* 38 */
    USART3_IRQHandler,                /* 39 */
    EXTI15_10_IRQHandler,             /* 40 */
    RTC_Alarm_IRQHandler,             /* 41 */
    OTG_FS_WKUP_IRQHandler,           /* 42 */
    TIM8_BRK_TIM12_IRQHandler,        /* 43 */
    TIM8_UP_TIM13_IRQHandler,         /* 44 */
    TIM8_TRG_COM_TIM14_IRQHandler,    /* 45 */
    TIM8_CC_IRQHandler,               /* 46 */
    DMA1_Stream7_IRQHandler,          /* 47 */
    FMC_IRQHandler,                   /* 48 */
    SDMMC1_IRQHandler,                /* 49 */
    TIM5_IRQHandler,                  /* 50 */
    SPI3_IRQHandler,                  /* 51 */
    UART4_IRQHandler,                 /* 52 */
    UART5_IRQHandler,                 /* 53 */
    TIM6_DAC_IRQHandler,              /* 54 */
    TIM7_IRQHandler,                  /* 55 */
    DMA2_Stream0_IRQHandler,          /* 56 */
    DMA2_Stream1_IRQHandler,          /* 57 */
    DMA2_Stream2_IRQHandler,          /* 58 */
    DMA2_Stream3_IRQHandler,          /* 59 */
    DMA2_Stream4_IRQHandler,          /* 60 */
    ETH_IRQHandler,                   /* 61 */
    ETH_WKUP_IRQHandler,              /* 62 */
    CAN2_TX_IRQHandler,               /* 63 */
    CAN2_RX0_IRQHandler,              /* 64 */
    CAN2_RX1_IRQHandler,              /* 65 */
    CAN2_SCE_IRQHandler,              /* 66 */
    OTG_FS_IRQHandler,                /* 67 */
    DMA2_Stream5_IRQHandler,          /* 68 */
    DMA2_Stream6_IRQHandler,          /* 69 */
    DMA2_Stream7_IRQHandler,          /* 70 */
    USART6_IRQHandler,                /* 71 */
    I2C3_EV_IRQHandler,               /* 72 */
    I2C3_ER_IRQHandler,               /* 73 */
    OTG_HS_EP1_OUT_IRQHandler,        /* 74 */
    OTG_HS_EP1_IN_IRQHandler,         /* 75 */
    OTG_HS_WKUP_IRQHandler,           /* 76 */
    OTG_HS_IRQHandler,                /* 77 */
    DCMI_IRQHandler,                  /* 78 */
    0,                                /* 79  Reserved */
    RNG_IRQHandler,                   /* 80 */
    FPU_IRQHandler,                   /* 81 */
    UART7_IRQHandler,                 /* 82 */
    UART8_IRQHandler,                 /* 83 */
    SPI4_IRQHandler,                  /* 84 */
    SPI5_IRQHandler,                  /* 85 */
    SPI6_IRQHandler,                  /* 86 */
    SAI1_IRQHandler,                  /* 87 */
    LTDC_IRQHandler,                  /* 88 */
    LTDC_ER_IRQHandler,               /* 89 */
    DMA2D_IRQHandler,                 /* 90 */
    SAI2_IRQHandler,                  /* 91 */
    QUADSPI_IRQHandler,               /* 92 */
    LPTIM1_IRQHandler,                /* 93 */
    CEC_IRQHandler,                   /* 94 */
    I2C4_EV_IRQHandler,               /* 95 */
    I2C4_ER_IRQHandler,               /* 96 */
    SPDIF_RX_IRQHandler,              /* 97 */
};

/*------------------ 05. Reset Handler ------------------*/
void Reset_Handler(void)
{
    /* 01. Enable the FPU before any floating-point instruction runs */
    SCB_CPACR |= ((u32)SCB_CPACR_FULL << SCB_CPACR_CP10_CP11);
    __asm volatile ("dsb\n isb");

    /* 02. Hand over to the C library: init .data/.bss, then main() */
    __main();
}

/*------------------ 06. Default Handler ------------------*/
/* Any interrupt without its own handler ends here.
 * In the debugger, if the program stops in this loop, check which
 * exception fired (SCB_ICSR, VECTACTIVE field). */
void Default_Handler(void)
{
    while (1)
    {
    }
}
