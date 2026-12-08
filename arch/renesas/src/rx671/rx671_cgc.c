/****************************************************************************
 * arch/renesas/src/rx671/rx671_cgc.c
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

#include <arch/board/board.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_system.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* The board (board.h) provides the clock tree:
 *
 *   RX671_MAINOSC_FREQUENCY  main crystal (Hz)
 *   RX671_MOSCWTCR_VALUE     main oscillator stabilization wait
 *   RX671_PLL_IDIV           PLL input divider (1, 2 or 3)
 *   RX671_PLL_MUL2           PLL multiplier times 2 (20 = x10.0)
 *   RX671_xCK_DIV            ICLK, PCLKA-D, BCLK, FCLK dividers (1-64)
 *   RX671_UCK_DIV            UCLK divider (2-5)
 *   RX671_xCLK_FREQUENCY     resulting frequencies
 */

#if !defined(RX671_MAINOSC_FREQUENCY) || !defined(RX671_PLL_MUL2) || \
    !defined(RX671_ICLK_FREQUENCY)
#  error "board.h must define the RX671 clock tree"
#endif

/* Limits from the RX671 User's Manual, section 9 */

#if RX671_ICLK_FREQUENCY > 120000000 || RX671_PCLKA_FREQUENCY > 120000000
#  error "ICLK and PCLKA must not exceed 120 MHz"
#endif

#if RX671_PCLKB_FREQUENCY > 60000000 || RX671_PCLKD_FREQUENCY > 60000000 || \
    RX671_FCLK_FREQUENCY > 60000000
#  error "PCLKB, PCLKD and FCLK must not exceed 60 MHz"
#endif

/* SCKCR divider code: 0 = /1, 1 = /2, 2 = /4 ... 6 = /64 */

#define DIVCODE(d) ((d) == 1 ? 0 : (d) == 2 ? 1 : (d) == 4 ? 2 : \
                    (d) == 8 ? 3 : (d) == 16 ? 4 : (d) == 32 ? 5 : 6)

#define DIVVALID(d) ((d) == 1 || (d) == 2 || (d) == 4 || (d) == 8 || \
                     (d) == 16 || (d) == 32 || (d) == 64)

#if !DIVVALID(RX671_FCK_DIV) || !DIVVALID(RX671_ICK_DIV) || \
    !DIVVALID(RX671_BCK_DIV) || !DIVVALID(RX671_PCKA_DIV) || \
    !DIVVALID(RX671_PCKB_DIV) || !DIVVALID(RX671_PCKC_DIV) || \
    !DIVVALID(RX671_PCKD_DIV)
#  error "SCKCR dividers must be 1, 2, 4, 8, 16, 32 or 64"
#endif

#define SCKCR_VALUE \
  ((DIVCODE(RX671_FCK_DIV)  << RX671_SCKCR_FCK_SHIFT)  | \
   (DIVCODE(RX671_ICK_DIV)  << RX671_SCKCR_ICK_SHIFT)  | \
   RX671_SCKCR_PSTOP1 | RX671_SCKCR_PSTOP0 | \
   (DIVCODE(RX671_BCK_DIV)  << RX671_SCKCR_BCK_SHIFT)  | \
   (DIVCODE(RX671_PCKA_DIV) << RX671_SCKCR_PCKA_SHIFT) | \
   (DIVCODE(RX671_PCKB_DIV) << RX671_SCKCR_PCKB_SHIFT) | \
   (DIVCODE(RX671_PCKC_DIV) << RX671_SCKCR_PCKC_SHIFT) | \
   (DIVCODE(RX671_PCKD_DIV) << RX671_SCKCR_PCKD_SHIFT))

#define SCKCR2_VALUE \
  (((RX671_UCK_DIV - 1) << RX671_SCKCR2_UCK_SHIFT) | RX671_SCKCR2_RESERVED)

#define PLLCR_VALUE \
  (((RX671_PLL_IDIV - 1) << RX671_PLLCR_PLIDIV_SHIFT) | \
   ((RX671_PLL_MUL2 - 1) << RX671_PLLCR_STC_SHIFT))

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_subclock_stop
 *
 * Description:
 *   Stop the sub-clock oscillator, which runs after a cold start.  The
 *   port does not use it (no RTC yet).  TN-RX*-A0257A: with a standard-CL
 *   crystal, stopping the sub-clock later than about 2 s after reset can
 *   hang the CPU, so this runs first thing at boot.  RCR4 is not touched
 *   (TN-RX*-A0281A).
 *
 ****************************************************************************/

static void rx671_subclock_stop(void)
{
  /* User's Manual Figure 9.17: RTCEN = 0 and confirm, SOSTP = 1 and
   * confirm, then wait until the oscillator has stopped.
   */

  putreg8(getreg8(RX671_RTC_RCR3) & ~RX671_RTC_RCR3_RTCEN, RX671_RTC_RCR3);
  while ((getreg8(RX671_RTC_RCR3) & RX671_RTC_RCR3_RTCEN) != 0)
    {
    }

  putreg8(RX671_SOSCCR_SOSTP, RX671_SOSCCR);
  while ((getreg8(RX671_SOSCCR) & RX671_SOSCCR_SOSTP) == 0)
    {
    }

  while ((getreg8(RX671_OSCOVFSR) & RX671_OSCOVFSR_SOOVF) != 0)
    {
    }
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_cgc_initialize
 ****************************************************************************/

void rx671_cgc_initialize(void)
{
  rx671_subclock_stop();

  /* Main oscillator: crystal resonator, drive for 20-24 MHz */

  putreg8(getreg8(RX671_MOFCR) & ~(RX671_MOFCR_MOFXIN |
                                   RX671_MOFCR_MODRV2_MASK |
                                   RX671_MOFCR_MOSEL), RX671_MOFCR);
  putreg8(RX671_MOSCWTCR_VALUE, RX671_MOSCWTCR);
  putreg8(0, RX671_MOSCCR);
  while ((getreg8(RX671_OSCOVFSR) & RX671_OSCOVFSR_MOOVF) == 0)
    {
    }

  /* PLL from the main oscillator */

  putreg16(PLLCR_VALUE, RX671_PLLCR);
  putreg8(0, RX671_PLLCR2);
  while ((getreg8(RX671_OSCOVFSR) & RX671_OSCOVFSR_PLOVF) == 0)
    {
    }

  /* Code flash wait cycles before ICLK goes up (section 9, ROMWT) */

#if RX671_ICLK_FREQUENCY > 60000000
  putreg8(RX671_ROMWT_1WAIT, RX671_ROMWT);
#else
  putreg8(RX671_ROMWT_0WAIT, RX671_ROMWT);
#endif
  getreg8(RX671_ROMWT);

  /* Dividers, then switch the system clock to the PLL.  Each write is
   * read back so that it completes before the next one.
   */

  putreg32(SCKCR_VALUE, RX671_SCKCR);
  getreg32(RX671_SCKCR);
  putreg16(SCKCR2_VALUE, RX671_SCKCR2);
  getreg16(RX671_SCKCR2);
  putreg16(RX671_SCKCR3_CKSEL_PLL, RX671_SCKCR3);
  getreg16(RX671_SCKCR3);

  /* ROM cache on */

  putreg16(RX671_ROMCIV_INVALIDATE, RX671_ROMCIV);
  putreg16(RX671_ROMCE_ENABLE, RX671_ROMCE);
}
