/****************************************************************************
 * arch/renesas/src/rx671/rx671_timerisr.c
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

#include <stdint.h>
#include <time.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>
#include <arch/board/board.h>

#include "clock/clock.h"
#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_cmt.h"
#include "hardware/rx671_system.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* CMT0 counts PCLKB/32 and interrupts every CLK_TCK-th of a second.  With
 * PCLKB = 60 MHz and the default 100 Hz tick, CMCOR = 18749.
 */

#define CMT0_DIV         32
#define CMT0_CMCOR       ((RX671_PCLKB_FREQUENCY / CMT0_DIV / CLK_TCK) - 1)

#if CMT0_CMCOR > 0xffff || CMT0_CMCOR < 1
#  error "System tick out of CMT0 range: change CONFIG_USEC_PER_TICK"
#endif

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_timerisr
 ****************************************************************************/

static int rx671_timerisr(int irq, void *context, void *arg)
{
  nxsched_process_timer();
  return OK;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_timer_initialize
 *
 * Description:
 *   Start CMT0 as the system timer.
 *
 ****************************************************************************/

void up_timer_initialize(void)
{
  /* Release CMT unit 0 from module stop */

  putreg16(RX671_PRCR_KEY | RX671_PRCR_PRC1, RX671_PRCR);
  putreg32(getreg32(RX671_MSTPCRA) & ~RX671_MSTPCRA_CMT0, RX671_MSTPCRA);
  putreg16(RX671_PRCR_KEY, RX671_PRCR);

  /* Stop CMT0, then program the period */

  putreg16(getreg16(RX671_CMT_CMSTR0) & ~RX671_CMT_CMSTR0_STR0,
           RX671_CMT_CMSTR0);
  putreg16(RX671_CMT_CMCR_RESERVED | RX671_CMT_CMCR_CKS_DIV32 |
           RX671_CMT_CMCR_CMIE, RX671_CMT0_CMCR);
  putreg16(0, RX671_CMT0_CMCNT);
  putreg16(CMT0_CMCOR, RX671_CMT0_CMCOR);

  irq_attach(RX671_CMI0_IRQ, rx671_timerisr, NULL);
  up_enable_irq(RX671_CMI0_IRQ);

  putreg16(getreg16(RX671_CMT_CMSTR0) | RX671_CMT_CMSTR0_STR0,
           RX671_CMT_CMSTR0);
}
