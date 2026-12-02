// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

// Enumerate a USB device on the Genesys 2's OHCI with TinyUSB's host stack: wait for a device to
// mount, then read its device descriptor and its manufacturer and product strings.
// Board setup as for usb_ohci_smoketest; a device must be plugged in to J7's bottom port.

#include "hal/mocha.h"
#include "runtime/print.h"
#include "tusb.h"
#include <stdbool.h>
#include <stdint.h>

// Transfer buffers: the controller writes them by DMA, so they go where TinyUSB's own data is.
CFG_TUH_MEM_SECTION CFG_TUH_MEM_ALIGN static tusb_desc_device_t desc_device;
CFG_TUH_MEM_SECTION CFG_TUH_MEM_ALIGN static uint16_t desc_string[64];

static const uint16_t language_id = 0x0409; // English (US)

enum step { wait_mount, get_device, get_manufacturer, get_product, done, failed };
static volatile enum step step = wait_mount;
static volatile uint8_t dev_addr;
static volatile bool busy;

static uart_t uart;

void tuh_mount_cb(uint8_t daddr)
{
    uprintf(uart, "tinyusb: device mounted at address %x\n", daddr);
    dev_addr = daddr;
    step = get_device;
}

void tuh_umount_cb(uint8_t daddr)
{
    uprintf(uart, "tinyusb: device %x unmounted\n", daddr);
    step = failed;
}

// Print a string descriptor's UTF-16 as ASCII (anything else as '?').
static void print_string(const char *what)
{
    uint8_t len = ((const uint8_t *)desc_string)[0];
    char text[64];
    size_t n = 0;
    for (size_t i = 1; i < len / 2 && n < sizeof(text) - 1; i++) {
        uint16_t c = desc_string[i];
        text[n++] = (c >= 0x20 && c < 0x7f) ? (char)c : '?';
    }
    text[n] = '\0';
    uprintf(uart, "tinyusb: %s: \"%s\"\n", what, text);
}

static void xfer_done(tuh_xfer_t *xfer)
{
    busy = false;
    if (xfer->result != XFER_RESULT_SUCCESS) {
        uprintf(uart, "tinyusb: transfer failed (result %x) at step %x\n", xfer->result, step);
        step = failed;
        return;
    }
    switch (step) {
    case get_device:
        uprintf(uart,
                "tinyusb: device descriptor: USB %x, class %x, max packet %x, VID %x, PID %x, "
                "release %x, configurations %x\n",
                desc_device.bcdUSB, desc_device.bDeviceClass, desc_device.bMaxPacketSize0,
                desc_device.idVendor, desc_device.idProduct, desc_device.bcdDevice,
                desc_device.bNumConfigurations);
        step = get_manufacturer;
        break;
    case get_manufacturer:
        print_string("manufacturer");
        step = get_product;
        break;
    case get_product:
        print_string("product");
        step = done;
        break;
    default:
        break;
    }
}

// Start the next request, once the previous one has finished.
static bool request(void)
{
    if (busy) {
        return true;
    }
    bool ok = true;
    busy = true;
    switch (step) {
    case get_device:
        ok = tuh_descriptor_get_device(dev_addr, &desc_device, sizeof(desc_device), xfer_done, 0);
        break;
    case get_manufacturer:
        if (desc_device.iManufacturer == 0) {
            busy = false;
            step = get_product;
            return true;
        }
        ok = tuh_descriptor_get_manufacturer_string(dev_addr, language_id, desc_string,
                                                    sizeof(desc_string), xfer_done, 0);
        break;
    case get_product:
        if (desc_device.iProduct == 0) {
            busy = false;
            step = done;
            return true;
        }
        ok = tuh_descriptor_get_product_string(dev_addr, language_id, desc_string,
                                               sizeof(desc_string), xfer_done, 0);
        break;
    default:
        busy = false;
        break;
    }
    if (!ok) {
        busy = false;
    }
    return ok;
}

bool test_main()
{
    uart = mocha_system_uart();
    timer_t timer = mocha_system_timer();
    timer_init(timer);
    timer_enable_write(timer, true);

    tusb_rhport_init_t host_init = { .role = TUSB_ROLE_HOST, .speed = TUSB_SPEED_AUTO };
    if (!tusb_init(BOARD_TUH_RHPORT, &host_init)) {
        uprintf(uart, "tinyusb: init failed\n");
        return false;
    }
    uprintf(uart, "tinyusb: host started\n");

    uint64_t start_us = timer_value_read_us(timer);
    while (step != done && step != failed) {
        // No interrupts yet: poll the controller, then let the stack run.
        tuh_int_handler(BOARD_TUH_RHPORT, false);
        tuh_task();
        if (step != wait_mount && !request()) {
            uprintf(uart, "tinyusb: request refused at step %x\n", step);
            step = failed;
        }
        if (timer_value_read_us(timer) - start_us > 10000000u) {
            uprintf(uart, "tinyusb: timed out at step %x\n", step);
            step = failed;
        }
    }
    uprintf(uart, "tinyusb: %s\n", step == done ? "enumerated" : "FAILED");
    return step == done;
}
