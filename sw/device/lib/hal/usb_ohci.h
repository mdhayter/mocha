// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "hal/autogen/usb_ohci.h"
#include <stdbool.h>
#include <stdint.h>

// HcControl.HCFS: the controller's functional state.
typedef enum : uint32_t {
    usb_ohci_state_reset = 0,
    usb_ohci_state_resume = 1,
    usb_ohci_state_operational = 2,
    usb_ohci_state_suspend = 3,
} usb_ohci_state;

// The host controller communications area (OHCI 4.4): 256 bytes, 256-byte aligned, written by
// the controller.
typedef volatile struct [[gnu::aligned(256)]] {
    uint32_t interrupt_table[32];
    uint16_t frame_number;
    uint16_t pad1;
    uint32_t done_head;
    uint8_t reserved[116];
} usb_ohci_hcca;

uint32_t usb_ohci_revision(usb_ohci_t ohci);

// Software reset (HcCommandStatus.HCR). Leaves the controller in the suspend state with its
// registers at their reset values. Returns false if the reset doesn't finish in time.
bool usb_ohci_reset(usb_ohci_t ohci);

// Set the frame interval (1 ms frames) and periodic start, point the controller at the HCCA
// (its bus address, which must be 256-byte aligned) and enter the operational state, which
// starts frames and SOFs. No lists are enabled.
void usb_ohci_start(usb_ohci_t ohci, uint32_t hcca_addr);

usb_ohci_state usb_ohci_state_read(usb_ohci_t ohci);
uint16_t usb_ohci_frame_number(usb_ohci_t ohci);

// Root hub
usb_ohci_hc_rh_descriptor_a usb_ohci_rh_descriptor_a(usb_ohci_t ohci);
void usb_ohci_port_power_on(usb_ohci_t ohci);
void usb_ohci_port_power_off(usb_ohci_t ohci);
usb_ohci_hc_rh_port_status usb_ohci_port_status(usb_ohci_t ohci);
// Write 1 to clear all the port's change bits.
void usb_ohci_port_clear_changes(usb_ohci_t ohci);
// Start a port reset (about 10 ms; ends with PRSC set and the port enabled).
void usb_ohci_port_reset(usb_ohci_t ohci);
