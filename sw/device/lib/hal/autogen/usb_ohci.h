// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0
// Auto-generated: 'util/rdlgenerator.py gen-device-headers build/rdl/rdl.json sw/device/lib/hal/autogen'

#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct [[gnu::aligned(4)]] {
    uint32_t rev : 8;
    uint32_t : 24;
} usb_ohci_hc_revision;

typedef struct [[gnu::aligned(4)]] {
    uint32_t cbsr : 2;
    uint32_t ple : 1;
    uint32_t ie : 1;
    uint32_t cle : 1;
    uint32_t ble : 1;
    uint32_t hcfs : 2;
    uint32_t ir : 1;
    uint32_t rwc : 1;
    uint32_t rwe : 1;
    uint32_t : 21;
} usb_ohci_hc_control;

typedef struct [[gnu::aligned(4)]] {
    uint32_t hcr : 1;
    uint32_t clf : 1;
    uint32_t blf : 1;
    uint32_t ocr : 1;
    uint32_t : 12;
    uint32_t soc : 2;
    uint32_t : 14;
} usb_ohci_hc_command_status;

typedef struct [[gnu::aligned(4)]] {
    uint32_t so : 1;
    uint32_t wdh : 1;
    uint32_t sf : 1;
    uint32_t rd : 1;
    uint32_t ue : 1;
    uint32_t fno : 1;
    uint32_t rhsc : 1;
    uint32_t : 23;
    uint32_t oc : 1;
    uint32_t : 1;
} usb_ohci_hc_interrupt_status;

typedef struct [[gnu::aligned(4)]] {
    uint32_t so : 1;
    uint32_t wdh : 1;
    uint32_t sf : 1;
    uint32_t rd : 1;
    uint32_t ue : 1;
    uint32_t fno : 1;
    uint32_t rhsc : 1;
    uint32_t : 23;
    uint32_t oc : 1;
    uint32_t mie : 1;
} usb_ohci_hc_interrupt_enable;

typedef struct [[gnu::aligned(4)]] {
    uint32_t so : 1;
    uint32_t wdh : 1;
    uint32_t sf : 1;
    uint32_t rd : 1;
    uint32_t ue : 1;
    uint32_t fno : 1;
    uint32_t rhsc : 1;
    uint32_t : 23;
    uint32_t oc : 1;
    uint32_t mie : 1;
} usb_ohci_hc_interrupt_disable;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 8;
    uint32_t hcca : 24;
} usb_ohci_hc_hcca;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t pced : 28;
} usb_ohci_hc_period_current_ed;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t ched : 28;
} usb_ohci_hc_control_head_ed;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t cced : 28;
} usb_ohci_hc_control_current_ed;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t bhed : 28;
} usb_ohci_hc_bulk_head_ed;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t bced : 28;
} usb_ohci_hc_bulk_current_ed;

typedef struct [[gnu::aligned(4)]] {
    uint32_t : 4;
    uint32_t dh : 28;
} usb_ohci_hc_done_head;

typedef struct [[gnu::aligned(4)]] {
    uint32_t fi : 14;
    uint32_t : 2;
    uint32_t fsmps : 15;
    uint32_t fit : 1;
} usb_ohci_hc_fm_interval;

typedef struct [[gnu::aligned(4)]] {
    uint32_t fr : 14;
    uint32_t : 17;
    uint32_t frt : 1;
} usb_ohci_hc_fm_remaining;

typedef struct [[gnu::aligned(4)]] {
    uint32_t fn : 16;
    uint32_t : 16;
} usb_ohci_hc_fm_number;

typedef struct [[gnu::aligned(4)]] {
    uint32_t ps : 14;
    uint32_t : 18;
} usb_ohci_hc_periodic_start;

typedef struct [[gnu::aligned(4)]] {
    uint32_t lst : 12;
    uint32_t : 20;
} usb_ohci_hc_ls_threshold;

typedef struct [[gnu::aligned(4)]] {
    uint32_t ndp : 8;
    uint32_t psm : 1;
    uint32_t nps : 1;
    uint32_t dt : 1;
    uint32_t ocpm : 1;
    uint32_t nocp : 1;
    uint32_t : 11;
    uint32_t potpgt : 8;
} usb_ohci_hc_rh_descriptor_a;

typedef struct [[gnu::aligned(4)]] {
    uint32_t dr : 16;
    uint32_t ppcm : 16;
} usb_ohci_hc_rh_descriptor_b;

typedef struct [[gnu::aligned(4)]] {
    uint32_t lps : 1;
    uint32_t oci : 1;
    uint32_t : 13;
    uint32_t drwe : 1;
    uint32_t lpsc : 1;
    uint32_t ocic : 1;
    uint32_t : 13;
    uint32_t crwe : 1;
} usb_ohci_hc_rh_status;

typedef struct [[gnu::aligned(4)]] {
    uint32_t ccs : 1;
    uint32_t pes : 1;
    uint32_t pss : 1;
    uint32_t poci : 1;
    uint32_t prs : 1;
    uint32_t : 3;
    uint32_t pps : 1;
    uint32_t lsda : 1;
    uint32_t : 6;
    uint32_t csc : 1;
    uint32_t pesc : 1;
    uint32_t pssc : 1;
    uint32_t ocic : 1;
    uint32_t prsc : 1;
    uint32_t : 11;
} usb_ohci_hc_rh_port_status;

typedef volatile struct [[gnu::aligned(4)]] usb_ohci_memory_layout {
    /* usb_ohci.hc_revision (0x0) */
    const usb_ohci_hc_revision hc_revision;

    /* usb_ohci.hc_control (0x4) */
    usb_ohci_hc_control hc_control;

    /* usb_ohci.hc_command_status (0x8) */
    usb_ohci_hc_command_status hc_command_status;

    /* usb_ohci.hc_interrupt_status (0xc) */
    usb_ohci_hc_interrupt_status hc_interrupt_status;

    /* usb_ohci.hc_interrupt_enable (0x10) */
    usb_ohci_hc_interrupt_enable hc_interrupt_enable;

    /* usb_ohci.hc_interrupt_disable (0x14) */
    usb_ohci_hc_interrupt_disable hc_interrupt_disable;

    /* usb_ohci.hc_hcca (0x18) */
    usb_ohci_hc_hcca hc_hcca;

    /* usb_ohci.hc_period_current_ed (0x1c) */
    const usb_ohci_hc_period_current_ed hc_period_current_ed;

    /* usb_ohci.hc_control_head_ed (0x20) */
    usb_ohci_hc_control_head_ed hc_control_head_ed;

    /* usb_ohci.hc_control_current_ed (0x24) */
    usb_ohci_hc_control_current_ed hc_control_current_ed;

    /* usb_ohci.hc_bulk_head_ed (0x28) */
    usb_ohci_hc_bulk_head_ed hc_bulk_head_ed;

    /* usb_ohci.hc_bulk_current_ed (0x2c) */
    usb_ohci_hc_bulk_current_ed hc_bulk_current_ed;

    /* usb_ohci.hc_done_head (0x30) */
    const usb_ohci_hc_done_head hc_done_head;

    /* usb_ohci.hc_fm_interval (0x34) */
    usb_ohci_hc_fm_interval hc_fm_interval;

    /* usb_ohci.hc_fm_remaining (0x38) */
    const usb_ohci_hc_fm_remaining hc_fm_remaining;

    /* usb_ohci.hc_fm_number (0x3c) */
    const usb_ohci_hc_fm_number hc_fm_number;

    /* usb_ohci.hc_periodic_start (0x40) */
    usb_ohci_hc_periodic_start hc_periodic_start;

    /* usb_ohci.hc_ls_threshold (0x44) */
    usb_ohci_hc_ls_threshold hc_ls_threshold;

    /* usb_ohci.hc_rh_descriptor_a (0x48) */
    usb_ohci_hc_rh_descriptor_a hc_rh_descriptor_a;

    /* usb_ohci.hc_rh_descriptor_b (0x4c) */
    usb_ohci_hc_rh_descriptor_b hc_rh_descriptor_b;

    /* usb_ohci.hc_rh_status (0x50) */
    usb_ohci_hc_rh_status hc_rh_status;

    /* usb_ohci.hc_rh_port_status (0x54) */
    usb_ohci_hc_rh_port_status hc_rh_port_status;
} *usb_ohci_t;

_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_revision) == 0x0ul,
               "incorrect register hc_revision offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_control) == 0x4ul,
               "incorrect register hc_control offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_command_status) == 0x8ul,
               "incorrect register hc_command_status offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_interrupt_status) == 0xcul,
               "incorrect register hc_interrupt_status offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_interrupt_enable) == 0x10ul,
               "incorrect register hc_interrupt_enable offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_interrupt_disable) == 0x14ul,
               "incorrect register hc_interrupt_disable offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_hcca) == 0x18ul,
               "incorrect register hc_hcca offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_period_current_ed) == 0x1cul,
               "incorrect register hc_period_current_ed offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_control_head_ed) == 0x20ul,
               "incorrect register hc_control_head_ed offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_control_current_ed) == 0x24ul,
               "incorrect register hc_control_current_ed offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_bulk_head_ed) == 0x28ul,
               "incorrect register hc_bulk_head_ed offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_bulk_current_ed) == 0x2cul,
               "incorrect register hc_bulk_current_ed offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_done_head) == 0x30ul,
               "incorrect register hc_done_head offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_fm_interval) == 0x34ul,
               "incorrect register hc_fm_interval offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_fm_remaining) == 0x38ul,
               "incorrect register hc_fm_remaining offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_fm_number) == 0x3cul,
               "incorrect register hc_fm_number offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_periodic_start) == 0x40ul,
               "incorrect register hc_periodic_start offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_ls_threshold) == 0x44ul,
               "incorrect register hc_ls_threshold offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_rh_descriptor_a) == 0x48ul,
               "incorrect register hc_rh_descriptor_a offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_rh_descriptor_b) == 0x4cul,
               "incorrect register hc_rh_descriptor_b offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_rh_status) == 0x50ul,
               "incorrect register hc_rh_status offset");
_Static_assert(__builtin_offsetof(struct usb_ohci_memory_layout, hc_rh_port_status) == 0x54ul,
               "incorrect register hc_rh_port_status offset");

_Static_assert(sizeof(usb_ohci_hc_revision) == sizeof(uint32_t),
               "register type usb_ohci_hc_revision is not register sized");
_Static_assert(sizeof(usb_ohci_hc_control) == sizeof(uint32_t),
               "register type usb_ohci_hc_control is not register sized");
_Static_assert(sizeof(usb_ohci_hc_command_status) == sizeof(uint32_t),
               "register type usb_ohci_hc_command_status is not register sized");
_Static_assert(sizeof(usb_ohci_hc_interrupt_status) == sizeof(uint32_t),
               "register type usb_ohci_hc_interrupt_status is not register sized");
_Static_assert(sizeof(usb_ohci_hc_interrupt_enable) == sizeof(uint32_t),
               "register type usb_ohci_hc_interrupt_enable is not register sized");
_Static_assert(sizeof(usb_ohci_hc_interrupt_disable) == sizeof(uint32_t),
               "register type usb_ohci_hc_interrupt_disable is not register sized");
_Static_assert(sizeof(usb_ohci_hc_hcca) == sizeof(uint32_t),
               "register type usb_ohci_hc_hcca is not register sized");
_Static_assert(sizeof(usb_ohci_hc_period_current_ed) == sizeof(uint32_t),
               "register type usb_ohci_hc_period_current_ed is not register sized");
_Static_assert(sizeof(usb_ohci_hc_control_head_ed) == sizeof(uint32_t),
               "register type usb_ohci_hc_control_head_ed is not register sized");
_Static_assert(sizeof(usb_ohci_hc_control_current_ed) == sizeof(uint32_t),
               "register type usb_ohci_hc_control_current_ed is not register sized");
_Static_assert(sizeof(usb_ohci_hc_bulk_head_ed) == sizeof(uint32_t),
               "register type usb_ohci_hc_bulk_head_ed is not register sized");
_Static_assert(sizeof(usb_ohci_hc_bulk_current_ed) == sizeof(uint32_t),
               "register type usb_ohci_hc_bulk_current_ed is not register sized");
_Static_assert(sizeof(usb_ohci_hc_done_head) == sizeof(uint32_t),
               "register type usb_ohci_hc_done_head is not register sized");
_Static_assert(sizeof(usb_ohci_hc_fm_interval) == sizeof(uint32_t),
               "register type usb_ohci_hc_fm_interval is not register sized");
_Static_assert(sizeof(usb_ohci_hc_fm_remaining) == sizeof(uint32_t),
               "register type usb_ohci_hc_fm_remaining is not register sized");
_Static_assert(sizeof(usb_ohci_hc_fm_number) == sizeof(uint32_t),
               "register type usb_ohci_hc_fm_number is not register sized");
_Static_assert(sizeof(usb_ohci_hc_periodic_start) == sizeof(uint32_t),
               "register type usb_ohci_hc_periodic_start is not register sized");
_Static_assert(sizeof(usb_ohci_hc_ls_threshold) == sizeof(uint32_t),
               "register type usb_ohci_hc_ls_threshold is not register sized");
_Static_assert(sizeof(usb_ohci_hc_rh_descriptor_a) == sizeof(uint32_t),
               "register type usb_ohci_hc_rh_descriptor_a is not register sized");
_Static_assert(sizeof(usb_ohci_hc_rh_descriptor_b) == sizeof(uint32_t),
               "register type usb_ohci_hc_rh_descriptor_b is not register sized");
_Static_assert(sizeof(usb_ohci_hc_rh_status) == sizeof(uint32_t),
               "register type usb_ohci_hc_rh_status is not register sized");
_Static_assert(sizeof(usb_ohci_hc_rh_port_status) == sizeof(uint32_t),
               "register type usb_ohci_hc_rh_port_status is not register sized");
