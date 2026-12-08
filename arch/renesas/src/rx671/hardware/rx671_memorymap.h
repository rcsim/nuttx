/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_memorymap.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MEMORYMAP_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MEMORYMAP_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Peripheral register blocks used by the port (RX671 User's Manual:
 * Hardware, R01UH0899EJ0120, section 5 "I/O Registers").
 */

#define RX671_SYSTEM_BASE     0x00080000  /* Clocks, module stop, reset */
#define RX671_FLASH_BASE      0x00081000  /* ROM cache */
#define RX671_ICU_BASE        0x00087000  /* Interrupt controller */
#define RX671_CMT_BASE        0x00088000  /* Compare match timer CMT0/CMT1 */
#define RX671_SCI0_BASE       0x0008a000  /* SCI0..SCI9: 0x20 apart */
#define RX671_PORT_BASE       0x0008c000  /* I/O ports */
#define RX671_MPC_BASE        0x0008c100  /* Multi-function pin controller */
#define RX671_RTC_BASE        0x0008c400  /* Realtime clock */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_MEMORYMAP_H */
