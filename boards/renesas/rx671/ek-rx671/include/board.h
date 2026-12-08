/****************************************************************************
 * boards/renesas/rx671/ek-rx671/include/board.h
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

#ifndef __BOARDS_RENESAS_RX671_EK_RX671_INCLUDE_BOARD_H
#define __BOARDS_RENESAS_RX671_EK_RX671_INCLUDE_BOARD_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Clocking *****************************************************************/

/* 24 MHz crystal (X1) on EXTAL/XTAL.  PLL: 24 MHz / 1 x 10 = 240 MHz.
 *
 *   ICLK  = 240 / 2 = 120 MHz  (max 120)
 *   PCLKA = 240 / 2 = 120 MHz  (max 120)
 *   PCLKB = 240 / 4 =  60 MHz  (max 60, SCI and CMT clock)
 *   PCLKC = 240 / 4 =  60 MHz
 *   PCLKD = 240 / 4 =  60 MHz  (max 60)
 *   BCLK  = 240 / 4 =  60 MHz
 *   FCLK  = 240 / 4 =  60 MHz  (max 60)
 *   UCLK  = 240 / 5 =  48 MHz  (USB)
 */

#define RX671_MAINOSC_FREQUENCY  24000000
#define RX671_MOSCWTCR_VALUE     0x53     /* Main OSC stabilization wait */

#define RX671_PLL_IDIV           1        /* PLL input divider */
#define RX671_PLL_MUL2           20       /* PLL multiplier x 2 (x10.0) */
#define RX671_PLL_FREQUENCY      (RX671_MAINOSC_FREQUENCY / RX671_PLL_IDIV * \
                                  RX671_PLL_MUL2 / 2)

#define RX671_ICK_DIV            2
#define RX671_PCKA_DIV           2
#define RX671_PCKB_DIV           4
#define RX671_PCKC_DIV           4
#define RX671_PCKD_DIV           4
#define RX671_BCK_DIV            4
#define RX671_FCK_DIV            4
#define RX671_UCK_DIV            5

#define RX671_ICLK_FREQUENCY     (RX671_PLL_FREQUENCY / RX671_ICK_DIV)
#define RX671_PCLKA_FREQUENCY    (RX671_PLL_FREQUENCY / RX671_PCKA_DIV)
#define RX671_PCLKB_FREQUENCY    (RX671_PLL_FREQUENCY / RX671_PCKB_DIV)
#define RX671_PCLKC_FREQUENCY    (RX671_PLL_FREQUENCY / RX671_PCKC_DIV)
#define RX671_PCLKD_FREQUENCY    (RX671_PLL_FREQUENCY / RX671_PCKD_DIV)
#define RX671_BCLK_FREQUENCY     (RX671_PLL_FREQUENCY / RX671_BCK_DIV)
#define RX671_FCLK_FREQUENCY     (RX671_PLL_FREQUENCY / RX671_FCK_DIV)
#define RX671_UCLK_FREQUENCY     (RX671_PLL_FREQUENCY / RX671_UCK_DIV)

/* LEDs *********************************************************************/

/* Three user LEDs, active high (port -> resistor -> LED -> GND):
 *
 *   LED1 blue   P56
 *   LED2 green  P82
 *   LED3 red    P25
 */

#define BOARD_LED1               0
#define BOARD_LED2               1
#define BOARD_LED3               2
#define BOARD_NLEDS              3

/* Buttons ******************************************************************/

/* Two user switches to GND with 10 kOhm pull-ups (active low):
 *
 *   S1  PC3  IRQ11
 *   S2  PC5  IRQ5
 */

#define BUTTON_S1                0
#define BUTTON_S2                1
#define NUM_BUTTONS              2

#define BUTTON_S1_BIT            (1 << BUTTON_S1)
#define BUTTON_S2_BIT            (1 << BUTTON_S2)

/* With CONFIG_ARCH_LEDS the LEDs show the OS state:
 *
 *   SYMBOL              Value   LED1 blue  LED2 green  LED3 red
 *   ------------------  -----   ---------  ----------  --------
 *   LED_STARTED           0     ON         OFF         OFF
 *   LED_HEAPALLOCATE      0     ON         OFF         OFF
 *   LED_IRQSENABLED       0     ON         OFF         OFF
 *   LED_STACKCREATED      1     ON         ON          OFF
 *   LED_INIRQ             2     no change
 *   LED_SIGNAL            2     no change
 *   LED_ASSERTION         2     no change
 *   LED_PANIC             3     ON         ON          flashing
 */

#define LED_STARTED              0
#define LED_HEAPALLOCATE         0
#define LED_IRQSENABLED          0
#define LED_STACKCREATED         1
#define LED_INIRQ                2
#define LED_SIGNAL               2
#define LED_ASSERTION            2
#define LED_PANIC                3

#endif /* __BOARDS_RENESAS_RX671_EK_RX671_INCLUDE_BOARD_H */
