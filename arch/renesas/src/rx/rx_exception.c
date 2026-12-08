/****************************************************************************
 * arch/renesas/src/rx/rx_exception.c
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

#include <assert.h>
#include <debug.h>
#include <inttypes.h>
#include <stdint.h>

#include <nuttx/compiler.h>
#include <nuttx/irq.h>
#include <arch/irq.h>

#include "renesas_internal.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define FVECT_SECT  locate_data(".fvectors")

/* Slots of the exception vector table (offset from 0xffffff80 / 4) */

#define RX_EXC_PRIVILEGED     20  /* 0xffffffd0 */
#define RX_EXC_ACCESS         21  /* 0xffffffd4 */
#define RX_EXC_UNDEFINED      23  /* 0xffffffdc */
#define RX_EXC_ADDRESS        24  /* 0xffffffe0, RXv3 only */
#define RX_EXC_FLOATINGPOINT  25  /* 0xffffffe4 */
#define RX_EXC_NMI            30  /* 0xfffffff8 */

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

void _start(void);                                  /* rx_head.S */
void rx_exception(int slot, uint32_t *regs) noreturn_function;

/****************************************************************************
 * Public Data
 ****************************************************************************/

/* Reset vector.  The exception vector table before it (_except_vectors,
 * 0xffffff80) is generated in rx_vector.S.
 */

const void *hardware_vectors[] FVECT_SECT =
{
  _start                      /* 0xfffffffc  Power-on reset PC */
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx_exception
 *
 * Description:
 *   Called from the exception entry stubs (rx_vector.S) with the slot of
 *   the exception vector table and the register context saved at the
 *   exception.  None of these exceptions can be recovered from: report it
 *   and stop, with the context as the current interrupt context so that
 *   the panic dumps the faulting registers.
 *
 ****************************************************************************/

void rx_exception(int slot, uint32_t *regs)
{
  const char *name;

  switch (slot)
    {
      case RX_EXC_PRIVILEGED:
        name = "Privileged instruction";
        break;

      case RX_EXC_ACCESS:
        name = "Access";
        break;

      case RX_EXC_UNDEFINED:
        name = "Undefined instruction";
        break;

#ifdef __RXv3__
      case RX_EXC_ADDRESS:
        name = "Address";
        break;
#endif

      case RX_EXC_FLOATINGPOINT:
        name = "Floating-point";
        break;

      case RX_EXC_NMI:
        name = "Non-maskable interrupt";
        break;

      default:
        name = "Reserved";
        break;
    }

  up_set_current_regs(regs);

  _alert("%s exception at PC %08" PRIx32 ", PSW %08" PRIx32 "\n",
         name, regs[REG_PC], regs[REG_PSW]);
  PANIC_WITH_REGS("exception", regs);

  for (; ; );
}
