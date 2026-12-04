/* ============================================================================
 * File:        stm32f103_regs.h
 * Description: Custom bare-metal register definitions (Memory Map, Register Map,
 *              and Bit Masks) for STM32F103C8T6 derived directly from ST RM0008
 *              (no HAL / no stm32f10x.h).
 *              Stage 2 scope: RCC, GPIO (Port A/B/C), and SPI (SPI1/SPI2).
 * Reference:   ST RM0008:
 *              - Section 3.3    (Memory map)
 *              - Section 7.3    (RCC registers)
 *              - Section 9.1.11, 9.2 & 9.5 (GPIO configuration & registers)
 *              - Section 25.5   (SPI registers)
 * Compliance:  MISRA C:2012 (Dir 4.6, 4.9; Rules 7.2, 10.1, 11.4 Deviation,
 *              12.1, 12.2).
 * ============================================================================ */

#ifndef STM32F103_REGS_H
#define STM32F103_REGS_H

#include <stdint.h>
#include <stddef.h>

/* ============================================================================
 * 1. BUS / PERIPHERAL BASE ADDRESSES & RCC (Stage 2B-1)
 * ============================================================================ */

/* TODO (Step 2B-1):
 * 1. Check RM0008 Section 3.3 (Memory map): define required base addresses
 *    (e.g., RCC_BASE_ADDR; optionally split PERIPH/APB1/APB2/AHB base macros).
 *    MISRA C: use 'UL' suffix and wrap all constant expressions in parentheses.
 * 2. Check RM0008 Section 7.3.11 (RCC register map): write
 *    typedef struct { ... } RCC_RegDef_t;
 *    using volatile uint32_t fields with offset comments on each line.
 * 3. Define RCC pointer macro:
 *    #define RCC ((RCC_RegDef_t *)RCC_BASE_ADDR)
 *    with a Doxygen block noting [MISRA C:2012 Rule 11.4 - Advisory Deviation].
 * 4. Check RM0008 Section 7.3.7 (RCC_APB2ENR) & Section 7.3.8 (RCC_APB1ENR):
 *    define _POS ('U' suffix) and _MASK ('UL' suffix) macros for:
 *    IOPAEN, IOPBEN, IOPCEN, SPI1EN (APB2ENR) and SPI2EN (APB1ENR).
 * 5. Add _Static_assert(offsetof(RCC_RegDef_t, ...), ...) checks to verify
 *    APB2ENR and APB1ENR byte offsets at compile time.
 */

/**
 * @brief   RCC (Reset and Clock Control) register map (RM0008, Sec 7.3.11).
 * @note    Each register is 32-bit wide at 4-byte offsets from RCC_BASE_ADDR.
 */
typedef struct
{
    volatile uint32_t CR;       /**< Offset 0x00: Clock control (enable/ready flags for HSI, HSE, PLL) */
    volatile uint32_t CFGR;     /**< Offset 0x04: Clock config (SYSCLK source, PLL mul, AHB/APB prescalers) */
    volatile uint32_t CIR;      /**< Offset 0x08: Clock interrupt (clock ready / CSS interrupt flags) */
    volatile uint32_t APB2RSTR; /**< Offset 0x0C: APB2 peripheral hardware reset (GPIOA..E, SPI1, ...) */
    volatile uint32_t APB1RSTR; /**< Offset 0x10: APB1 peripheral hardware reset (SPI2, TIM2..4, ...) */
    volatile uint32_t AHBENR;   /**< Offset 0x14: AHB peripheral clock enable (DMA1, SRAM, FLITF, CRC) */
    volatile uint32_t APB2ENR;  /**< Offset 0x18: APB2 peripheral clock enable (AFIO, GPIOA..E, SPI1) */
    volatile uint32_t APB1ENR;  /**< Offset 0x1C: APB1 peripheral clock enable (SPI2, TIM2..4, I2C, ...) */
} RCC_RegDef_t;

/** @brief Peripheral bus base addresses (RM0008 Rev 9, Table 1, p.41-42). */
#define PERIPH_BASE_ADDR            (0x40000000UL)
#define APB1PERIPH_BASE_ADDR        (PERIPH_BASE_ADDR)                   /* 0x40000000 */
#define APB2PERIPH_BASE_ADDR        (PERIPH_BASE_ADDR + 0x00010000UL)    /* 0x40010000 */
#define AHBPERIPH_BASE_ADDR         (PERIPH_BASE_ADDR + 0x00020000UL)    /* 0x40020000 */

/** @brief Base address of Reset and Clock Control (RCC) on AHB bus. */
#define RCC_BASE_ADDR               (AHBPERIPH_BASE_ADDR + 0x00001000UL) /* = 0x40021000 */

/**
 * @brief   Pointer to RCC peripheral registers.
 * @note    [MISRA C:2012 Rule 11.4 - Advisory Deviation]: Fixed hardware MMIO
 *          address cast to volatile register structure pointer.
 */
#define RCC                         ((RCC_RegDef_t *)RCC_BASE_ADDR)

/** @brief Bit 0 of RCC_APB2ENR: Enable AFIO peripheral clock. */
#define RCC_APB2ENR_AFIOEN_POS      (0U)
#define RCC_APB2ENR_AFIOEN_MASK     (1UL << RCC_APB2ENR_AFIOEN_POS)

/** @brief Bit 2 of RCC_APB2ENR: I/O port A clock enable. */
#define RCC_APB2ENR_IOPAEN_POS      (2U)
#define RCC_APB2ENR_IOPAEN_MASK     (1UL << RCC_APB2ENR_IOPAEN_POS)

/** @brief Bit 3 of RCC_APB2ENR: I/O port B clock enable. */
#define RCC_APB2ENR_IOPBEN_POS      (3U)
#define RCC_APB2ENR_IOPBEN_MASK     (1UL << RCC_APB2ENR_IOPBEN_POS)

/** @brief Bit 3 of RCC_APB2ENR: I/O port C clock enable. */
#define RCC_APB2ENR_IOPCEN_POS      (4U)
#define RCC_APB2ENR_IOPCEN_MASK     (1UL << RCC_APB2ENR_IOPCEN_POS)

/** @brief Bit 12 of RCC_APB2ENR: SPI 1 clock enable. */
#define RCC_APB2ENR_SPI1EN_POS      (12U)
#define RCC_APB2ENR_SPI1EN_MASK     (1UL << RCC_APB2ENR_SPI1EN_POS)

/** @brief Bit 14 of RCC_APB1ENR: SPI 2 clock enable. */
#define RCC_APB1ENR_SPI2EN_POS      (14U)
#define RCC_APB1ENR_SPI2EN_MASK     (1UL << RCC_APB1ENR_SPI2EN_POS)

/* Compile-time verification of RCC_APB2ENR / RCC_APB1ENR offsets */
_Static_assert(offsetof(RCC_RegDef_t, APB2ENR) == 0x18U, "RCC_APB2ENR offset must be 0x18");
_Static_assert(offsetof(RCC_RegDef_t, APB1ENR) == 0x1CU, "RCC_APB1ENR offset must be 0x1C");



/* ============================================================================
 * 2. GPIO — PORT A / B / C (Stage 2B-2)
 * ============================================================================ */

/* TODO (Step 2B-2):
 * 1. Check RM0008 Section 3.3: define GPIOA_BASE_ADDR, GPIOB_BASE_ADDR, GPIOC_BASE_ADDR.
 * 2. Check RM0008 Section 9.5: write GPIO_RegDef_t and GPIOA, GPIOB, GPIOC macros.
 * 3. Check RM0008 Section 9.2: write 4-bit CRL/CRH configuration values, pin bit
 *    positions for SPI1/SPI2/LED PC13, and BSRR atomic set/reset masks.
 * 4. Add _Static_assert checks for GPIO_RegDef_t register offsets.
 */

#define GPIOA_BASE_ADDR             (PERIPH_BASE_ADDR + 0x00010800UL)
#define GPIOB_BASE_ADDR             (PERIPH_BASE_ADDR + 0x00010C00UL)
#define GPIOC_BASE_ADDR             (PERIPH_BASE_ADDR + 0x00011000UL)

typedef struct
{
    uint32_t CRL;   /**< Offset 0x00: Port configuration register low */       
    uint32_t CRH;
    uint32_t IDR;
    uint32_t ODR;
    uint32_t BSRR;
    uint32_t BRR;
    uint32_t LCKR;
} GPIO_RegDef_t;

/**
 * @brief  Configure 4-bit [CNF:MODE] for any GPIO pin (0..15).
 */
#define GPIO_CRL_PIN1_POS           (0U)

#define GPIO_CRL_PIN2_POS           (4U)

#define GPIO_CRL_PIN3_POS           (8U)

#define GPIO_CRL_PIN4_POS           (12U)

#define GPIO_CRL_PIN5_POS           (16U)

#define GPIO_CRL_PIN6_POS           (20U)

#define GPIO_CRL_PIN7_POS           (24U)

#define GPIO_CRL_PIN_MASK_

_Static_assert(offsetof(GPIO_RegDef_t, CRL) == 0x00UL, "GPIO_CRL offset must be 0x00");
_Static_assert(offsetof(GPIO_RegDef_t, CRH) == 0x04UL, "GPIO_CRL offset must be 0x04");
_Static_assert(offsetof(GPIO_RegDef_t, IDR) == 0x08UL, "GPIO_CRL offset must be 0x08");
_Static_assert(offsetof(GPIO_RegDef_t, ODR) == 0x0CUL, "GPIO_CRL offset must be 0x0C");
_Static_assert(offsetof(GPIO_RegDef_t, BSRR) == 0x10UL, "GPIO_CRL offset must be 0x10");
_Static_assert(offsetof(GPIO_RegDef_t, BRR) == 0x14UL, "GPIO_CRL offset must be 0x14");
_Static_assert(offsetof(GPIO_RegDef_t, LCKR) == 0x18UL, "GPIO_CRL offset must be 0x18");



/* ============================================================================
 * 3. SPI — SPI1 / SPI2 (Stage 2B-3)
 * ============================================================================ */

/* TODO (Step 2B-3):
 * 1. Check RM0008 Section 3.3: define SPI1_BASE_ADDR, SPI2_BASE_ADDR.
 * 2. Check RM0008 Section 25.5.10: write SPI_RegDef_t and SPI1, SPI2 macros.
 * 3. Check RM0008 Section 25.5: write _POS / _MASK macros for CR1, CR2, SR, DR.
 * 4. Add _Static_assert checks for SPI_RegDef_t register offsets.
 */

#endif /* STM32F103_REGS_H */
