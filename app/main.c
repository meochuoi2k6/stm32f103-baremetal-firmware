/* ============================================================================
 * File:        main.c
 * Description: Bare-metal test firmware for STM32F103C8T6 (Bluepill).
 * Reference:   ST RM0008 & STM32_DRIVER_PLAN.md (Stage 2 -> Stage 4).
 * Compliance:  MISRA C:2012 (Dir 4.6; Rules 8.1, 8.4, 15.6).
 *              Compiler extension note: uses __asm__ volatile ("nop") inside
 *              the idle loop to keep a clean breakpoint target for debugging.
 * ============================================================================ */

#include <stdint.h>
#include "stm32f103_regs.h"

/**
 * @brief   Application entry point for STM32F103C8T6 firmware.
 * @return  Standard C main signature (int); never returns.
 */
int main(void)
{
    /* TODO (Step 2C): Enable RCC peripheral clocks for GPIO and SPI */

    /* TODO (Step 2C): Configure GPIO pins for SPI1 / SPI2 and LED PC13 */

    for (;;)
    {
        __asm__ volatile ("nop");
    }
}
