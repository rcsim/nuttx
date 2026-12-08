/****************************************************************************
 * boards/renesas/rx671/ek-rx671/src/rx671_buttons.c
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

#include <errno.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/board.h>
#include <nuttx/irq.h>
#include <arch/board/board.h>

#include "rx671.h"
#include "ek-rx671.h"

#ifdef CONFIG_ARCH_BUTTONS

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct rx671_button_s
{
  uint8_t port;
  uint8_t pin;
  uint8_t irq;   /* External pin interrupt IRQn */
};

/****************************************************************************
 * Private Data
 ****************************************************************************/

static const struct rx671_button_s g_buttons[NUM_BUTTONS] =
{
  [BUTTON_S1] =
  {
    BUTTON_S1_PORT, BUTTON_S1_PIN, BUTTON_S1_IRQ
  },
  [BUTTON_S2] =
  {
    BUTTON_S2_PORT, BUTTON_S2_PIN, BUTTON_S2_IRQ
  },
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_button_initialize
 *
 * Description:
 *   Configure the switch pins as inputs.  The board has external pull-ups.
 *
 ****************************************************************************/

uint32_t board_button_initialize(void)
{
  int i;

  for (i = 0; i < NUM_BUTTONS; i++)
    {
      rx671_gpio_input(g_buttons[i].port, g_buttons[i].pin, false);
    }

  return NUM_BUTTONS;
}

/****************************************************************************
 * Name: board_buttons
 *
 * Description:
 *   Return the state of the buttons, one bit per button (1 = pressed).
 *
 ****************************************************************************/

uint32_t board_buttons(void)
{
  uint32_t ret = 0;
  int i;

  for (i = 0; i < NUM_BUTTONS; i++)
    {
      if (!rx671_gpio_read(g_buttons[i].port, g_buttons[i].pin))
        {
          ret |= 1 << i;
        }
    }

  return ret;
}

/****************************************************************************
 * Name: board_button_irq
 *
 * Description:
 *   Attach irqhandler to the interrupt of button id (both edges, so that
 *   presses and releases are seen), or detach it when irqhandler is NULL.
 *
 ****************************************************************************/

#ifdef CONFIG_ARCH_IRQBUTTONS
int board_button_irq(int id, xcpt_t irqhandler, void *arg)
{
  const struct rx671_button_s *button;
  int irq;
  int ret;

  if (id < 0 || id >= NUM_BUTTONS)
    {
      return -EINVAL;
    }

  button = &g_buttons[id];
  irq    = RX671_IRQ_PIN(button->irq);

  if (irqhandler == NULL)
    {
      up_disable_irq(irq);
      irq_detach(irq);
      return OK;
    }

  ret = rx671_icu_irqconfig(button->irq, button->port, button->pin,
                            RX671_IRQ_BOTHEDGES);
  if (ret < 0)
    {
      return ret;
    }

  ret = irq_attach(irq, irqhandler, arg);
  if (ret == OK)
    {
      up_enable_irq(irq);
    }

  return ret;
}
#endif

#endif /* CONFIG_ARCH_BUTTONS */
