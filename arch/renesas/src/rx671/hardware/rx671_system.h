/****************************************************************************
 * arch/renesas/src/rx671/hardware/rx671_system.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SYSTEM_H
#define __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SYSTEM_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "hardware/rx671_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* SYSTEM register addresses (section 9 "Clock Generation Circuit",
 * section 11 "Low Power Consumption", section 13 "Register Write
 * Protection Function")
 */

#define RX671_MSTPCRA         (RX671_SYSTEM_BASE + 0x0010)  /* 32-bit */
#define RX671_MSTPCRB         (RX671_SYSTEM_BASE + 0x0014)  /* 32-bit */
#define RX671_MSTPCRC         (RX671_SYSTEM_BASE + 0x0018)  /* 32-bit */
#define RX671_MSTPCRD         (RX671_SYSTEM_BASE + 0x001c)  /* 32-bit */
#define RX671_SCKCR           (RX671_SYSTEM_BASE + 0x0020)  /* 32-bit */
#define RX671_SCKCR2          (RX671_SYSTEM_BASE + 0x0024)  /* 16-bit */
#define RX671_SCKCR3          (RX671_SYSTEM_BASE + 0x0026)  /* 16-bit */
#define RX671_PLLCR           (RX671_SYSTEM_BASE + 0x0028)  /* 16-bit */
#define RX671_PLLCR2          (RX671_SYSTEM_BASE + 0x002a)  /* 8-bit */
#define RX671_MOSCCR          (RX671_SYSTEM_BASE + 0x0032)  /* 8-bit */
#define RX671_SOSCCR          (RX671_SYSTEM_BASE + 0x0033)  /* 8-bit */
#define RX671_OSCOVFSR        (RX671_SYSTEM_BASE + 0x003c)  /* 8-bit */
#define RX671_MOSCWTCR        (RX671_SYSTEM_BASE + 0x00a2)  /* 8-bit */
#define RX671_PRCR            (RX671_SYSTEM_BASE + 0x03fe)  /* 16-bit */
#define RX671_ROMWT           (RX671_SYSTEM_BASE + 0x101c)  /* 8-bit */
#define RX671_MOFCR           (RX671_SYSTEM_BASE + 0xc293)  /* 8-bit */

/* PRCR: register write protection.  The upper byte is the key. */

#define RX671_PRCR_KEY        0xa500
#define RX671_PRCR_PRC0       (1 << 0)  /* Clock generation registers */
#define RX671_PRCR_PRC1       (1 << 1)  /* Operating modes, low power */
#define RX671_PRCR_PRC3       (1 << 3)  /* LVD registers */

/* Module stop bits (1 = module stopped) */

#define RX671_MSTPCRA_CMT0    (1 << 15)          /* CMT unit 0 (CMT0, CMT1) */
#define RX671_MSTPCRB_SCI(n)  (1 << (31 - (n)))  /* SCI0..SCI7 */

/* SCKCR: internal clock dividers (0 = /1, 1 = /2, 2 = /4, ...) */

#define RX671_SCKCR_PCKD_SHIFT   0
#define RX671_SCKCR_PCKC_SHIFT   4
#define RX671_SCKCR_PCKB_SHIFT   8
#define RX671_SCKCR_PCKA_SHIFT   12
#define RX671_SCKCR_BCK_SHIFT    16
#define RX671_SCKCR_PSTOP0       (1 << 22)  /* SDCLK pin output stopped */
#define RX671_SCKCR_PSTOP1       (1 << 23)  /* BCLK pin output stopped */
#define RX671_SCKCR_ICK_SHIFT    24
#define RX671_SCKCR_FCK_SHIFT    28

/* SCKCR2: USB clock divider */

#define RX671_SCKCR2_UCK_SHIFT   4
#define RX671_SCKCR2_RESERVED    0x0001  /* Write 1 */

/* SCKCR3: system clock source */

#define RX671_SCKCR3_CKSEL_SHIFT 8
#define RX671_SCKCR3_CKSEL_PLL   (4 << RX671_SCKCR3_CKSEL_SHIFT)

/* PLLCR: PLL input divider, source and multiplier */

#define RX671_PLLCR_PLIDIV_SHIFT 0         /* Input divider - 1 */
#define RX671_PLLCR_PLLSRCSEL    (1 << 4)  /* 1 = HOCO, 0 = main OSC */
#define RX671_PLLCR_STC_SHIFT    8         /* Multiplier * 2 - 1 */

/* PLLCR2, MOSCCR, SOSCCR: oscillator stop bits */

#define RX671_PLLCR2_PLLEN       (1 << 0)  /* 1 = PLL stopped */
#define RX671_MOSCCR_MOSTP       (1 << 0)  /* 1 = main OSC stopped */
#define RX671_SOSCCR_SOSTP       (1 << 0)  /* 1 = sub-clock stopped */

/* OSCOVFSR: oscillation stabilization flags */

#define RX671_OSCOVFSR_MOOVF     (1 << 0)  /* Main OSC stable */
#define RX671_OSCOVFSR_SOOVF     (1 << 1)  /* Sub-clock stable */
#define RX671_OSCOVFSR_PLOVF     (1 << 2)  /* PLL stable */

/* MOFCR: main oscillator forced oscillation control.  MOFXIN, MODRV2
 * (drive, 0 for 20-24 MHz) and MOSEL (0 = resonator) are all 0 here.
 */

#define RX671_MOFCR_MOFXIN       (1 << 0)
#define RX671_MOFCR_MODRV2_MASK  (3 << 4)
#define RX671_MOFCR_MOSEL        (1 << 6)

/* ROMWT: code flash wait cycles */

#define RX671_ROMWT_0WAIT        0x00  /* ICLK <= 60 MHz */
#define RX671_ROMWT_1WAIT        0x01  /* 60 MHz < ICLK <= 120 MHz */

/* ROM cache (FLASH block) */

#define RX671_ROMCE              (RX671_FLASH_BASE + 0x0000)  /* 16-bit */
#define RX671_ROMCIV             (RX671_FLASH_BASE + 0x0004)  /* 16-bit */
#define RX671_ROMCE_ENABLE       0x0001
#define RX671_ROMCIV_INVALIDATE  0x0001

/* RTC registers touched at start-up (sub-clock control, TN-RX*-A0257A).
 * RCR4 is deliberately absent: on the RX671 RCR4.RCKSEL may be written
 * only once, by the RTC initialization (TN-RX*-A0281A).
 */

#define RX671_RTC_RCR3           (RX671_RTC_BASE + 0x0026) /* 8-bit */

#define RX671_RTC_RCR3_RTCEN     (1 << 0)  /* Sub-clock oscillator on */

#endif /* __ARCH_RENESAS_SRC_RX671_HARDWARE_RX671_SYSTEM_H */
