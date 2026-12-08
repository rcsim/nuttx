/****************************************************************************
 * boards/renesas/rx671/ek-rx671/src/rx671_boot.c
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

#include <nuttx/board.h>

#include "rx671.h"
#include "hardware/rx671_mpc.h"
#include "ek-rx671.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_boardinitialize
 *
 * Description:
 *   Called from hardware_setup() before the console is set up: pins of the
 *   console and of the LEDs.
 *
 ****************************************************************************/

void rx671_boardinitialize(void)
{
#ifdef CONFIG_RX671_SCI6
  rx671_pin_peripheral(SCI6_TXD_PORT, SCI6_TXD_PIN, RX671_MPC_PSEL_SCI6);
  rx671_pin_peripheral(SCI6_RXD_PORT, SCI6_RXD_PIN, RX671_MPC_PSEL_SCI6);
#endif

#ifdef CONFIG_ARCH_LEDS
  rx671_autoled_initialize();
#endif
}

/****************************************************************************
 * Name: board_late_initialize
 *
 * Description:
 *   Called by the OS after it has started (CONFIG_BOARD_LATE_INITIALIZE).
 *
 ****************************************************************************/

#ifdef CONFIG_BOARD_LATE_INITIALIZE
void board_late_initialize(void)
{
  rx671_bringup();
}
#endif
