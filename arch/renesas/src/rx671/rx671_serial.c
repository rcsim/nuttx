/****************************************************************************
 * arch/renesas/src/rx671/rx671_serial.c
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
#include <errno.h>
#include <debug.h>

#include <nuttx/irq.h>
#include <nuttx/arch.h>
#include <nuttx/serial/serial.h>

#include "renesas_internal.h"
#include "rx671.h"
#include "hardware/rx671_sci.h"

#ifdef USE_SERIALDRIVER

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#if defined(CONFIG_SCI6_SERIAL_CONSOLE) && defined(CONFIG_RX671_SCI6)
#  define HAVE_CONSOLE 1
#  define CONSOLE_DEV  g_sci6port
#endif

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct rx671_sci_s
{
  uint32_t base;      /* SCI register base */
  uint32_t baud;      /* Configured baud */
  uint16_t rxirq;     /* RXI vector */
  uint16_t txirq;     /* TXI vector */
  uint16_t eriirq;    /* ERI source of group BL0 */
  uint8_t  sci;       /* SCI number */
  uint8_t  bits;      /* 7 or 8 */
  uint8_t  parity;    /* 0 none, 1 odd, 2 even */
  bool     stop2;     /* Two stop bits */
};

/****************************************************************************
 * Private Function Prototypes
 ****************************************************************************/

static int  rx671_setup(struct uart_dev_s *dev);
static void rx671_shutdown(struct uart_dev_s *dev);
static int  rx671_attach(struct uart_dev_s *dev);
static void rx671_detach(struct uart_dev_s *dev);
static int  rx671_ioctl(struct file *filep, int cmd, unsigned long arg);
static int  rx671_receive(struct uart_dev_s *dev, unsigned int *status);
static void rx671_rxint(struct uart_dev_s *dev, bool enable);
static bool rx671_rxavailable(struct uart_dev_s *dev);
static void rx671_send(struct uart_dev_s *dev, int ch);
static void rx671_txint(struct uart_dev_s *dev, bool enable);
static bool rx671_txready(struct uart_dev_s *dev);
static bool rx671_txempty(struct uart_dev_s *dev);

/****************************************************************************
 * Private Data
 ****************************************************************************/

static const struct uart_ops_s g_sci_ops =
{
  .setup       = rx671_setup,
  .shutdown    = rx671_shutdown,
  .attach      = rx671_attach,
  .detach      = rx671_detach,
  .ioctl       = rx671_ioctl,
  .receive     = rx671_receive,
  .rxint       = rx671_rxint,
  .rxavailable = rx671_rxavailable,
  .send        = rx671_send,
  .txint       = rx671_txint,
  .txready     = rx671_txready,
  .txempty     = rx671_txempty,
};

#ifdef CONFIG_RX671_SCI6
static char g_sci6rxbuffer[CONFIG_SCI6_RXBUFSIZE];
static char g_sci6txbuffer[CONFIG_SCI6_TXBUFSIZE];

static struct rx671_sci_s g_sci6priv =
{
  .base   = RX671_SCI_BASE(6),
  .baud   = CONFIG_SCI6_BAUD,
  .rxirq  = RX671_RXI6_IRQ,
  .txirq  = RX671_TXI6_IRQ,
  .eriirq = RX671_ERI6_IRQ,
  .sci    = 6,
  .bits   = CONFIG_SCI6_BITS,
  .parity = CONFIG_SCI6_PARITY,
  .stop2  = CONFIG_SCI6_2STOP != 0,
};

static uart_dev_t g_sci6port =
{
  .recv     =
  {
    .size   = CONFIG_SCI6_RXBUFSIZE,
    .buffer = g_sci6rxbuffer,
  },
  .xmit     =
  {
    .size   = CONFIG_SCI6_TXBUFSIZE,
    .buffer = g_sci6txbuffer,
  },
  .ops      = &g_sci_ops,
  .priv     = &g_sci6priv,
};
#endif

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline uint8_t rx671_getreg(struct rx671_sci_s *priv, int offset)
{
  return getreg8(priv->base + offset);
}

static inline void rx671_putreg(struct rx671_sci_s *priv, int offset,
                                uint8_t value)
{
  putreg8(value, priv->base + offset);
}

static void rx671_modifyscr(struct rx671_sci_s *priv, uint8_t clearbits,
                            uint8_t setbits)
{
  irqstate_t flags = enter_critical_section();
  uint8_t scr = rx671_getreg(priv, RX671_SCI_SCR_OFFSET);

  rx671_putreg(priv, RX671_SCI_SCR_OFFSET, (scr & ~clearbits) | setbits);
  leave_critical_section(flags);
}

/****************************************************************************
 * Name: rx671_setup
 ****************************************************************************/

static int rx671_setup(struct uart_dev_s *dev)
{
#ifndef CONFIG_SUPPRESS_SCI_CONFIG
  struct rx671_sci_s *priv = dev->priv;

  rx671_sci_configure(priv->sci, priv->baud, priv->bits, priv->parity,
                      priv->stop2);
#endif
  return OK;
}

/****************************************************************************
 * Name: rx671_shutdown
 ****************************************************************************/

static void rx671_shutdown(struct uart_dev_s *dev)
{
  struct rx671_sci_s *priv = dev->priv;

  rx671_putreg(priv, RX671_SCI_SCR_OFFSET, 0);
}

/****************************************************************************
 * Name: rx671_rxinterrupt
 ****************************************************************************/

static int rx671_rxinterrupt(int irq, void *context, void *arg)
{
  uart_recvchars(arg);
  return OK;
}

/****************************************************************************
 * Name: rx671_txinterrupt
 ****************************************************************************/

static int rx671_txinterrupt(int irq, void *context, void *arg)
{
  uart_xmitchars(arg);
  return OK;
}

/****************************************************************************
 * Name: rx671_erinterrupt
 *
 * Description:
 *   Receive error (overrun, framing, parity).  Reception stops until the
 *   error flags are cleared: drop the bad character and clear them.
 *
 ****************************************************************************/

static int rx671_erinterrupt(int irq, void *context, void *arg)
{
  struct uart_dev_s *dev = arg;
  struct rx671_sci_s *priv = dev->priv;
  uint8_t ssr;
  uint8_t errors;

  rx671_getreg(priv, RX671_SCI_RDR_OFFSET);
  ssr    = rx671_getreg(priv, RX671_SCI_SSR_OFFSET);
  errors = ssr & RX671_SCI_SSR_ERRORS;

  /* Write 0 only to the error flags read as 1, and 1 to the other error
   * flags and to TDRE/RDRF, which ignore it (User's Manual 35.2.11).
   * Read SSR back so that the level request is gone before returning.
   */

  rx671_putreg(priv, RX671_SCI_SSR_OFFSET,
               (ssr | RX671_SCI_SSR_ERRORS | RX671_SCI_SSR_RDRF |
                RX671_SCI_SSR_TDRE) & ~errors);
  rx671_getreg(priv, RX671_SCI_SSR_OFFSET);
  return OK;
}

/****************************************************************************
 * Name: rx671_attach
 ****************************************************************************/

static int rx671_attach(struct uart_dev_s *dev)
{
  struct rx671_sci_s *priv = dev->priv;
  int ret;

  ret = irq_attach(priv->rxirq, rx671_rxinterrupt, dev);
  if (ret == OK)
    {
      ret = irq_attach(priv->txirq, rx671_txinterrupt, dev);
    }

  if (ret == OK)
    {
      ret = irq_attach(priv->eriirq, rx671_erinterrupt, dev);
    }

  if (ret != OK)
    {
      irq_detach(priv->rxirq);
      irq_detach(priv->txirq);
      return ret;
    }

  /* The SCR enable bits gate the requests; the ICU lines stay enabled */

  up_enable_irq(priv->rxirq);
  up_enable_irq(priv->txirq);
  up_enable_irq(priv->eriirq);
  return OK;
}

/****************************************************************************
 * Name: rx671_detach
 ****************************************************************************/

static void rx671_detach(struct uart_dev_s *dev)
{
  struct rx671_sci_s *priv = dev->priv;

  rx671_modifyscr(priv, RX671_SCI_SCR_RIE | RX671_SCI_SCR_TIE, 0);
  up_disable_irq(priv->rxirq);
  up_disable_irq(priv->txirq);
  up_disable_irq(priv->eriirq);
  irq_detach(priv->rxirq);
  irq_detach(priv->txirq);
  irq_detach(priv->eriirq);
}

/****************************************************************************
 * Name: rx671_ioctl
 ****************************************************************************/

static int rx671_ioctl(struct file *filep, int cmd, unsigned long arg)
{
  return -ENOTTY;
}

/****************************************************************************
 * Name: rx671_receive
 ****************************************************************************/

static int rx671_receive(struct uart_dev_s *dev, unsigned int *status)
{
  struct rx671_sci_s *priv = dev->priv;

  *status = rx671_getreg(priv, RX671_SCI_SSR_OFFSET);
  return rx671_getreg(priv, RX671_SCI_RDR_OFFSET);
}

/****************************************************************************
 * Name: rx671_rxint
 *
 * Description:
 *   RIE enables both RXI and ERI requests.
 *
 ****************************************************************************/

static void rx671_rxint(struct uart_dev_s *dev, bool enable)
{
  if (enable)
    {
#ifndef CONFIG_SUPPRESS_SERIAL_INTS
      rx671_modifyscr(dev->priv, 0, RX671_SCI_SCR_RIE);
#endif
    }
  else
    {
      rx671_modifyscr(dev->priv, RX671_SCI_SCR_RIE, 0);
    }
}

/****************************************************************************
 * Name: rx671_rxavailable
 ****************************************************************************/

static bool rx671_rxavailable(struct uart_dev_s *dev)
{
  return (rx671_getreg(dev->priv, RX671_SCI_SSR_OFFSET) &
          RX671_SCI_SSR_RDRF) != 0;
}

/****************************************************************************
 * Name: rx671_send
 ****************************************************************************/

static void rx671_send(struct uart_dev_s *dev, int ch)
{
  rx671_putreg(dev->priv, RX671_SCI_TDR_OFFSET, (uint8_t)ch);
}

/****************************************************************************
 * Name: rx671_txint
 *
 * Description:
 *   The SCI requests TXI when a character moves from TDR to the shift
 *   register, not when TIE is set with TDR already empty: start the
 *   transfer here so that the following TXI requests carry it on.
 *
 ****************************************************************************/

static void rx671_txint(struct uart_dev_s *dev, bool enable)
{
  irqstate_t flags;

  if (enable)
    {
#ifndef CONFIG_SUPPRESS_SERIAL_INTS
      flags = enter_critical_section();
      rx671_modifyscr(dev->priv, 0, RX671_SCI_SCR_TIE);
      if (rx671_txready(dev))
        {
          uart_xmitchars(dev);
        }

      leave_critical_section(flags);
#endif
    }
  else
    {
      rx671_modifyscr(dev->priv, RX671_SCI_SCR_TIE, 0);
    }
}

/****************************************************************************
 * Name: rx671_txready
 ****************************************************************************/

static bool rx671_txready(struct uart_dev_s *dev)
{
  return (rx671_getreg(dev->priv, RX671_SCI_SSR_OFFSET) &
          RX671_SCI_SSR_TDRE) != 0;
}

/****************************************************************************
 * Name: rx671_txempty
 ****************************************************************************/

static bool rx671_txempty(struct uart_dev_s *dev)
{
  return (rx671_getreg(dev->priv, RX671_SCI_SSR_OFFSET) &
          RX671_SCI_SSR_TEND) != 0;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: renesas_earlyconsoleinit
 *
 * Description:
 *   Called from rx_head.S before nx_start(): mark the console port.  The
 *   SCI itself was set up by up_lowsetup().
 *
 ****************************************************************************/

void renesas_earlyconsoleinit(void)
{
#ifdef HAVE_CONSOLE
  CONSOLE_DEV.isconsole = true;
#endif
}

/****************************************************************************
 * Name: renesas_serialinit
 *
 * Description:
 *   Register the console and the serial ports.
 *
 ****************************************************************************/

void renesas_serialinit(void)
{
#ifdef HAVE_CONSOLE
  uart_register("/dev/console", &CONSOLE_DEV);
#endif

#ifdef CONFIG_RX671_SCI6
  uart_register("/dev/ttyS0", &g_sci6port);
#endif
}

/****************************************************************************
 * Name: up_putc
 *
 * Description:
 *   Output one character on the console without the serial driver's
 *   buffer.  TIE is left as it is: clearing it would lose the next TXI
 *   request of an ongoing interrupt-driven transfer.
 *
 ****************************************************************************/

void up_putc(int ch)
{
#ifdef HAVE_CONSOLE
  irqstate_t flags = enter_critical_section();

  renesas_lowputc(ch);
  leave_critical_section(flags);
#endif
}

#else /* USE_SERIALDRIVER */

/****************************************************************************
 * Name: up_putc
 ****************************************************************************/

void up_putc(int ch)
{
  renesas_lowputc(ch);
}

#endif /* USE_SERIALDRIVER */
