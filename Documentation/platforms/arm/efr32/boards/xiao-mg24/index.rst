======================
Seeed Studio XIAO MG24
======================

.. tags:: chip:efr32, arch:arm, vendor:silabs

.. figure:: xiao-mg24.jpg
   :scale: 50 %
   :align: center
   :alt: Seeed Studio XIAO MG24

   Seeed Studio XIAO MG24

The Seeed Studio XIAO MG24 is a thumb-sized (21 x 17.8 mm) board with an
EFR32MG24B220F1536IM48 wireless SoC (Cortex-M33, 1536 KB flash, 256 KB RAM).
An on-board SAMD11 runs a CMSIS-DAP debugger and a USB serial port on the
USB Type-C connector.

Features
========

* EFR32MG24B220F1536IM48 SoC, +19.5 dBm 2.4 GHz radio with a ceramic
  antenna and a U.FL connector selected by an RF switch
* 39 MHz HFXO crystal and 32.768 kHz LFXO crystal
* One user LED, a charge LED and a reset button
* SAMD11 CMSIS-DAP debugger with a USB serial port
* 4 MB SPI NOR flash (P25Q32SH)
* Lithium battery charger
* XIAO headers D0-D10, plus D11-D18 on extra pads

The XIAO MG24 Sense adds an LSM6DS3TR-C IMU and an analog microphone.

NuttX does not support the radio, the SPI flash, the battery voltage input
or the Sense sensors yet.

LEDs
====

==========  ======  ===================================
Name        Pin     Use
==========  ======  ===================================
LED0        PA7     OS state (CONFIG_ARCH_LEDS) or user LED, active low
==========  ======  ===================================

With ``CONFIG_ARCH_LEDS``, LED0 turns on when the idle stack has been
created and blinks on a panic. Otherwise it is a user LED
(``/dev/userleds`` with ``CONFIG_USERLED``). The red charge LED is driven
by the charger and is not connected to a GPIO.

The board has no user button.

Serial Console
==============

The console is USART0 on PA8 (TX) and PA9 (RX), connected to the USB
serial port of the SAMD11, at 115200 8N1. It is enabled with
``CONFIG_EFR32_USART0`` and ``CONFIG_USART0_SERIAL_CONSOLE``.

Pin Mapping
===========

=======  ==========  ==================================
Pin      Signal      Notes
=======  ==========  ==================================
PA1      SWCLK       SAMD11 debugger
PA2      SWDIO       SAMD11 debugger
PA3      D8          SPI flash SCK
PA4      D9          SPI flash MISO
PA5      D10         SPI flash MOSI
PA6      FLASH_CS    SPI flash chip select
PA7      LED0
PA8      USART0_TX   Serial console (D12)
PA9      USART0_RX   Serial console (D11)
PB4      RF_SW       RF switch select
PB5      RF_SW_PW    RF switch power
PC0-PC7  D0-D7       Headers
PD3      VBAT_CTL    Battery voltage divider enable
PD4      VBAT_ADC    Battery voltage
=======  ==========  ==================================

Power Supply
============

The board is powered from the USB Type-C connector or from a 3.7 V lithium
battery on the battery pads, which the on-board charger charges from
USB.

Installation
============

The build needs the ``arm-none-eabi`` GNU toolchain. Flashing uses
`pyOCD <https://pyocd.io/>`_ through the SAMD11 CMSIS-DAP debugger, with
the Silicon Labs EFR32MG24 device family pack:

.. code:: console

   $ pip install pyocd
   $ pyocd pack install EFR32MG24

Building NuttX
==============

.. code:: console

   $ ./tools/configure.sh xiao-mg24:nsh
   $ make -j

The board defconfigs set ``CONFIG_EFR32_HFXO_CTUNE`` to 95 for the HFXO
crystal of this board. It is used when the user data page holds no factory
value.

Flashing
========

.. code:: console

   $ pyocd flash -t efr32mg24b220f1536im48 -O adi.v5.max_invalid_ap_count=0 nuttx.hex

A full erase, for example to remove the factory firmware, is:

.. code:: console

   $ pyocd erase -t efr32mg24b220f1536im48 -O adi.v5.max_invalid_ap_count=0 --chip

An OpenOCD build with the ``efm32s2`` flash driver, such as the one shipped
with the Silicon Labs Arduino core, also works through the same debugger
(``interface/cmsis-dap.cfg`` and ``target/efm32s2_g23.cfg``).

Configurations
==============

.. code:: console

   $ ./tools/configure.sh xiao-mg24:<config-name>

nsh
---

NuttShell on USART0 at 115200 baud through the USB serial port of the
SAMD11, with ``/dev/userleds``.

ostest
------

``nsh`` with :doc:`ostest </applications/testing/ostest/index>`.
