/****************************************************************************
 * arch/renesas/src/rx/rx_head.S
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

/***************************************************************************
 * Included Files
 ***************************************************************************/

#include <nuttx/config.h>               /* NuttX configuration settings */
#include <arch/board/board.h>          /* Board-specific settings */
#include <arch/irq.h>                  /* IRQ definitions */
#include "chip.h"                      /* Chip-specific settings */
#include "renesas_internal.h"

/*****************************************************************************
 * Pre-processor Definitions
 *****************************************************************************/

/*****************************************************************************
 * External references
 *****************************************************************************/

/* Called functions */

  .globl  _hardware_setup  /* Chip clocks and board pins */
  .globl  _up_lowsetup     /* Early initialization of UART */
#ifdef USE_EARLYSERIALINIT
  .globl  _renesas_earlyconsoleinit /* Early initialization of console */
#endif
  .globl  _nx_start        /* NuttX entry point */

/* Variables set up by the linker script */

  .globl _data
  .globl _mdata
  .globl _ebss
  .globl _bss
  .globl _edata
  .globl _istack
  .globl _except_vectors
  .globl __int_vector_table

/*****************************************************************************
 * Pre-processor Definitions
 *****************************************************************************/

/* Top of the idle thread stack, right above .bss (which holds the
 * interrupt stack g_intstackalloc), as in g_idle_topstack below.
 */

#define RX_IDLE_STACKTOP (_ebss + CONFIG_IDLETHREAD_STACKSIZE)

/****************************************************************************
 * Code
 ***************************************************************************/

        .section        .text

/****************************************************************************
 * Name: __start
 *
 * Description:
 *   After reset, program execution starts here.
 *
 ***************************************************************************/

  .text
  .align  16
  .globl  __start
  .type    __start, #function

__start:
  /* The stacks NuttX reserves and reports: the idle thread stack above
   * .bss (see g_idle_topstack and up_initial_state()) and the interrupt
   * stack g_intstackalloc.  .bss is cleared below before anything is
   * pushed.
   */

  mvtc #RX_IDLE_STACKTOP, USP
#if CONFIG_ARCH_INTERRUPTSTACK > 3
  mvtc #_g_intstacktop, ISP
#else
  mvtc #_istack, ISP
#endif
#if defined(__RXv2__) || defined(__RXv3__)
  mvtc   #_except_vectors, extb /* setup exception vector (extb) */
#endif
  mvtc    #__int_vector_table, intb /* setup interrupt vector (intb) */
  mvtc    #100h, fpsw               /* setup FPSW */

/* load data section from ROM to RAM */

  mov #_mdata, r2       /* src ROM address of data section in R2 */
  mov #_data, r1        /* dest start RAM address of data section in R1 */
  mov #_edata, r3       /* end RAM address of data section in R3 */
  sub r1, r3            /* size of data section in R3 (R3=R3-R1) */
  smovf                 /* block copy R3 bytes from R2 to R1 */

/* bss initialisation : zero out bss */

  mov #00h, r2      /* load R2 reg with zero */
  mov #_ebss, r3    /* store the end address of bss in R3 */
  mov #_bss, r1     /* store the start address of bss in R1 */
  sub r1, r3        /* size of bss section in R3 (R3=R3-R1) */
  sstr.b

/* call the hardware initialiser */

  bsr.a _hardware_setup
  nop
  mvtc  #30000h, psw        /* Set Ubit & Ibit for PSW */
  mov.l #_up_lowsetup, r15
  jsr   r15                 /* Call up_lowsetup */
  nop
#ifdef USE_EARLYSERIALINIT
  mov.l  #_renesas_earlyconsoleinit, r14
  jsr    r14              /* Call renesas_earlyconsoleinit */
  nop
#endif
  bsr.a  _nx_start
  nop
_exit:
  nop
_loop_here:
  bra   _loop_here
  nop

/****************************************************************************
 * Data
 ***************************************************************************/

  .section .data
  .data
  .align  4

  .global _g_idle_topstack
  .type   _g_idle_topstack, @object

_g_idle_topstack:
  .long   RX_IDLE_STACKTOP
  .size   _g_idle_topstack, . - _g_idle_topstack
  .end

/****************************************************************************
 * EOF
 ***************************************************************************/
