/****************************************************************************
 * arch/renesas/src/rx/rx_vector.S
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

#include <nuttx/config.h>        /* NuttX configuration settings */
#include <arch/irq.h>           /* IRQ definitions */
#include "renesas_internal.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Size reserved for each interrupt entry stub (see _rx_vecstubs) */

#define RX_VECSTUB_SIZE 16
#define RX_EXCSTUB_SIZE 16
#define RX_NEXCEPTIONS  31  /* Fixed vector table slots 0xffffff80-0xfffffff8 */

/****************************************************************************
 * External references
 ****************************************************************************/

  .section .text
  .globl  _renesas_doirq               /* C interrupt processing logic */

  .section .bss
  .align  2
  .globl  _up_num_irq
_up_num_irq:
  .long   0
  .size   _up_num_irq, . - _up_num_irq

/****************************************************************************
 * Text
 ****************************************************************************/

  .section .text
  .text

/****************************************************************************
 * Macros
 ***************************************************************************/

/****************************************************************************
 * Macro: PUSHREGS
 *
 * Description:
 *   push registers to stacks
 *     registers : R15, R14, ..., R1, FPSW,
 *                 ACC1GU, ACC1HI, ACC1LO, ACC0GU, ACC0HI, ACC0LO, USP
 ***************************************************************************/

  .macro  PUSHREGS
  PUSHM   R1 - R15
  PUSHC   FPSW
  MVFACGU #0, A1, R15
  PUSH.L  R15
  MVFACHI #0, A1, R15
  PUSH.L  R15
  MVFACLO #0, A1, R15
  PUSH.L  R15
  MVFACGU #0, A0, R15
  PUSH.L  R15
  MVFACHI #0, A0, R15
  PUSH.L  R15
  MVFACLO #0, A0, R15
  PUSH.L  R15
  PUSHC   USP
  .endm

/****************************************************************************
 * Macro: POPREGS
 *
 * Description:
 *   ppop registers from stacks
 *     registers : USP, ACC0LO, ACC0,HI, ACC0GU, ACC1LO, ACC1,HI, ACC1GU,
 *                 FPSW, R1, R2, ..., R15
 ***************************************************************************/

 .macro  POPREGS
  POPC    USP
  POP     R15
  MVTACLO R15, A0
  POP     R15
  MVTACHI R15, A0
  POP     R15
  MVTACGU R15, A0
  POP     R15
  MVTACLO R15, A1
  POP     R15
  MVTACHI R15, A1
  POP     R15
  MVTACGU R15, A1
  POPC    FPSW
  POPM    R1 - R15
  .endm

/****************************************************************************
 * Name: _up_vector
 * R1 = ISP because PC jump from each interrupt handler to _up_vector
 ***************************************************************************/

  .global _up_vector
  .type   _up_vector, #function

_up_vector:
  SETPSW I               /* Re-enable interrupts. */
  PUSHREGS
  MOV.L   #_up_num_irq, R2
  MOV.L   [R2], R1
  MVFC    ISP, R2   /* stack pointer as 2nd args of _renesas_doirq */
  BSR.A   _renesas_doirq /* remaining R1 register as 1st args of _renesas_doirq */
  NOP
  MVFC    ISP, R2
  CMP     R2, R1
  BEQ     .lint_contextswitch
  NOP
  MOV.L   R1, R2
  MVFC    ISP, R1
  MOV.L   #(XCPTCONTEXT_SIZE), R3 /* R3 = Number of bytes to transfer */
  SMOVF      /* while(R3 > 0) {*R1++ = *R2++; R3--; } */
  NOP
.lint_contextswitch:
  POPREGS
  RTE
  NOP
  NOP
  .size   _up_vector, . - _up_vector

/****************************************************************************
 * Name: int up_saveusercontext(void *regs)
 *
 * Description:
 *   Save the context of the calling function at the point of the return from
 *   the
 *   call.  This basically a setjmp.
 *
 * Input Parameters:
 *   R1 = Address of register save array
 *
 * Returned Value:
 *   R1 = 0 on normal call; 1 on context switch
 ***************************************************************************/

  .globl  _up_saveusercontext
  .type   _up_saveusercontext, #function

_up_saveusercontext:
  INT     #RX_SWINT_VECTOR
  NOP
  NOP
  RTS
  NOP
  NOP
  .size   _up_saveusercontext,  . - _up_saveusercontext

_rx_swint_handler:
  PUSHREGS

  /* Then copy the stack content to the register context
   * array pointed to by r1
   */

  MVFC    ISP, R2     /* stack pointer as source context info */
  MOV.L   #XCPTCONTEXT_SIZE, R3   /* R3 = Number of bytes to transfer */
  SMOVF            /* while(R3 > 0) {*R1++ = *R2++; R3--; } */
  NOP
  SUB     #XCPTCONTEXT_SIZE, R1
  MOV.L   #1, R2
  MOV.L   R2, (REG_R1 * 4)[R1]  /* Return 1 on context switch */

  /* Called from a thread (user stack): record the context as it will be
   * after up_saveusercontext() returns, i.e. PC = the return address on
   * the caller's stack and SP above it.  Resuming at the RTS below would
   * pop that stack slot, which the caller has overwritten by then with
   * the return addresses of its later calls (renesas_fullcontextrestore
   * and others).
   */

  MOV.L   (REG_PSW * 4)[R1], R2
  BTST    #17, R2               /* PSW.U */
  BEQ     .Lswint_isp
  MVFC    USP, R3
  MOV.L   [R3], R2
  MOV.L   R2, (REG_PC * 4)[R1]
  ADD     #4, R3
  MOV.L   R3, (REG_SP * 4)[R1]

.Lswint_isp:

  /* Then restore R2, R3 and ISP */

  MVFC    ISP, R1
  MOV.L   (REG_R2 * 4)[R1], R2
  MOV.L   (REG_R3 * 4)[R1], R3
  ADD     #(XCPTCONTEXT_SIZE - 8), R1
  MVTC    R1, ISP

  /* Then return zero to indicate a normal function call return */

  MOV #0, R1    /* And return zero */
  RTE
  NOP
  NOP
  .size   _rx_swint_handler,  . - _rx_swint_handler

/****************************************************************************
 * Name: void renesas_fullcontextrestore(uint32_t *regs)
 *
 * Description:
 *   Restore the context of the using the provided register save array.
 *
 * Input Parameters:
 *   R1 = Address of register save array
 *
 * Returned Value:
 *   None
 ***************************************************************************/

  .global _renesas_fullcontextrestore
  .type   _renesas_fullcontextrestore, #function

_renesas_fullcontextrestore:
  INT     #RX_SWINT2_VECTOR
  NOP
  NOP
  RTS
  NOP
  NOP
  .size   _renesas_fullcontextrestore, . - _renesas_fullcontextrestore

_rx_swint2_handler:
  MOV.L   R1, R2

/* Then copy the stack content from the register context array pointed */

  MVFC    ISP, R1     /* stack pointer as destination context info */
  ADD     # - (XCPTCONTEXT_SIZE - 8), R1
  MVTC    R1, ISP     /* ISP = address of base of new context info */
  MOV.L   #(XCPTCONTEXT_SIZE), R3 /* R3 = Number of bytes to transfer */
  SMOVF         /* while(R3 > 0) {*R1++ = *R2++; R3--;} */
  POPREGS
  RTE
  NOP
  NOP
  .size   _rx_swint2_handler, . - _rx_swint2_handler

/****************************************************************************
 * Name: _rx_vecstubs
 *
 * Description:
 *   One entry stub per vector of the relocatable vector table.  The NuttX
 *   IRQ number of an interrupt is its vector number: stub n saves R15,
 *   loads n into R15 and branches to _rx_vecstub_common, which stores n in
 *   _up_num_irq and enters _up_vector with all registers as on entry.
 *   Each stub occupies RX_VECSTUB_SIZE bytes so that the vector table can
 *   point at _rx_vecstubs + n * RX_VECSTUB_SIZE.
 *
 ****************************************************************************/

  .section .text
  .balign RX_VECSTUB_SIZE
  .global _rx_vecstubs
  .type   _rx_vecstubs, #function

_rx_vecstubs:
  .set    vec, 0
  .rept   RX_NVECTORS
  .balign RX_VECSTUB_SIZE
  PUSH.L  R15
  MOV.L   #vec, R15
  BRA.A   _rx_vecstub_common
  .set    vec, vec + 1
  .endr
  .size   _rx_vecstubs, . - _rx_vecstubs

_rx_vecstub_common:
  PUSH.L  R14
  MOV.L   #_up_num_irq, R14
  MOV.L   R15, [R14]
  POP     R14
  POP     R15
  BRA.A   _up_vector  /* Jump to the common vector handling logic */
  NOP
  .size   _rx_vecstub_common, . - _rx_vecstub_common

/****************************************************************************
 * Name: _rx_excstubs
 *
 * Description:
 *   One entry stub per slot of the exception vector table (EXTB).  Stub n
 *   saves the full register context on the interrupt stack, in the same
 *   layout as an interrupt, and calls rx_exception(n, regs), which does
 *   not return.
 *
 ****************************************************************************/

  .section .text
  .balign RX_EXCSTUB_SIZE
  .global _rx_excstubs
  .type   _rx_excstubs, #function

_rx_excstubs:
  .set    slot, 0
  .rept   RX_NEXCEPTIONS
  .balign RX_EXCSTUB_SIZE
  PUSH.L  R15
  MOV.L   #slot, R15
  BRA.A   _rx_excstub_common
  .set    slot, slot + 1
  .endr
  .size   _rx_excstubs, . - _rx_excstubs

_rx_excstub_common:
  PUSH.L  R14
  MOV.L   #_g_rx_exception_slot, R14
  MOV.L   R15, [R14]
  POP     R14
  POP     R15
  PUSHREGS
  MOV.L   #_g_rx_exception_slot, R1
  MOV.L   [R1], R1          /* 1st argument: table slot */
  MVFC    ISP, R2           /* 2nd argument: saved register context */
  BSR.A   _rx_exception
.Lexc_halt:
  BRA     .Lexc_halt
  .size   _rx_excstub_common, . - _rx_excstub_common

  .bss
  .align  2
_g_rx_exception_slot:
  .skip   4

/****************************************************************************
 * Name: g_intstackalloc/g_intstacktop
 ****************************************************************************/

#if CONFIG_ARCH_INTERRUPTSTACK > 3
  .bss
  .align  2
  .global  _g_intstackalloc
  .type   _g_intstackalloc, object
  .global  _g_intstacktop
  .type   _g_intstacktop, object
_g_intstackalloc:
  .skip   (CONFIG_ARCH_INTERRUPTSTACK & ~3)
_g_intstacktop:
  .size   _g_intstacktop, 0
  .size   _g_intstackalloc, (CONFIG_ARCH_INTERRUPTSTACK & ~3)
#endif

/****************************************************************************
 * Name: __int_vector_table
 *
 * Description:
 *   Relocatable interrupt vector table (INTB points here, see rx_head.S).
 *   The two software interrupts used for context switching go to their own
 *   handlers; every other vector goes to its entry stub.
 *
 ****************************************************************************/

  .section .rvectors, "a"
  .balign 4
  .global __int_vector_table
  .type   __int_vector_table, %object

__int_vector_table:
  .set    vec, 0
  .rept   RX_NVECTORS
  .if     vec == RX_SWINT2_VECTOR
  .long   _rx_swint2_handler
  .elseif vec == RX_SWINT_VECTOR
  .long   _rx_swint_handler
  .else
  .long   _rx_vecstubs + (vec * RX_VECSTUB_SIZE)
  .endif
  .set    vec, vec + 1
  .endr
  .size   __int_vector_table, . - __int_vector_table

/****************************************************************************
 * Name: _except_vectors
 *
 * Description:
 *   Exception vector table (EXTB points here, see rx_head.S): every slot
 *   goes to its entry stub.  The reset vector follows it at 0xfffffffc
 *   (rx_exception.c).
 *
 ****************************************************************************/

  .section .exvectors, "a"
  .balign 4
  .global _except_vectors
  .type   _except_vectors, %object

_except_vectors:
  .set    slot, 0
  .rept   RX_NEXCEPTIONS
  .long   _rx_excstubs + (slot * RX_EXCSTUB_SIZE)
  .set    slot, slot + 1
  .endr
  .size   _except_vectors, . - _except_vectors
  .end
