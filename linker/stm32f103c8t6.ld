/* ============================================================================
 * File:        stm32f103c8t6.ld
 * Description: Minimal linker script for STM32F103C8T6 (Bluepill).
 * Reference:   STM32F103C8 Datasheet (64 KB Flash, 20 KB SRAM) & RM0008 (Sec 3.3)
 * ============================================================================ */

/* Entry point executed immediately on MCU Reset */
ENTRY(Reset_Handler)

/* Physical memory regions on STM32F103C8T6 */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

/* Initial Main Stack Pointer (MSP) placed at the top of SRAM (0x20000000 + 20KB = 0x20005000).
 * Cortex-M3 uses a Full-Descending stack, growing downward from high to low addresses. */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    /* 1. Interrupt Vector Table: must reside at the start of Flash (0x08000000) */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* 2. Executable code (.text) and read-only constants (.rodata) stored in Flash */
    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* Flash source address holding initial values for .data variables */
    _sidata = LOADADDR(.data);

    /* 3. Non-zero initialized globals/statics:
     * Runtime address (VMA) in SRAM; load address (LMA) in Flash */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH

    /* 4. Zero-initialized globals/statics:
     * Occupies no Flash space; cleared to zero in SRAM by Reset_Handler */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM

    /* Discard unused metadata sections in bare-metal firmware */
    /DISCARD/ :
    {
        *(.comment)
        *(.ARM.exidx*)
        *(.ARM.extab*)
    }
}
