// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

#include "hal/usb_ohci.h"
#include "hal/mmio.h"
#include <stdbool.h>
#include <stdint.h>

// 1 ms frames: 12000 full-speed bit times, minus 1.
static const uint32_t frame_interval = 11999u;

uint32_t usb_ohci_revision(usb_ohci_t ohci)
{
    return VOLATILE_READ(ohci->hc_revision).rev;
}

bool usb_ohci_reset(usb_ohci_t ohci)
{
    VOLATILE_WRITE(ohci->hc_command_status, (usb_ohci_hc_command_status){ .hcr = 1u });
    // The specification allows 10 us; poll a generous number of times.
    for (uint32_t i = 0; i < 100000u; i++) {
        if (!VOLATILE_READ(ohci->hc_command_status).hcr) {
            return true;
        }
    }
    return false;
}

void usb_ohci_start(usb_ohci_t ohci, uint32_t hcca_addr)
{
    // FSMPS as in OHCI 5.4: (FI - MAXIMUM_OVERHEAD) * 6 / 7, with an overhead of 210 bit times.
    usb_ohci_hc_fm_interval fm = {
        .fi = frame_interval,
        .fsmps = ((frame_interval - 210u) * 6u) / 7u,
        .fit = !VOLATILE_READ(ohci->hc_fm_interval).fit,
    };
    VOLATILE_WRITE(ohci->hc_fm_interval, fm);
    VOLATILE_WRITE(ohci->hc_periodic_start,
                   (usb_ohci_hc_periodic_start){ .ps = (frame_interval * 9u) / 10u });
    VOLATILE_WRITE(ohci->hc_hcca, (usb_ohci_hc_hcca){ .hcca = hcca_addr >> 8 });

    usb_ohci_hc_control ctrl = VOLATILE_READ(ohci->hc_control);
    ctrl.hcfs = usb_ohci_state_operational;
    VOLATILE_WRITE(ohci->hc_control, ctrl);
}

usb_ohci_state usb_ohci_state_read(usb_ohci_t ohci)
{
    return (usb_ohci_state)VOLATILE_READ(ohci->hc_control).hcfs;
}

uint16_t usb_ohci_frame_number(usb_ohci_t ohci)
{
    return (uint16_t)VOLATILE_READ(ohci->hc_fm_number).fn;
}

usb_ohci_hc_rh_descriptor_a usb_ohci_rh_descriptor_a(usb_ohci_t ohci)
{
    return VOLATILE_READ(ohci->hc_rh_descriptor_a);
}

void usb_ohci_port_power_on(usb_ohci_t ohci)
{
    // Global power (HcRhStatus LPSC) covers ganged switching; SetPortPower covers per-port.
    VOLATILE_WRITE(ohci->hc_rh_status, (usb_ohci_hc_rh_status){ .lpsc = 1u });
    VOLATILE_WRITE(ohci->hc_rh_port_status, (usb_ohci_hc_rh_port_status){ .pps = 1u });
}

void usb_ohci_port_power_off(usb_ohci_t ohci)
{
    // ClearPortPower is bit 9 (read as LSDA); ClearGlobalPower is bit 0 (read as LPS).
    VOLATILE_WRITE(ohci->hc_rh_port_status, (usb_ohci_hc_rh_port_status){ .lsda = 1u });
    VOLATILE_WRITE(ohci->hc_rh_status, (usb_ohci_hc_rh_status){ .lps = 1u });
}

usb_ohci_hc_rh_port_status usb_ohci_port_status(usb_ohci_t ohci)
{
    return VOLATILE_READ(ohci->hc_rh_port_status);
}

void usb_ohci_port_clear_changes(usb_ohci_t ohci)
{
    VOLATILE_WRITE(ohci->hc_rh_port_status,
                   ((usb_ohci_hc_rh_port_status){
                       .csc = 1u,
                       .pesc = 1u,
                       .pssc = 1u,
                       .ocic = 1u,
                       .prsc = 1u,
                   }));
}

void usb_ohci_port_reset(usb_ohci_t ohci)
{
    // SetPortReset is bit 4 (read as PRS).
    VOLATILE_WRITE(ohci->hc_rh_port_status, (usb_ohci_hc_rh_port_status){ .prs = 1u });
}
