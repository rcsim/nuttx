/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_mpc.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MPC_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MPC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"
#include "hardware/rx671_port.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Multi-function pin controller (section 23 "Multi-Function Pin
 * Controller (MPC)").  PmnPFS is at 0x8c140 + 8 * port + pin.
 */

#define RX671_MPC_PWPR           (RX671_MPC_BASE + 0x001f)
#define RX671_MPC_PFS(p, n)      (RX671_MPC_BASE + 0x0040 + 8 * (p) + (n))

/* PWPR: write protection of the PFS registers */

#define RX671_MPC_PWPR_PFSWE     (1 << 6)  /* PFS writes enabled */
#define RX671_MPC_PWPR_B0WI      (1 << 7)  /* PFSWE write disabled */

/* PmnPFS */

#define RX671_MPC_PFS_PSEL_MASK  0x3f      /* Peripheral function */
#define RX671_MPC_PFS_ISEL       (1 << 6)  /* IRQ input */
#define RX671_MPC_PFS_ASEL       (1 << 7)  /* Analog input */

/* Peripheral function codes (Table 23.2, 144-pin LFQFP) */

#define RX671_MPC_PSEL_SCI6      0x0a      /* P00 TXD6, P01 RXD6 */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MPC_H */
