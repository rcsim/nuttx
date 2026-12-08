/****************************************************************************
 * arch/renesas/src/rx671/rx671_irq.c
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
#include <strings.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_icu.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define NO_IPR 0xff

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* Priority register of vectors 16-31 (RX671 User's Manual, Table 15.5).
 * From vector 32 on, IPRn belongs to vector n.
 */

static const uint8_t g_lowvector_ipr[16] =
{
  0,      /* 16 BSC BUSERR */
  0,      /* 17 ICU GROUPIE0 */
  0,      /* 18 RAM RAMERR */
  NO_IPR, /* 19 */
  NO_IPR, /* 20 */
  1,      /* 21 FCU FIFERR */
  NO_IPR, /* 22 */
  2,      /* 23 FCU FRDYI */
  NO_IPR, /* 24 */
  NO_IPR, /* 25 */
  3,      /* 26 ICU SWINT2 */
  3,      /* 27 ICU SWINT */
  4,      /* 28 CMT0 CMI0 */
  5,      /* 29 CMT1 CMI1 */
  6,      /* 30 CMTW0 CMWI0 */
  7,      /* 31 CMTW1 CMWI1 */
};

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_ipr
 *
 * Description:
 *   Return the IPR register index of a vector, or NO_IPR.
 *
 ****************************************************************************/

static int rx671_ipr(int vector)
{
  if (vector >= 32)
    {
      return vector;
    }
  else if (vector >= 16)
    {
      return g_lowvector_ipr[vector - 16];
    }

  return NO_IPR;
}

/****************************************************************************
 * Name: rx671_groupbl0_interrupt
 *
 * Description:
 *   Group BL0 interrupt: dispatch every enabled source that is pending.
 *   The sources are level requests that the peripheral handlers clear.
 *
 ****************************************************************************/

static int rx671_groupbl0_interrupt(int irq, void *context, void *arg)
{
  uint32_t pending;
  int bit;

  pending = getreg32(RX671_ICU_GRPBL0) & getreg32(RX671_ICU_GENBL0);
  while (pending != 0)
    {
      bit = ffs(pending) - 1;
      pending &= ~(1u << bit);
      irq_dispatch(RX671_GRPBL0_IRQBASE + bit, context);
    }

  return OK;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_irqinitialize
 ****************************************************************************/

void up_irqinitialize(void)
{
  irq_attach(RX671_GROUPBL0_IRQ, rx671_groupbl0_interrupt, NULL);
  up_enable_irq(RX671_GROUPBL0_IRQ);

#ifndef CONFIG_SUPPRESS_INTERRUPTS
  up_irq_enable();
#endif
}

/****************************************************************************
 * Name: up_disable_irq
 *
 * Description:
 *   Disable the IRQ specified by 'irq' at the interrupt controller: clear
 *   its IER bit, or its GENBL0 bit for a group BL0 source.
 *
 ****************************************************************************/

void up_disable_irq(int irq)
{
  irqstate_t flags;

  flags = up_irq_save();
  if (irq >= 0 && irq < RX671_NVECTORS)
    {
      putreg8(getreg8(RX671_ICU_IER(irq)) & ~RX671_ICU_IERBIT(irq),
              RX671_ICU_IER(irq));
    }
  else if (irq >= RX671_GRPBL0_IRQBASE && irq < NR_IRQS)
    {
      putreg32(getreg32(RX671_ICU_GENBL0) &
               ~(1u << (irq - RX671_GRPBL0_IRQBASE)), RX671_ICU_GENBL0);
    }

  up_irq_restore(flags);
}

/****************************************************************************
 * Name: up_enable_irq
 *
 * Description:
 *   Enable the IRQ specified by 'irq' at the interrupt controller.  A
 *   vector gets RX671_INTERRUPT_PRIORITY and its IER bit; a group BL0
 *   source gets its GENBL0 bit (vector 110 is enabled at initialization).
 *
 ****************************************************************************/

void up_enable_irq(int irq)
{
  irqstate_t flags;
  int ipr;

  flags = up_irq_save();
  if (irq >= 0 && irq < RX671_NVECTORS)
    {
      ipr = rx671_ipr(irq);
      if (ipr != NO_IPR)
        {
          putreg8(RX671_INTERRUPT_PRIORITY, RX671_ICU_IPR(ipr));
        }

      putreg8(getreg8(RX671_ICU_IER(irq)) | RX671_ICU_IERBIT(irq),
              RX671_ICU_IER(irq));
    }
  else if (irq >= RX671_GRPBL0_IRQBASE && irq < NR_IRQS)
    {
      putreg32(getreg32(RX671_ICU_GENBL0) |
               (1u << (irq - RX671_GRPBL0_IRQBASE)), RX671_ICU_GENBL0);
    }

  up_irq_restore(flags);
}
