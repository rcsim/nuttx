/****************************************************************************
 * arch/renesas/src/rx671/rx671_lowputc.c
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

#include <nuttx/arch.h>
#include <arch/board/board.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_sci.h"
#include "hardware/rx671_system.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#if defined(CONFIG_SCI6_SERIAL_CONSOLE) && defined(CONFIG_RX671_SCI6)
#  define HAVE_CONSOLE    1
#  define CONSOLE_SCI     6
#  define CONSOLE_BAUD    CONFIG_SCI6_BAUD
#  define CONSOLE_BITS    CONFIG_SCI6_BITS
#  define CONSOLE_PARITY  CONFIG_SCI6_PARITY
#  define CONSOLE_2STOP   CONFIG_SCI6_2STOP
#  define CONSOLE_BASE    RX671_SCI_BASE(CONSOLE_SCI)
#endif

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_sci_configure
 ****************************************************************************/

void rx671_sci_configure(int sci, uint32_t baud, int bits, int parity,
                         bool stop2)
{
  uint32_t base = RX671_SCI_BASE(sci);
  uint8_t smr = 0;
  uint32_t brr;
  volatile int i;

  /* Release the SCI from module stop */

  putreg16(RX671_PRCR_KEY | RX671_PRCR_PRC1, RX671_PRCR);
  putreg32(getreg32(RX671_MSTPCRB) & ~RX671_MSTPCRB_SCI(sci),
           RX671_MSTPCRB);
  putreg16(RX671_PRCR_KEY, RX671_PRCR);

  /* Transmitter, receiver and interrupts off, on-chip baud clock */

  putreg8(0, base + RX671_SCI_SCR_OFFSET);

  if (bits == 7)
    {
      smr |= RX671_SCI_SMR_CHR;
    }

  if (parity == 1)
    {
      smr |= RX671_SCI_SMR_PE | RX671_SCI_SMR_PM;
    }
  else if (parity == 2)
    {
      smr |= RX671_SCI_SMR_PE;
    }

  if (stop2)
    {
      smr |= RX671_SCI_SMR_STOP;
    }

  putreg8(smr, base + RX671_SCI_SMR_OFFSET);

  /* 8 base clocks per bit (ABCS = BGDM = 1, SMR.CKS = 0):
   * BRR = PCLKB / (8 * baud) - 1, rounded.  115200 baud from 60 MHz gives
   * BRR = 64 (+0.16 %).
   */

  putreg8(RX671_SCI_SEMR_ABCS | RX671_SCI_SEMR_BGDM,
          base + RX671_SCI_SEMR_OFFSET);
  brr = (RX671_PCLKB_FREQUENCY + 4 * baud) / (8 * baud) - 1;
  putreg8(brr > 255 ? 255 : brr, base + RX671_SCI_BRR_OFFSET);

  /* Wait at least one bit period before enabling TE/RE (section 35) */

  for (i = 0; i < RX671_ICLK_FREQUENCY / 9600; i++)
    {
    }

  putreg8(RX671_SCI_SCR_TE | RX671_SCI_SCR_RE, base + RX671_SCI_SCR_OFFSET);
}

/****************************************************************************
 * Name: renesas_lowputc
 *
 * Description:
 *   Output one character on the console with interrupts off (boot and
 *   panic output).
 *
 ****************************************************************************/

void renesas_lowputc(char ch)
{
#ifdef HAVE_CONSOLE
  while ((getreg8(CONSOLE_BASE + RX671_SCI_SSR_OFFSET) &
          RX671_SCI_SSR_TDRE) == 0)
    {
    }

  putreg8(ch, CONSOLE_BASE + RX671_SCI_TDR_OFFSET);
#endif
}

/****************************************************************************
 * Name: up_lowsetup
 *
 * Description:
 *   Called from rx_head.S: set up the console SCI so that boot messages
 *   can be printed before the serial driver starts.
 *
 ****************************************************************************/

void up_lowsetup(void)
{
#if defined(HAVE_CONSOLE) && !defined(CONFIG_SUPPRESS_SCI_CONFIG)
  rx671_sci_configure(CONSOLE_SCI, CONSOLE_BAUD, CONSOLE_BITS,
                      CONSOLE_PARITY, CONSOLE_2STOP != 0);
#endif
}
