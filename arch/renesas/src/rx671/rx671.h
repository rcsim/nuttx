/****************************************************************************
 * arch/renesas/src/rx671/rx671.h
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

#ifndef __ARCH_RENESAS_SRC_RX671_RX671_H
#define __ARCH_RENESAS_SRC_RX671_RX671_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#ifndef __ASSEMBLY__
#  include <stdbool.h>
#  include <stdint.h>
#endif

#include "chip.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Priority given to every interrupt that is enabled.  All interrupts use
 * the same level, so an interrupt never preempts another one: the common
 * Renesas interrupt handling (renesas_doirq) does not support nesting.
 */

#define RX671_INTERRUPT_PRIORITY  15

/* Pin interrupt detection modes for rx671_icu_irqconfig() */

#define RX671_IRQ_LOW             0
#define RX671_IRQ_FALLING         1
#define RX671_IRQ_RISING          2
#define RX671_IRQ_BOTHEDGES       3

#ifndef __ASSEMBLY__

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C"
{
#endif

/****************************************************************************
 * Name: up_enable_irq / up_disable_irq
 *
 * Description:
 *   Enable or disable an IRQ at the interrupt controller (rx671_irq.c).
 *   ARCH_RENESAS selects ARCH_NOINTC, so nuttx/arch.h does not declare
 *   them.
 *
 ****************************************************************************/

void up_enable_irq(int irq);
void up_disable_irq(int irq);

/****************************************************************************
 * Name: hardware_setup
 *
 * Description:
 *   Called from rx_head.S right after .data and .bss are initialized, with
 *   interrupts disabled: set up the clocks and the early board pins.
 *
 ****************************************************************************/

void hardware_setup(void);

/****************************************************************************
 * Name: rx671_cgc_initialize
 *
 * Description:
 *   Start the main oscillator and the PLL and switch the system clock to
 *   the PLL, using the clock settings of the board (board.h).  Called from
 *   hardware_setup() with the clock registers unprotected.
 *
 ****************************************************************************/

void rx671_cgc_initialize(void);

/****************************************************************************
 * Name: rx671_boardinitialize
 *
 * Description:
 *   Board hook called from hardware_setup(), after the clocks are set and
 *   before the console is initialized.  It configures the pins the board
 *   uses early: console SCI pins and LEDs.
 *
 ****************************************************************************/

void rx671_boardinitialize(void);

/****************************************************************************
 * Name: rx671_pin_peripheral
 *
 * Description:
 *   Hand a pin to a peripheral: select function 'psel' (PmnPFS.PSEL, see
 *   Table 23.2 of the RX671 User's Manual) and set the pin to peripheral
 *   mode.
 *
 ****************************************************************************/

void rx671_pin_peripheral(int port, int pin, uint8_t psel);

/****************************************************************************
 * Name: rx671_gpio_output / rx671_gpio_input
 *
 * Description:
 *   Configure a pin as general purpose output (with its initial level) or
 *   input (with or without the internal pull-up).
 *
 ****************************************************************************/

void rx671_gpio_output(int port, int pin, bool value);
void rx671_gpio_input(int port, int pin, bool pullup);

/****************************************************************************
 * Name: rx671_gpio_write / rx671_gpio_read
 ****************************************************************************/

void rx671_gpio_write(int port, int pin, bool value);
bool rx671_gpio_read(int port, int pin);

/****************************************************************************
 * Name: rx671_icu_irqconfig
 *
 * Description:
 *   Configure external pin interrupt IRQn (n = 0..15) on pin port/pin:
 *   mark the pin as IRQ input, set the detection mode (RX671_IRQ_*) and
 *   turn on the digital noise filter.  The NuttX IRQ number of IRQn is
 *   RX671_IRQ_PIN(n).
 *
 * Returned Value:
 *   OK on success, -EINVAL if n or mode is out of range.
 *
 ****************************************************************************/

int rx671_icu_irqconfig(int n, int port, int pin, int mode);

/****************************************************************************
 * Name: rx671_sci_configure
 *
 * Description:
 *   Release SCI 'sci' from module stop and set it up for asynchronous
 *   operation: 'bits' 7 or 8, 'parity' 0 none / 1 odd / 2 even, one or two
 *   stop bits.  The transmitter and receiver are enabled, interrupts off.
 *
 ****************************************************************************/

void rx671_sci_configure(int sci, uint32_t baud, int bits, int parity,
                         bool stop2);

#ifdef __cplusplus
}
#endif

#endif /* __ASSEMBLY__ */
#endif /* __ARCH_RENESAS_SRC_RX671_RX671_H */
