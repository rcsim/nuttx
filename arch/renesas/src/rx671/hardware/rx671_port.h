/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_port.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_PORT_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_PORT_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* I/O ports (section 22 "I/O Ports").  Each register array has one byte
 * per port: port 0-9 at index 0-9, port A-H at index 10-17, port J at 18.
 */

#define RX671_PORT0              0
#define RX671_PORT1              1
#define RX671_PORT2              2
#define RX671_PORT3              3
#define RX671_PORT4              4
#define RX671_PORT5              5
#define RX671_PORT6              6
#define RX671_PORT7              7
#define RX671_PORT8              8
#define RX671_PORT9              9
#define RX671_PORTA              10
#define RX671_PORTB              11
#define RX671_PORTC              12
#define RX671_PORTD              13
#define RX671_PORTE              14
#define RX671_PORTF              15
#define RX671_PORTG              16
#define RX671_PORTH              17
#define RX671_PORTJ              18

#define RX671_PORT_PDR(p)        (RX671_PORT_BASE + 0x0000 + (p)) /* Direction */
#define RX671_PORT_PODR(p)       (RX671_PORT_BASE + 0x0020 + (p)) /* Output */
#define RX671_PORT_PIDR(p)       (RX671_PORT_BASE + 0x0040 + (p)) /* Input */
#define RX671_PORT_PMR(p)        (RX671_PORT_BASE + 0x0060 + (p)) /* Mode */
#define RX671_PORT_PCR(p)        (RX671_PORT_BASE + 0x00c0 + (p)) /* Pull-up */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_PORT_H */
