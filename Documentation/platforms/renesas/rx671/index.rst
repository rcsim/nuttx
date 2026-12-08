=============
Renesas RX671
=============

.. tags:: arch:renesas, chip:rx671, vendor:renesas

The RX671 is a Renesas RX microcontroller group with an RXv3 core running at
up to 120 MHz, up to 2 MB of code flash and 384 KB of RAM.

The RX671 code is in ``arch/renesas/src/rx671``.  It uses the RX core code
in ``arch/renesas/src/rx`` and ``arch/renesas/include/rx`` (start-up,
interrupt entry, context switch and signals; ``CONFIG_ARCH_RX_V3``), which
no other RX part uses yet.

Supported MCUs
==============

============  =======  ===========================================
MCU           Support  Notes
============  =======  ===========================================
R5F5671EHDFB  Yes      2 MB code flash, 384 KB RAM, 144-pin LFQFP
============  =======  ===========================================

Peripheral Support
==================

The following list indicates peripherals supported in NuttX:

==========  =======  ====================================================
Peripheral  Support  Notes
==========  =======  ====================================================
CGC         Yes      Main oscillator and PLL; clock tree from the board's
                     ``board.h``
ICUE        Yes      Interrupt vectors and group BL0 interrupts; external
                     pin interrupts IRQ0-IRQ15
CMT         Yes      CMT0 is the system timer
SCI         Yes      SCI6 serial driver and console (``CONFIG_RX671_SCI6``)
I/O Ports   Yes      Pin functions (MPC), input and output

CAC         No
CAN         No
CMTW        No
CRCA        No
CTSUa       No
DMACAb      No
DOCA        No
DTCb        No
ELC         No
EXDMACa     No
FLASH       No
IWDTa       No
LVDA        No
MPU         No
MTU3a       No
POE3a       No
PPG         No
QSPIX       No
REMCa       No
RIICa       No
RIICHS      No
RSCI        No
RSPIA       No
RSPId       No
RTCd        No       The sub-clock is stopped at boot
S12ADFa     No
SDHI        No
SSIE        No
TEMPS       No
TMRb        No
TPUa        No
TSIP        No
USBb        No
VBATTB      No
WDTA        No
==========  =======  ====================================================

Toolchain
=========

NuttX builds for the RX671 with the GCC for Renesas RX toolchain
(``rx-elf-gcc``) that e2 studio installs, with ``-misa=v3``.  Releases 8.3
and 14.2 were both tested on hardware (ostest).  Both the Make and the
CMake builds are supported.

References
==========

[R01UH0899EJ0120] Renesas, RX671 Group User's Manual: Hardware, Rev.1.20.

[R01US0316EJ0100] Renesas, RX Family RXv3 Instruction Set Architecture
User's Manual: Software, Rev.1.00.

Supported Boards
================

.. toctree::
   :glob:
   :maxdepth: 1

   boards/*/*
