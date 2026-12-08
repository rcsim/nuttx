/****************************************************************************
 * boards/renesas/rx671/ek-rx671/src/rx671_autoleds.c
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

#include <nuttx/board.h>
#include <arch/board/board.h>

#include "rx671.h"
#include "ek-rx671.h"

#ifdef CONFIG_ARCH_LEDS

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: rx671_autoled_initialize
 ****************************************************************************/

void rx671_autoled_initialize(void)
{
  rx671_gpio_output(LED1_PORT, LED1_PIN, false);
  rx671_gpio_output(LED2_PORT, LED2_PIN, false);
  rx671_gpio_output(LED3_PORT, LED3_PIN, false);
}

/****************************************************************************
 * Name: board_autoled_on
 ****************************************************************************/

void board_autoled_on(int led)
{
  switch (led)
    {
      case LED_STARTED:
        rx671_gpio_write(LED1_PORT, LED1_PIN, true);
        break;

      case LED_STACKCREATED:
        rx671_gpio_write(LED1_PORT, LED1_PIN, true);
        rx671_gpio_write(LED2_PORT, LED2_PIN, true);
        break;

      case LED_PANIC:
        rx671_gpio_write(LED3_PORT, LED3_PIN, true);
        break;

      default:
        break;
    }
}

/****************************************************************************
 * Name: board_autoled_off
 ****************************************************************************/

void board_autoled_off(int led)
{
  if (led == LED_PANIC)
    {
      rx671_gpio_write(LED3_PORT, LED3_PIN, false);
    }
}

#endif /* CONFIG_ARCH_LEDS */
