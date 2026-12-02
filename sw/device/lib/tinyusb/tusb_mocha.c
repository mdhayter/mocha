// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

// TinyUSB's platform hooks for Mocha.

#include "tusb.h"
#include "hal/mocha.h"
#include <stdint.h>

#if defined(__CHERI_PURE_CAPABILITY__)
#include <cheriintrin.h>
#endif

void *tusb_mocha_ohci_regs(void)
{
    return (void *)mocha_system_usb_ohci();
}

// The timer must be initialised and enabled before TinyUSB runs.
uint32_t tusb_time_millis_api(void)
{
    return (uint32_t)(timer_value_read_us(mocha_system_timer()) / 1000u);
}

// No MMU: physical and virtual addresses are the same. On purecap CHERI, an address read back
// from a descriptor arrives as an untagged pointer, so rebuild a capability from SRAM (where
// CFG_TUH_MEM_SECTION puts TinyUSB's data) or DRAM.
void *tusb_app_virt_to_phys(void *virt_addr)
{
    return virt_addr;
}

void *tusb_app_phys_to_virt(void *phys_addr)
{
#if defined(__CHERI_PURE_CAPABILITY__)
    if (phys_addr == NULL) {
        return NULL;
    }
    ptraddr_t addr = cheri_address_get(phys_addr);
    void *base = (addr >= sram_base && addr < sram_base + sram_length) ?
                     mocha_system_sram() :
                     mocha_system_dram();
    return cheri_address_set(base, addr);
#else
    return phys_addr;
#endif
}

// Bare-metal Mocha polls the controller (tuh_int_handler from the main loop), so there's no
// interrupt to switch.
void hcd_int_enable(uint8_t rhport)
{
    (void)rhport;
}

void hcd_int_disable(uint8_t rhport)
{
    (void)rhport;
}
