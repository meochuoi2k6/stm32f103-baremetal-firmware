/* ============================================================================
 * File:        startup_stm32f103c8.c
 * Description: Minimal C vector table and Reset_Handler for STM32F103C8T6
 *              (ARM Cortex-M3, Medium-density line).
 * Reference:   ST RM0008 (Section 10.1.2, Table 63 - Vector table for other
 *              STM32F10xxx devices) & STM32 Cortex-M3 Programming Manual (PM0056).
 * Compliance:  MISRA C:2012 (Dir 4.6; Rules 7.2, 8.2, 11.1, 15.6).
 *              Compiler extension note: uses GCC __attribute__ and weak aliases
 *              to place the vector table in .isr_vector and allow ISR overrides.
 * ============================================================================ */

#include <stdint.h>
#include <stddef.h>

/* -------------------------------------------------------------------------- *
 * 1. Linker-provided memory section symbols (stm32f103c8t6.ld)
 *    Declared as unsized arrays to prevent -O2 array-bounds warnings.
 * -------------------------------------------------------------------------- */
extern uint32_t _estack[];
extern uint32_t _sidata[];
extern uint32_t _sdata[];
extern uint32_t _edata[];
extern uint32_t _sbss[];
extern uint32_t _ebss[];

/** @brief Main application entry point (standard C signature). */
extern int main(void);

/* -------------------------------------------------------------------------- *
 * 2. Exception and Interrupt Handler prototypes
 * -------------------------------------------------------------------------- */

/** @brief Reset entry point: initializes .data/.bss in SRAM then calls main(). */
void Reset_Handler(void);

/** @brief Default fallback trap for unhandled exceptions or interrupts. */
void Default_Handler(void);

/** @brief Helper macro declaring weak IRQ handlers aliased to Default_Handler. */
#define WEAK_DEFAULT_IRQ __attribute__((weak, alias("Default_Handler")))

/* ARM Cortex-M3 core system exceptions (Vectors 2..15) */
void NMI_Handler(void)          WEAK_DEFAULT_IRQ;
void HardFault_Handler(void)    WEAK_DEFAULT_IRQ;
void MemManage_Handler(void)    WEAK_DEFAULT_IRQ;
void BusFault_Handler(void)     WEAK_DEFAULT_IRQ;
void UsageFault_Handler(void)   WEAK_DEFAULT_IRQ;
void SVC_Handler(void)          WEAK_DEFAULT_IRQ;
void DebugMon_Handler(void)     WEAK_DEFAULT_IRQ;
void PendSV_Handler(void)       WEAK_DEFAULT_IRQ;
void SysTick_Handler(void)      WEAK_DEFAULT_IRQ;

/* STM32F103 Medium-density peripheral interrupts (IRQ 0..42, Vectors 16..58) */
void WWDG_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void PVD_IRQHandler(void)              WEAK_DEFAULT_IRQ;
void TAMPER_IRQHandler(void)           WEAK_DEFAULT_IRQ;
void RTC_IRQHandler(void)              WEAK_DEFAULT_IRQ;
void FLASH_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void RCC_IRQHandler(void)              WEAK_DEFAULT_IRQ;
void EXTI0_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void EXTI1_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void EXTI2_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void EXTI3_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void EXTI4_IRQHandler(void)            WEAK_DEFAULT_IRQ;
void DMA1_Channel1_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel2_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel3_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel4_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel5_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel6_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void DMA1_Channel7_IRQHandler(void)    WEAK_DEFAULT_IRQ;
void ADC1_2_IRQHandler(void)           WEAK_DEFAULT_IRQ;
void USB_HP_CAN1_TX_IRQHandler(void)   WEAK_DEFAULT_IRQ;
void USB_LP_CAN1_RX0_IRQHandler(void)  WEAK_DEFAULT_IRQ;
void CAN1_RX1_IRQHandler(void)         WEAK_DEFAULT_IRQ;
void CAN1_SCE_IRQHandler(void)         WEAK_DEFAULT_IRQ;
void EXTI9_5_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void TIM1_BRK_IRQHandler(void)         WEAK_DEFAULT_IRQ;
void TIM1_UP_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void TIM1_TRG_COM_IRQHandler(void)     WEAK_DEFAULT_IRQ;
void TIM1_CC_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void TIM2_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void TIM3_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void TIM4_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void I2C1_EV_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void I2C1_ER_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void I2C2_EV_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void I2C2_ER_IRQHandler(void)          WEAK_DEFAULT_IRQ;
void SPI1_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void SPI2_IRQHandler(void)             WEAK_DEFAULT_IRQ;
void USART1_IRQHandler(void)           WEAK_DEFAULT_IRQ;
void USART2_IRQHandler(void)           WEAK_DEFAULT_IRQ;
void USART3_IRQHandler(void)           WEAK_DEFAULT_IRQ;
void EXTI15_10_IRQHandler(void)        WEAK_DEFAULT_IRQ;
void RTCAlarm_IRQHandler(void)         WEAK_DEFAULT_IRQ;
void USBWakeUp_IRQHandler(void)        WEAK_DEFAULT_IRQ;

/* -------------------------------------------------------------------------- *
 * 3. Vector Table type and placement at Flash base (.isr_vector)
 * -------------------------------------------------------------------------- */

/** @brief Function pointer type for Interrupt Service Routines (ISR). */
typedef void (*ISR_Handler_t)(void);

/**
 * @brief 32-bit entry inside the Cortex-M3 Vector Table.
 * @note  Uses a union between ISR function pointer and void* (for initial MSP
 *        and reserved NULL slots) to avoid function-to-object pointer casts.
 */
typedef union
{
    ISR_Handler_t pHandler;  /**< Pointer to interrupt handler function */
    void         *pStackTop; /**< Initial Main Stack Pointer or NULL    */
} VectorEntry_t;

/**
 * @brief Complete STM32F103C8T6 Vector Table (59 entries = 16 core + 43 IRQs).
 */
const VectorEntry_t g_vectorTable[59U] __attribute__((section(".isr_vector"), used)) =
{
    { .pStackTop = _estack },                   /* 0x0000: Initial MSP value             */
    { .pHandler  = Reset_Handler },             /* 0x0004: Reset Handler                 */
    { .pHandler  = NMI_Handler },               /* 0x0008: NMI                           */
    { .pHandler  = HardFault_Handler },         /* 0x000C: HardFault                     */
    { .pHandler  = MemManage_Handler },         /* 0x0010: MemManage Fault               */
    { .pHandler  = BusFault_Handler },          /* 0x0014: BusFault                      */
    { .pHandler  = UsageFault_Handler },        /* 0x0018: UsageFault                    */
    { .pStackTop = NULL },                      /* 0x001C: Reserved                      */
    { .pStackTop = NULL },                      /* 0x0020: Reserved                      */
    { .pStackTop = NULL },                      /* 0x0024: Reserved                      */
    { .pStackTop = NULL },                      /* 0x0028: Reserved                      */
    { .pHandler  = SVC_Handler },               /* 0x002C: SVCall                        */
    { .pHandler  = DebugMon_Handler },          /* 0x0030: Debug Monitor                 */
    { .pStackTop = NULL },                      /* 0x0034: Reserved                      */
    { .pHandler  = PendSV_Handler },            /* 0x0038: PendSV                        */
    { .pHandler  = SysTick_Handler },           /* 0x003C: SysTick                       */

    /* --- External peripheral interrupts (IRQ 0 .. 42) --- */
    { .pHandler  = WWDG_IRQHandler },           /* 0x0040 (IRQ  0): Window Watchdog      */
    { .pHandler  = PVD_IRQHandler },            /* 0x0044 (IRQ  1): PVD via EXTI         */
    { .pHandler  = TAMPER_IRQHandler },         /* 0x0048 (IRQ  2): Tamper               */
    { .pHandler  = RTC_IRQHandler },            /* 0x004C (IRQ  3): RTC Global           */
    { .pHandler  = FLASH_IRQHandler },          /* 0x0050 (IRQ  4): Flash Global         */
    { .pHandler  = RCC_IRQHandler },            /* 0x0054 (IRQ  5): RCC Global           */
    { .pHandler  = EXTI0_IRQHandler },          /* 0x0058 (IRQ  6): EXTI Line 0          */
    { .pHandler  = EXTI1_IRQHandler },          /* 0x005C (IRQ  7): EXTI Line 1          */
    { .pHandler  = EXTI2_IRQHandler },          /* 0x0060 (IRQ  8): EXTI Line 2          */
    { .pHandler  = EXTI3_IRQHandler },          /* 0x0064 (IRQ  9): EXTI Line 3          */
    { .pHandler  = EXTI4_IRQHandler },          /* 0x0068 (IRQ 10): EXTI Line 4          */
    { .pHandler  = DMA1_Channel1_IRQHandler },  /* 0x006C (IRQ 11): DMA1 Channel 1       */
    { .pHandler  = DMA1_Channel2_IRQHandler },  /* 0x0070 (IRQ 12): DMA1 Channel 2       */
    { .pHandler  = DMA1_Channel3_IRQHandler },  /* 0x0074 (IRQ 13): DMA1 Channel 3       */
    { .pHandler  = DMA1_Channel4_IRQHandler },  /* 0x0078 (IRQ 14): DMA1 Channel 4       */
    { .pHandler  = DMA1_Channel5_IRQHandler },  /* 0x007C (IRQ 15): DMA1 Channel 5       */
    { .pHandler  = DMA1_Channel6_IRQHandler },  /* 0x0080 (IRQ 16): DMA1 Channel 6       */
    { .pHandler  = DMA1_Channel7_IRQHandler },  /* 0x0084 (IRQ 17): DMA1 Channel 7       */
    { .pHandler  = ADC1_2_IRQHandler },         /* 0x0088 (IRQ 18): ADC1 & ADC2          */
    { .pHandler  = USB_HP_CAN1_TX_IRQHandler }, /* 0x008C (IRQ 19): USB HP / CAN1 TX     */
    { .pHandler  = USB_LP_CAN1_RX0_IRQHandler },/* 0x0090 (IRQ 20): USB LP / CAN1 RX0    */
    { .pHandler  = CAN1_RX1_IRQHandler },       /* 0x0094 (IRQ 21): CAN1 RX1             */
    { .pHandler  = CAN1_SCE_IRQHandler },       /* 0x0098 (IRQ 22): CAN1 SCE             */
    { .pHandler  = EXTI9_5_IRQHandler },        /* 0x009C (IRQ 23): EXTI Line 9..5       */
    { .pHandler  = TIM1_BRK_IRQHandler },       /* 0x00A0 (IRQ 24): TIM1 Break           */
    { .pHandler  = TIM1_UP_IRQHandler },        /* 0x00A4 (IRQ 25): TIM1 Update          */
    { .pHandler  = TIM1_TRG_COM_IRQHandler },   /* 0x00A8 (IRQ 26): TIM1 Trigger/Com     */
    { .pHandler  = TIM1_CC_IRQHandler },        /* 0x00AC (IRQ 27): TIM1 Capture Compare */
    { .pHandler  = TIM2_IRQHandler },           /* 0x00B0 (IRQ 28): TIM2 Global          */
    { .pHandler  = TIM3_IRQHandler },           /* 0x00B4 (IRQ 29): TIM3 Global          */
    { .pHandler  = TIM4_IRQHandler },           /* 0x00B8 (IRQ 30): TIM4 Global          */
    { .pHandler  = I2C1_EV_IRQHandler },        /* 0x00BC (IRQ 31): I2C1 Event           */
    { .pHandler  = I2C1_ER_IRQHandler },        /* 0x00C0 (IRQ 32): I2C1 Error           */
    { .pHandler  = I2C2_EV_IRQHandler },        /* 0x00C4 (IRQ 33): I2C2 Event           */
    { .pHandler  = I2C2_ER_IRQHandler },        /* 0x00C8 (IRQ 34): I2C2 Error           */
    { .pHandler  = SPI1_IRQHandler },           /* 0x00CC (IRQ 35): SPI1 Global (Stage 4)*/
    { .pHandler  = SPI2_IRQHandler },           /* 0x00D0 (IRQ 36): SPI2 Global (Stage 4)*/
    { .pHandler  = USART1_IRQHandler },         /* 0x00D4 (IRQ 37): USART1 Global        */
    { .pHandler  = USART2_IRQHandler },         /* 0x00D8 (IRQ 38): USART2 Global        */
    { .pHandler  = USART3_IRQHandler },         /* 0x00DC (IRQ 39): USART3 Global        */
    { .pHandler  = EXTI15_10_IRQHandler },      /* 0x00E0 (IRQ 40): EXTI Line 15..10     */
    { .pHandler  = RTCAlarm_IRQHandler },       /* 0x00E4 (IRQ 41): RTC Alarm            */
    { .pHandler  = USBWakeUp_IRQHandler }       /* 0x00E8 (IRQ 42): USB WakeUp           */
};

/* Compile-time verification: 4 bytes per vector, 59 entries total (236 bytes) */
_Static_assert(sizeof(VectorEntry_t) == 4U, "Vector entry must be 4 bytes on Cortex-M3");
_Static_assert(sizeof(g_vectorTable) == (59U * 4U), "Vector table size mismatch");

/* -------------------------------------------------------------------------- *
 * 4. Reset_Handler & Default_Handler implementation
 * -------------------------------------------------------------------------- */

/**
 * @brief  Initializes SRAM (.data copy and .bss zero) after reset, then jumps to main().
 * @note   Uses volatile pointers so GCC -O2 does not synthesize libc memcpy()/memset()
 *         calls when linking with -nostdlib. Address bounds are compared via uintptr_t
 *         to avoid undefined pointer comparisons across independent linker symbols.
 */
void Reset_Handler(void)
{
    const volatile uint32_t *pSrc = _sidata;
    volatile uint32_t       *pDst = _sdata;
    volatile uint32_t       *pBss = _sbss;

    /* Copy initialized .data values from Flash (LMA) to SRAM (VMA) */
    while ((uintptr_t)pDst < (uintptr_t)_edata)
    {
        *pDst = *pSrc;
        pSrc++;
        pDst++;
    }

    /* Zero-initialize the .bss section in SRAM */
    while ((uintptr_t)pBss < (uintptr_t)_ebss)
    {
        *pBss = 0UL;
        pBss++;
    }

    /* Jump to application main() (system runs on internal 8 MHz HSI after Reset) */
    (void)main();

    /* Safety trap if main() ever returns */
    for (;;)
    {
        /* Keep CPU halted in place */
    }
}

/**
 * @brief  Default trap handler for unimplemented interrupts and core faults.
 */
void Default_Handler(void)
{
    for (;;)
    {
        /* Halt CPU so a connected debugger can inspect the active fault/IRQ */
    }
}
