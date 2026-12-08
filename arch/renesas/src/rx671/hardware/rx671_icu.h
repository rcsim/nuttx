/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_icu.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_ICU_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_ICU_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Interrupt controller (section 15 "Interrupt Controller (ICUE)").  IR, IER
 * and IPR are indexed by vector number: IRn is one byte per vector, IER
 * holds one enable bit per vector, IPRn is one byte per vector from vector
 * 32 on (vectors 16-31 share IPR0-IPR7, see rx671_irq.c).
 */

#define RX671_ICU_IR(v)          (RX671_ICU_BASE + 0x0000 + (v))
#define RX671_ICU_IER(v)         (RX671_ICU_BASE + 0x0200 + ((v) >> 3))
#define RX671_ICU_IERBIT(v)      (1 << ((v) & 7))
#define RX671_ICU_IPR(n)         (RX671_ICU_BASE + 0x0300 + (n))
#define RX671_ICU_IRQCR(n)       (RX671_ICU_BASE + 0x0500 + (n))
#define RX671_ICU_IRQFLTE0       (RX671_ICU_BASE + 0x0520)  /* IRQ0-7 */
#define RX671_ICU_IRQFLTE1       (RX671_ICU_BASE + 0x0521)  /* IRQ8-15 */
#define RX671_ICU_IRQFLTC0       (RX671_ICU_BASE + 0x0528)  /* 16-bit */
#define RX671_ICU_IRQFLTC1       (RX671_ICU_BASE + 0x052a)  /* 16-bit */
#define RX671_ICU_GRPBL0         (RX671_ICU_BASE + 0x0630)  /* 32-bit */
#define RX671_ICU_GENBL0         (RX671_ICU_BASE + 0x0670)  /* 32-bit */

/* IR: interrupt request flag */

#define RX671_ICU_IR_IR          (1 << 0)

/* IPR: interrupt priority level (0 = disabled, 15 = highest) */

#define RX671_ICU_IPR_MASK       0x0f

/* IRQCR: pin interrupt detection */

#define RX671_ICU_IRQCR_IRQMD_SHIFT 2
#define RX671_ICU_IRQCR_IRQMD_MASK  (3 << RX671_ICU_IRQCR_IRQMD_SHIFT)
#define RX671_ICU_IRQCR_LOW         (0 << RX671_ICU_IRQCR_IRQMD_SHIFT)
#define RX671_ICU_IRQCR_FALLING     (1 << RX671_ICU_IRQCR_IRQMD_SHIFT)
#define RX671_ICU_IRQCR_RISING      (2 << RX671_ICU_IRQCR_IRQMD_SHIFT)
#define RX671_ICU_IRQCR_BOTH        (3 << RX671_ICU_IRQCR_IRQMD_SHIFT)

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_ICU_H */
