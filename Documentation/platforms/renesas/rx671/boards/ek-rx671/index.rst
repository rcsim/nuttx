================
Renesas EK-RX671
================

.. tags:: arch:renesas, chip:rx671, vendor:renesas

.. figure:: ek-rx671.jpg
   :scale: 50 %
   :align: center
   :alt: Renesas EK-RX671 board

The EK-RX671 is an evaluation kit from Renesas for the RX671 MCU group,
featuring an R5F5671EHDFB microcontroller (RXv3 core at 120 MHz, 2 MB code
flash, 384 KB RAM, 144-pin LFQFP).  The board includes an on-board E2
emulator (E2 OB) for flashing and debugging, and an FT234XD USB serial
converter.

Features
========

* R5F5671EHDFB microcontroller
* 24 MHz crystal and 32.768 kHz sub-clock crystal
* Three user LEDs (blue, green, red) and two user switches
* On-board E2 emulator (FINE interface) on USB DEBUG1 (J25)
* USB serial converter (FT234XD) on USB SERIAL (J27)
* microSD card slot, external SDRAM and QSPI flash (only one of the three
  at a time), audio interface, USB full speed host and function
* Arduino Uno R3, mikroBUS, two Pmod, two Grove and a Qwiic connector

NuttX supports the console, the LEDs and the user switches.  The other
on-board devices and the expansion connectors are not supported yet.

Buttons and LEDs
================

==========  ======  ==================================================
Name        Pin     Use
==========  ======  ==================================================
LED1 blue   P56     OS state (CONFIG_ARCH_LEDS), active high
LED2 green  P82     OS state (CONFIG_ARCH_LEDS), active high
LED3 red    P25     OS state (CONFIG_ARCH_LEDS), active high
S1          PC3     User switch (IRQ11), active low, external pull-up
S2          PC5     User switch (IRQ5), active low, external pull-up
==========  ======  ==================================================

With ``CONFIG_ARCH_LEDS``, LED1 turns on at boot, LED2 when the first task
has been created, and LED3 flashes on a panic.

The switches are available as ``/dev/buttons`` (``CONFIG_INPUT_BUTTONS_LOWER``),
with interrupts on both edges; the ``buttons`` example in the ``nsh``
configuration reports the presses and releases.

Serial Console
==============

The console is SCI6 on P00 (TXD6) and P01 (RXD6), connected to the FT234XD
USB serial converter (USB SERIAL connector J27) in the factory setting of
the copper jumpers, at 115200 8N1.  On a Linux host it shows up as
``/dev/ttyUSB0``.

Pin Mapping
===========

=======  ==========  ==================================
Pin      Signal      Notes
=======  ==========  ==================================
P00      TXD6        Serial console TX
P01      RXD6        Serial console RX
P56      GPIO        LED1 (blue)
P82      GPIO        LED2 (green)
P25      GPIO        LED3 (red)
PC3      IRQ11       S1
PC5      IRQ5        S2
=======  ==========  ==================================

Power Supply
============

The board runs from +5 V on any of its USB connectors (USB DEBUG1 J25,
USB SERIAL J27, USB FULL SPEED J29) or from an external supply on TP5/TP6.
Connecting J25 for flashing and J27 for the console powers the board from
both, which the board allows.

Installation
============

The toolchain is described on the :doc:`RX671 page <../../index>`.  Flashing
uses ``e2-server-gdb`` and the ``rx-elf-gdb`` 16.2 that e2 studio installs
(e2 studio must have run one debug session on the board, so that its debug
components are unpacked).  ``e2-server-gdb`` is proprietary Renesas
software that comes only with e2 studio; it is not part of NuttX.

Building NuttX
==============

.. code:: console

   $ ./tools/configure.sh ek-rx671:nsh
   $ make -j

The build writes ``nuttx.srec``, which is the image to flash.

With CMake:

.. code:: console

   $ cmake -B build -DBOARD_CONFIG=ek-rx671:nsh -GNinja
   $ cmake --build build

Flashing
========

The on-board E2 emulator needs S4-2 OFF (debug on-board, the factory
setting).  Connect USB DEBUG1 (J25) and run:

.. code:: console

   $ ./boards/renesas/rx671/ek-rx671/tools/flash.sh

The script flashes ``nuttx.srec``, starts the CPU and keeps the debug
session open until Ctrl-C: with S4-2 OFF the E2 OB lets the RX671 run only
while a debug session is open.  ``flash.sh -n`` only flashes; then set S4-2
ON and press S3 (reset) to run the board stand-alone.

The script does not write the option-setting memory (OFS) unless ``-o`` is
given: that area is rated for 1000 program cycles, and NuttX keeps its
factory values.

Configurations
==============

.. code:: console

   $ ./tools/configure.sh ek-rx671:<config-name>

nsh
---

NuttShell on SCI6 at 115200 baud through the USB serial converter (J27).
The LEDs show the OS state, and the switches are available as
``/dev/buttons`` with the ``buttons`` example.

ostest
------

``nsh`` with :doc:`ostest </applications/testing/ostest/index>`.
