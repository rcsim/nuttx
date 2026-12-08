/****************************************************************************
 * arch/renesas/src/rx671/rx671_icu.c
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

#include <errno.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_icu.h"
#include "hardware/rx671_mpc.h"
#include "hardware/rx671_port.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Digital filter sampling clock: PCLKB/64 (IRQFLTC FCLKSELn = 3) */

#define IRQFLT_PCLKB_DIV64  3

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_icu_irqconfig
 ****************************************************************************/

int rx671_icu_irqconfig(int n, int port, int pin, int mode)
{
  irqstate_t flags;
  uint32_t fltc;
  uint32_t flte;
  uint16_t regval;
  uint8_t pfs;

  if (n < 0 || n > 15 || mode < RX671_IRQ_LOW || mode > RX671_IRQ_BOTHEDGES)
    {
      return -EINVAL;
    }

  flags = up_irq_save();

  /* Keep the request off while the pin and detection mode change */

  up_disable_irq(RX671_IRQ_PIN(n));

  /* Input pin with the IRQ function (PmnPFS.ISEL) */

  putreg8(getreg8(RX671_PORT_PMR(port)) & ~(1 << pin), RX671_PORT_PMR(port));
  putreg8(getreg8(RX671_PORT_PDR(port)) & ~(1 << pin), RX671_PORT_PDR(port));

  putreg8(0, RX671_MPC_PWPR);
  putreg8(RX671_MPC_PWPR_PFSWE, RX671_MPC_PWPR);
  pfs = getreg8(RX671_MPC_PFS(port, pin)) | RX671_MPC_PFS_ISEL;
  putreg8(pfs, RX671_MPC_PFS(port, pin));
  putreg8(0, RX671_MPC_PWPR);
  putreg8(RX671_MPC_PWPR_B0WI, RX671_MPC_PWPR);

  /* Digital filter: off while the clock is set, then on */

  flte = n < 8 ? RX671_ICU_IRQFLTE0 : RX671_ICU_IRQFLTE1;
  fltc = n < 8 ? RX671_ICU_IRQFLTC0 : RX671_ICU_IRQFLTC1;

  putreg8(getreg8(flte) & ~(1 << (n & 7)), flte);
  regval  = getreg16(fltc) & ~(3 << (2 * (n & 7)));
  regval |= IRQFLT_PCLKB_DIV64 << (2 * (n & 7));
  putreg16(regval, fltc);

  putreg8((getreg8(RX671_ICU_IRQCR(n)) & ~RX671_ICU_IRQCR_IRQMD_MASK) |
          (mode << RX671_ICU_IRQCR_IRQMD_SHIFT), RX671_ICU_IRQCR(n));

  putreg8(getreg8(flte) | (1 << (n & 7)), flte);

  /* Changing the mode can set the request flag: clear it (edge modes) */

  putreg8(0, RX671_ICU_IR(RX671_IRQ_PIN(n)));

  up_irq_restore(flags);
  return OK;
}
