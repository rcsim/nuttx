/****************************************************************************
 * arch/renesas/include/rx/irq.h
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

/* This file should never be included directly but, rather, only indirectly
 * through the chip irq.h.  It holds the definitions shared by all RX cores
 * (RXv2 register model, also used by RXv3 without the double-precision
 * FPU registers).
 */

#ifndef __ARCH_RENESAS_INCLUDE_RX_IRQ_H
#define __ARCH_RENESAS_INCLUDE_RX_IRQ_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#ifndef __ASSEMBLY__
#  include <stdint.h>
#endif

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* The task context below has no double-precision FPU registers: code that
 * uses them (-mdfpu) would corrupt them on every context switch.
 */

#ifdef __RX_DFPU_INSNS__
#  error "The double-precision FPU (-mdfpu) is not supported"
#endif

/* Vectors used by the common RX code.  The software interrupts save and
 * restore task contexts (rx_vector.S); their numbers are the same on all
 * RXv2/RXv3 parts.
 */

#define RX_NVECTORS             256  /* Relocatable vector table size */
#define RX_SWINT2_VECTOR        26   /* Software interrupt 2: context restore */
#define RX_SWINT_VECTOR         27   /* Software interrupt: context save */

/* Register save area.  The order matches PUSHREGS in rx_vector.S: the
 * hardware pushes PSW and PC, then R15..R1, FPSW, the accumulators and USP.
 */

#define REG_SP                  ( 0)
#define REG_ACC0LO              ( 1)
#define REG_ACC0HI              ( 2)
#define REG_ACC0GU              ( 3)
#define REG_ACC1LO              ( 4)
#define REG_ACC1HI              ( 5)
#define REG_ACC1GU              ( 6)
#define REG_FPSW                ( 7)
#define REG_R1                  ( 8)
#define REG_R2                  ( 9)
#define REG_R3                  (10)
#define REG_R4                  (11)
#define REG_R5                  (12)
#define REG_R6                  (13)
#define REG_R7                  (14)
#define REG_R8                  (15)
#define REG_R9                  (16)
#define REG_R10                 (17)
#define REG_R11                 (18)
#define REG_R12                 (19)
#define REG_R13                 (20)
#define REG_R14                 (21)
#define REG_R15                 (22)
#define REG_PC                  (23)
#define REG_PSW                 (24)
#define XCPTCONTEXT_REGS        (25)
#define XCPTCONTEXT_SIZE        (4 * XCPTCONTEXT_REGS)

/* PSW bits */

#define RX_PSW_INTERRUPT        (0x00010000) /* I: interrupts enabled */
#define RX_PSW_USER_STACK       (0x00020000) /* U: user stack pointer */

/****************************************************************************
 * Public Types
 ****************************************************************************/

#ifndef __ASSEMBLY__
struct xcptcontext
{
#ifdef CONFIG_ENABLE_ALL_SIGNALS
  /* These are saved copies of PC and PSW used during signal processing. */

  uint32_t saved_pc;
  uint32_t saved_sr;
#endif

  /* Register save area */

  uint32_t regs[XCPTCONTEXT_REGS];
};

/****************************************************************************
 * Inline functions
 ****************************************************************************/

/* Name: up_irq_save, up_irq_restore, and friends.
 *
 * NOTE: This function should never be called from application code and,
 * as a general rule unless you really know what you are doing, this
 * function should not be called directly from operation system code either:
 * Typically, the wrapper functions, enter_critical_section() and
 * leave_critical section(), are probably what you really want.
 */

/* Get the current value of the PSW */

static inline_function irqstate_t __getsr(void)
{
  irqstate_t flags;
  __asm__ __volatile__("mvfc psw, %0":"=r"(flags));
  return flags;
}

/* Set the new value of the PSW */

static inline_function void __setsr(irqstate_t psw)
{
  __asm__ __volatile__("mvtc %0, psw": :"r"(psw) : "memory");
}

/* Return program counter */

static inline_function uint32_t up_getpc(void)
{
  uint32_t pc;

  __asm__ __volatile__
    (
      "bsr 1f        \n\t"
      "1:            \n\t"
      "pop %0        \n\t"
      : "=r"(pc)
    );

  return pc;
}

/* Return the current stack pointer: R0 is the user or the interrupt stack
 * pointer, as selected by PSW.U.
 */

static inline_function uintptr_t up_getsp(void)
{
  uintptr_t sp;

  __asm__ __volatile__
    (
      "\tmov r0, %0\n\t"
      : "=r" (sp)
      :
      :"memory"
    );

  return sp;
}

/* Disable interrupts */

static inline_function void up_irq_disable(void)
{
  __asm__ __volatile__("CLRPSW I" : : : "memory");
}

/* Enable interrupts */

static inline_function void up_irq_enable(void)
{
  __asm__ __volatile__("SETPSW I" : : : "memory");
}

/* Return the current interrupt enable state and disable interrupts */

static inline_function irqstate_t up_irq_save(void)
{
  irqstate_t flags = __getsr();
  up_irq_disable();
  return flags;
}

/* Restore saved interrupt state */

static inline_function void up_irq_restore(irqstate_t flags)
{
  if ((flags & RX_PSW_INTERRUPT) != 0)
    {
      up_irq_enable();
    }
  else
    {
      up_irq_disable();
    }
}

/****************************************************************************
 * Name: up_getusrpc
 ****************************************************************************/

#define up_getusrpc(regs) \
    (((uint32_t *)((regs) ? (regs) : up_current_regs()))[REG_PC])

/****************************************************************************
 * Name: up_getusrsp
 ****************************************************************************/

#define up_getusrsp(regs) \
    ((uintptr_t)((uint32_t *)(regs))[REG_SP])

#endif /* __ASSEMBLY__ */
#endif /* __ARCH_RENESAS_INCLUDE_RX_IRQ_H */
