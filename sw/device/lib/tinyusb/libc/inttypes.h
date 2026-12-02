// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

// Mocha builds freestanding, without a C library. TinyUSB includes <inttypes.h> but uses
// nothing from it beyond <stdint.h>.

#pragma once
#include <stdint.h>
