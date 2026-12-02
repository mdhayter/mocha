// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

// TinyUSB configuration for Mocha: a USB host on the Genesys 2's OHCI (one root port, full and
// low speed), bare metal, no RTOS.

#pragma once

#define CFG_TUSB_MCU OPT_MCU_NONE
#define CFG_TUSB_OS  OPT_OS_NONE
// Mocha's uprintf supports too few conversions for TinyUSB's log messages.
#define CFG_TUSB_DEBUG 0

// The controller (sw/vendor/patches/tinyusb/ohci: TUP_USBIP_OHCI_GENERIC).
#define TUP_USBIP_OHCI
#define TUP_USBIP_OHCI_GENERIC
#define TUP_OHCI_RHPORTS 1
void *tusb_mocha_ohci_regs(void);
#define OHCI_REG ((ohci_registers_t *)tusb_mocha_ohci_regs())

#define BOARD_TUH_RHPORT      0
#define CFG_TUH_ENABLED       1
#define CFG_TUH_MAX_SPEED     OPT_MODE_FULL_SPEED
#define CFG_TUSB_RHPORT0_MODE (OPT_MODE_HOST | OPT_MODE_FULL_SPEED)

// Everything the controller reads or writes by DMA lives in SRAM, which the core doesn't cache
// (see the .sram_uncached section in mocha_dram.ld).
#define CFG_TUH_MEM_SECTION [[gnu::section(".sram_uncached")]]
#define CFG_TUH_MEM_ALIGN   [[gnu::aligned(4)]]

#define CFG_TUH_ENUMERATION_BUFSIZE 256
#define CFG_TUH_HUB                 0
#define CFG_TUH_DEVICE_MAX          1
#define CFG_TUH_CDC                 0
#define CFG_TUH_HID                 0
#define CFG_TUH_MSC                 0
#define CFG_TUH_VENDOR              0
