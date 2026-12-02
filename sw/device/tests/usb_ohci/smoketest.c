// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

// Bring-up test of the USB host controller (OHCI) on the Genesys 2: registers, reset, frames,
// DMA into the HCCA, root port power, and, if a device is plugged in, a port reset.
// Host-mode board setup: JP1 and JP2 closed, nothing on J6, any device in J7's bottom port.

#include "hal/mocha.h"
#include "runtime/print.h"
#include <stdbool.h>
#include <stdint.h>

// The HCCA lives in the last 256 bytes of SRAM, which the core doesn't cache, so the
// controller's writes are visible without cache maintenance. Tests run from DRAM.
static const uint32_t hcca_offset = sram_length - 0x100u;

static bool check(uart_t uart, bool ok, const char *what)
{
    uprintf(uart, "usb_ohci: %s: %s\n", what, ok ? "ok" : "FAIL");
    return ok;
}

static void print_port(uart_t uart, usb_ohci_hc_rh_port_status ps)
{
    uprintf(uart,
            "usb_ohci: port: connect %x, enabled %x, suspend %x, overcurrent %x, reset %x, "
            "power %x, low speed %x, changes 0x%x\n",
            ps.ccs, ps.pes, ps.pss, ps.poci, ps.prs, ps.pps, ps.lsda,
            (ps.csc) | (ps.pesc << 1) | (ps.pssc << 2) | (ps.ocic << 3) | (ps.prsc << 4));
}

bool test_main()
{
    uart_t uart = mocha_system_uart();
    timer_t timer = mocha_system_timer();
    usb_ohci_t ohci = mocha_system_usb_ohci();
    usb_ohci_hcca *hcca = (usb_ohci_hcca *)((uint8_t *)mocha_system_sram() + hcca_offset);
    bool ok = true;

    timer_init(timer);
    timer_enable_write(timer, true);

    // Registers and reset
    uint32_t rev = usb_ohci_revision(ohci);
    uprintf(uart, "usb_ohci: HcRevision 0x%x\n", rev);
    ok &= check(uart, rev == 0x10u, "revision 1.0");
    ok &= check(uart, usb_ohci_reset(ohci), "software reset completes");
    ok &= check(uart, usb_ohci_state_read(ohci) == usb_ohci_state_suspend, "suspended after reset");
    ok &= check(uart, VOLATILE_READ(ohci->hc_fm_interval).fi == 11999u, "HcFmInterval reset value");
    usb_ohci_hc_rh_descriptor_a rha = usb_ohci_rh_descriptor_a(ohci);
    uprintf(uart, "usb_ohci: HcRhDescriptorA: ports %x, psm %x, nps %x, nocp %x, potpgt %x\n",
            rha.ndp, rha.psm, rha.nps, rha.nocp, rha.potpgt);
    ok &= check(uart, rha.ndp == 1u, "one root port");
    if (!ok) {
        return false;
    }

    // Frames, and the frame number written into the HCCA by DMA
    for (uint32_t i = 0; i < sizeof(*hcca) / sizeof(uint32_t); i++) {
        ((volatile uint32_t *)hcca)[i] = 0u;
    }
    usb_ohci_start(ohci, (uint32_t)(sram_base + hcca_offset));
    ok &= check(uart, usb_ohci_state_read(ohci) == usb_ohci_state_operational, "operational");
    uint16_t fn0 = usb_ohci_frame_number(ohci);
    timer_busy_sleep_us(timer, 20000u);
    uint16_t fn1 = usb_ohci_frame_number(ohci);
    uint16_t hcca_fn = hcca->frame_number;
    uprintf(uart, "usb_ohci: frames %x -> %x in 20 ms; HCCA frame number %x\n", fn0, fn1, hcca_fn);
    uint16_t frames = (uint16_t)(fn1 - fn0);
    uprintf(uart, "usb_ohci: HcHCCA 0x%x, HcInterruptStatus 0x%x, HcControl 0x%x\n",
            DEV_READ((uintptr_t)&ohci->hc_hcca), DEV_READ((uintptr_t)&ohci->hc_interrupt_status),
            DEV_READ((uintptr_t)&ohci->hc_control));
    ok &= check(uart, frames >= 18u && frames <= 22u, "1 ms frames");
    ok &= check(uart, hcca_fn != 0u && (uint16_t)(fn1 - hcca_fn) <= 2u, "HCCA written by DMA");

    // Root port power
    usb_ohci_port_power_on(ohci);
    uint32_t power_good_ms = 2u * rha.potpgt;
    timer_busy_sleep_us(timer, 1000u * (power_good_ms > 20u ? power_good_ms : 20u));
    usb_ohci_hc_rh_port_status ps = usb_ohci_port_status(ohci);
    print_port(uart, ps);
    ok &= check(uart, ps.pps == 1u, "port powered");
    ok &= check(uart, ps.poci == 0u, "no overcurrent (if this fails: JP1 open, or a short)");

    // A device, if there is one: wait for it to connect after power-up, debounce (USB 2.0
    // 7.1.7.3: 100 ms), then reset the port.
    uint32_t waited_ms = 0;
    while (!usb_ohci_port_status(ohci).ccs && waited_ms < 5000u) {
        timer_busy_sleep_us(timer, 10000u);
        waited_ms += 10u;
    }
    if (!usb_ohci_port_status(ohci).ccs) {
        uprintf(uart, "usb_ohci: no device connected (not a failure)\n");
    } else {
        uprintf(uart, "usb_ohci: device connected after %x ms\n", waited_ms);
        timer_busy_sleep_us(timer, 100000u);
        usb_ohci_port_clear_changes(ohci);
        usb_ohci_port_reset(ohci);
        waited_ms = 0;
        while (!usb_ohci_port_status(ohci).prsc && waited_ms < 100u) {
            timer_busy_sleep_us(timer, 1000u);
            waited_ms++;
        }
        ps = usb_ohci_port_status(ohci);
        print_port(uart, ps);
        uprintf(uart, "usb_ohci: port reset took %x ms; device is %s speed\n", waited_ms,
                ps.lsda ? "low" : "full");
        ok &= check(uart, ps.prsc == 1u && ps.prs == 0u, "port reset completes");
        ok &= check(uart, ps.pes == 1u, "port enabled after reset");
    }

    usb_ohci_port_power_off(ohci);
    usb_ohci_reset(ohci);
    return ok;
}
