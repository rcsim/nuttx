/****************************************************************************
 * arch/renesas/src/rx671/rx671_hardware_setup.c
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <stdint.h>

#include <nuttx/compiler.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_system.h"

/****************************************************************************
 * Public Data
 ****************************************************************************/

/* Option-setting memory, 0xfe7f5d00-0xfe7f5d7f (RX671 User's Manual,
 * section 7): the image carries the erased value 0xffffffff in every word.
 * That keeps the factory settings: single-chip mode, little endian, IWDT
 * and WDT stopped after reset, LVD off, no ID code protection.
 *
 * This area has a limited number of program cycles (TN-RX*-A0276B): flash
 * tools should skip it unless a setting really changes.
 *
 * The table lives in this file, which is always linked: the linker would
 * drop an object that holds nothing but this table.
 */

const uint32_t g_rx671_ofs[32] locate_data(".ofs") =
{
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
  0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hardware_setup
 *
 * Description:
 *   Called from rx_head.S right after .data and .bss are initialized, with
 *   interrupts disabled: set up the clocks and the early board pins.
 *
 ****************************************************************************/

void hardware_setup(void)
{
  /* Unprotect the clock generation and operating mode registers */

  putreg16(RX671_PRCR_KEY | RX671_PRCR_PRC0 | RX671_PRCR_PRC1, RX671_PRCR);

  rx671_cgc_initialize();
  rx671_boardinitialize();

  /* Protect them again */

  putreg16(RX671_PRCR_KEY, RX671_PRCR);
}
