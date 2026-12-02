# Copyright lowRISC and contributors (COSMIC project).
# Licensed under the Apache License, Version 2.0, see LICENSE for details.
# SPDX-License-Identifier: Apache-2.0

# TinyUSB's host stack and OHCI driver (sw/vendor/tinyusb), with Mocha's configuration and hooks.
set(TUSB ${CMAKE_CURRENT_LIST_DIR}/../../../vendor/tinyusb/src)
set(SRCS
  tusb_mocha.c
  ${TUSB}/tusb.c
  ${TUSB}/common/tusb_fifo.c
  ${TUSB}/host/usbh.c
  ${TUSB}/host/hub.c
  ${TUSB}/portable/ohci/ohci.c
)

mocha_add_library(NAME tinyusb LIBRARIES hal runtime SOURCES ${SRCS})
foreach(ARCH_NAME ${ARCHS})
  target_include_directories(tinyusb_${ARCH_NAME} PUBLIC ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/libc)
  # Vendored code: not held to Mocha's warnings and clang-tidy checks.
  target_include_directories(tinyusb_${ARCH_NAME} SYSTEM PUBLIC ${TUSB})
endforeach()
