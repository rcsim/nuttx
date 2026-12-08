/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_sci.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SCI_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SCI_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Serial communications interface (section 35 "Serial Communications
 * Interface (SCIk, SCIm, SCIh)"), asynchronous mode registers only.
 */

#define RX671_SCI_BASE(n)        (RX671_SCI0_BASE + 0x20 * (n))  /* SCI0-9 */

#define RX671_SCI_SMR_OFFSET     0x00  /* Serial mode */
#define RX671_SCI_BRR_OFFSET     0x01  /* Bit rate */
#define RX671_SCI_SCR_OFFSET     0x02  /* Serial control */
#define RX671_SCI_TDR_OFFSET     0x03  /* Transmit data */
#define RX671_SCI_SSR_OFFSET     0x04  /* Serial status */
#define RX671_SCI_RDR_OFFSET     0x05  /* Receive data */
#define RX671_SCI_SCMR_OFFSET    0x06  /* Smart card mode */
#define RX671_SCI_SEMR_OFFSET    0x07  /* Serial extended mode */

/* SMR */

#define RX671_SCI_SMR_CKS_MASK   0x03      /* PCLK divider: 0 = /1 */
#define RX671_SCI_SMR_STOP       (1 << 3)  /* 2 stop bits */
#define RX671_SCI_SMR_PM         (1 << 4)  /* Odd parity */
#define RX671_SCI_SMR_PE         (1 << 5)  /* Parity enabled */
#define RX671_SCI_SMR_CHR        (1 << 6)  /* 7-bit characters */
#define RX671_SCI_SMR_CM         (1 << 7)  /* Clock synchronous mode */

/* SCR */

#define RX671_SCI_SCR_CKE_MASK   0x03  /* Clock enable: 0 = on-chip */
#define RX671_SCI_SCR_TEIE       (1 << 2)
#define RX671_SCI_SCR_MPIE       (1 << 3)
#define RX671_SCI_SCR_RE         (1 << 4)
#define RX671_SCI_SCR_TE         (1 << 5)
#define RX671_SCI_SCR_RIE        (1 << 6)
#define RX671_SCI_SCR_TIE        (1 << 7)

/* SSR */

#define RX671_SCI_SSR_MPBT       (1 << 0)
#define RX671_SCI_SSR_MPB        (1 << 1)
#define RX671_SCI_SSR_TEND       (1 << 2)
#define RX671_SCI_SSR_PER        (1 << 3)
#define RX671_SCI_SSR_FER        (1 << 4)
#define RX671_SCI_SSR_ORER       (1 << 5)
#define RX671_SCI_SSR_RDRF       (1 << 6)
#define RX671_SCI_SSR_TDRE       (1 << 7)
#define RX671_SCI_SSR_ERRORS     (RX671_SCI_SSR_PER | RX671_SCI_SSR_FER | \
                                  RX671_SCI_SSR_ORER)

/* SEMR */

#define RX671_SCI_SEMR_ABCS      (1 << 4)  /* 8 base clocks per bit */
#define RX671_SCI_SEMR_NFEN      (1 << 5)  /* RXD noise filter */
#define RX671_SCI_SEMR_BGDM      (1 << 6)  /* Double-speed baud clock */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SCI_H */
