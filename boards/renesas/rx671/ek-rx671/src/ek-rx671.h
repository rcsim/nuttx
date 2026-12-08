/****************************************************************************
 * boards/renesas/rx671/ek-rx671/src/ek-rx671.h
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

#ifndef __BOARDS_RENESAS_RX671_EK_RX671_SRC_EK_RX671_H
#define __BOARDS_RENESAS_RX671_EK_RX671_SRC_EK_RX671_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include "hardware/rx671_port.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* LEDs (active high), EK-RX671 User's Manual Table 5-20 */

#define LED1_PORT       RX671_PORT5   /* LED1 blue, P56 */
#define LED1_PIN        6
#define LED2_PORT       RX671_PORT8   /* LED2 green, P82 */
#define LED2_PIN        2
#define LED3_PORT       RX671_PORT2   /* LED3 red, P25 */
#define LED3_PIN        5

/* User switches (active low, external pull-ups), EK-RX671 User's Manual
 * Table 5-21
 */

#define BUTTON_S1_PORT  RX671_PORTC   /* S1, PC3 */
#define BUTTON_S1_PIN   3
#define BUTTON_S1_IRQ   11            /* IRQ11 */
#define BUTTON_S2_PORT  RX671_PORTC   /* S2, PC5 */
#define BUTTON_S2_PIN   5
#define BUTTON_S2_IRQ   5             /* IRQ5 */

/* Console SCI6 to the FT234XD USB serial converter (J27):
 * P00 TXD6, P01 RXD6 (E35/E37 shorted by default)
 */

#define SCI6_TXD_PORT   RX671_PORT0
#define SCI6_TXD_PIN    0
#define SCI6_RXD_PORT   RX671_PORT0
#define SCI6_RXD_PIN    1

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifndef __ASSEMBLY__

/****************************************************************************
 * Name: rx671_bringup
 *
 * Description:
 *   Bring up the board features (called from board_late_initialize()).
 *
 ****************************************************************************/

int rx671_bringup(void);

/****************************************************************************
 * Name: rx671_autoled_initialize
 ****************************************************************************/

#ifdef CONFIG_ARCH_LEDS
void rx671_autoled_initialize(void);
#endif

#endif /* __ASSEMBLY__ */
#endif /* __BOARDS_RENESAS_RX671_EK_RX671_SRC_EK_RX671_H */
