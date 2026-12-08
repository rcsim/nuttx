/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_cmt.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_CMT_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_CMT_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Compare match timer (section 29 "Compare Match Timer (CMT)") */

#define RX671_CMT_CMSTR0         (RX671_CMT_BASE + 0x0000)  /* 16-bit */
#define RX671_CMT0_CMCR          (RX671_CMT_BASE + 0x0002)  /* 16-bit */
#define RX671_CMT0_CMCNT         (RX671_CMT_BASE + 0x0004)  /* 16-bit */
#define RX671_CMT0_CMCOR         (RX671_CMT_BASE + 0x0006)  /* 16-bit */

/* CMSTR0 */

#define RX671_CMT_CMSTR0_STR0    (1 << 0)  /* CMT0 counting */

/* CMCR */

#define RX671_CMT_CMCR_CKS_DIV8   0x0000
#define RX671_CMT_CMCR_CKS_DIV32  0x0001
#define RX671_CMT_CMCR_CKS_DIV128 0x0002
#define RX671_CMT_CMCR_CKS_DIV512 0x0003
#define RX671_CMT_CMCR_CMIE       (1 << 6)  /* Compare match interrupt */
#define RX671_CMT_CMCR_RESERVED   (1 << 7)  /* Write 1 */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_CMT_H */
