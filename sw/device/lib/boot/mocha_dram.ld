/* Copyright lowRISC and contributors (COSMIC project). */
/* Licensed under the Apache License, Version 2.0, see LICENSE for details. */
/* SPDX-License-Identifier: Apache-2.0 */

OUTPUT_ARCH(riscv)

INCLUDE memory.ld

MEMORY {
    ram   (RWX) : ORIGIN = ORIGIN(DRAM), LENGTH = (LENGTH(DRAM))
}

_stack_len = 0x1000; /* 4 KiB */
INCLUDE mocha.ld

/* Data that a DMA device writes (the USB host controller's descriptors and buffers), in SRAM,
 * which the core doesn't cache. Not loaded and not cleared: its users initialise it. */
SECTIONS {
    .sram_uncached (NOLOAD) : ALIGN(256) {
        *(.sram_uncached)
        *(.sram_uncached.*)
    } > SRAM
}
