/****************************************************************************
 * arch/renesas/include/rx671/irq.h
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

/* This file should never be included directly but, rather, only indirectly
 * through nuttx/irq.h
 */

#ifndef __ARCH_RENESAS_INCLUDE_RX671_IRQ_H
#define __ARCH_RENESAS_INCLUDE_RX671_IRQ_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <arch/rx/irq.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* IRQ numbers.  On the RX671 the NuttX IRQ number of an interrupt is its
 * vector number in the relocatable vector table (RX671 User's Manual,
 * Table 15.5).  The sources of the group interrupt BL0 (vector 110) follow
 * the 256 vectors: IRQ 256 + n is the source of GRPBL0.ISn.
 */

#define RX671_SWINT2_IRQ        RX_SWINT2_VECTOR
#define RX671_SWINT_IRQ         RX_SWINT_VECTOR
#define RX671_CMI0_IRQ          28   /* CMT0 compare match */
#define RX671_CMI1_IRQ          29   /* CMT1 compare match */

#define RX671_RXI0_IRQ          58   /* SCI0 receive data full */
#define RX671_TXI0_IRQ          59   /* SCI0 transmit data empty */
#define RX671_RXI1_IRQ          60
#define RX671_TXI1_IRQ          61
#define RX671_RXI2_IRQ          62
#define RX671_TXI2_IRQ          63
#define RX671_IRQ0_IRQ          64   /* External pin interrupts IRQ0..IRQ15 */
#define RX671_IRQ_PIN(n)        (RX671_IRQ0_IRQ + (n))
#define RX671_RXI3_IRQ          80
#define RX671_TXI3_IRQ          81
#define RX671_RXI4_IRQ          82
#define RX671_TXI4_IRQ          83
#define RX671_RXI5_IRQ          84
#define RX671_TXI5_IRQ          85
#define RX671_RXI6_IRQ          86
#define RX671_TXI6_IRQ          87

#define RX671_GROUPBL0_IRQ      110  /* Group BL0 (SCI0-SCI7 TEI/ERI, ...) */

#define RX671_NVECTORS          RX_NVECTORS

/* Sources of group interrupt BL0 */

#define RX671_GRPBL0_IRQBASE    RX671_NVECTORS
#define RX671_TEI0_IRQ          (RX671_GRPBL0_IRQBASE + 0)
#define RX671_ERI0_IRQ          (RX671_GRPBL0_IRQBASE + 1)
#define RX671_TEI1_IRQ          (RX671_GRPBL0_IRQBASE + 2)
#define RX671_ERI1_IRQ          (RX671_GRPBL0_IRQBASE + 3)
#define RX671_TEI2_IRQ          (RX671_GRPBL0_IRQBASE + 4)
#define RX671_ERI2_IRQ          (RX671_GRPBL0_IRQBASE + 5)
#define RX671_TEI3_IRQ          (RX671_GRPBL0_IRQBASE + 6)
#define RX671_ERI3_IRQ          (RX671_GRPBL0_IRQBASE + 7)
#define RX671_TEI4_IRQ          (RX671_GRPBL0_IRQBASE + 8)
#define RX671_ERI4_IRQ          (RX671_GRPBL0_IRQBASE + 9)
#define RX671_TEI5_IRQ          (RX671_GRPBL0_IRQBASE + 10)
#define RX671_ERI5_IRQ          (RX671_GRPBL0_IRQBASE + 11)
#define RX671_TEI6_IRQ          (RX671_GRPBL0_IRQBASE + 12)
#define RX671_ERI6_IRQ          (RX671_GRPBL0_IRQBASE + 13)
#define RX671_GRPBL0_NSOURCES   32

#define NR_IRQS                 (RX671_GRPBL0_IRQBASE + RX671_GRPBL0_NSOURCES)

#endif /* __ARCH_RENESAS_INCLUDE_RX671_IRQ_H */
