/****************************************************************************
 * arch/renesas/src/rx671/rx671_port.c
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

#include <stdbool.h>
#include <stdint.h>

#include <nuttx/irq.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_mpc.h"
#include "hardware/rx671_port.h"

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void rx671_modifyreg8(uint32_t addr, uint8_t clearbits,
                             uint8_t setbits)
{
  irqstate_t flags = up_irq_save();

  putreg8((getreg8(addr) & ~clearbits) | setbits, addr);
  up_irq_restore(flags);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_pin_peripheral
 ****************************************************************************/

void rx671_pin_peripheral(int port, int pin, uint8_t psel)
{
  irqstate_t flags = up_irq_save();
  uint8_t pfs;

  /* The pin must be a general I/O port while its function changes */

  rx671_modifyreg8(RX671_PORT_PMR(port), 1 << pin, 0);

  /* Unlock PmnPFS (B0WI first, then PFSWE), select, lock again */

  putreg8(0, RX671_MPC_PWPR);
  putreg8(RX671_MPC_PWPR_PFSWE, RX671_MPC_PWPR);

  pfs  = getreg8(RX671_MPC_PFS(port, pin)) & ~RX671_MPC_PFS_PSEL_MASK;
  pfs |= psel & RX671_MPC_PFS_PSEL_MASK;
  putreg8(pfs, RX671_MPC_PFS(port, pin));

  putreg8(0, RX671_MPC_PWPR);
  putreg8(RX671_MPC_PWPR_B0WI, RX671_MPC_PWPR);

  rx671_modifyreg8(RX671_PORT_PMR(port), 0, 1 << pin);
  up_irq_restore(flags);
}

/****************************************************************************
 * Name: rx671_gpio_output
 ****************************************************************************/

void rx671_gpio_output(int port, int pin, bool value)
{
  rx671_modifyreg8(RX671_PORT_PMR(port), 1 << pin, 0);
  rx671_gpio_write(port, pin, value);
  rx671_modifyreg8(RX671_PORT_PDR(port), 0, 1 << pin);
}

/****************************************************************************
 * Name: rx671_gpio_input
 ****************************************************************************/

void rx671_gpio_input(int port, int pin, bool pullup)
{
  rx671_modifyreg8(RX671_PORT_PMR(port), 1 << pin, 0);
  rx671_modifyreg8(RX671_PORT_PDR(port), 1 << pin, 0);
  rx671_modifyreg8(RX671_PORT_PCR(port), pullup ? 0 : 1 << pin,
                   pullup ? 1 << pin : 0);
}

/****************************************************************************
 * Name: rx671_gpio_write
 ****************************************************************************/

void rx671_gpio_write(int port, int pin, bool value)
{
  rx671_modifyreg8(RX671_PORT_PODR(port), value ? 0 : 1 << pin,
                   value ? 1 << pin : 0);
}

/****************************************************************************
 * Name: rx671_gpio_read
 ****************************************************************************/

bool rx671_gpio_read(int port, int pin)
{
  return (getreg8(RX671_PORT_PIDR(port)) & (1 << pin)) != 0;
}
