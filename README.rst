STM32C552 Timer Blinky
#######################

This Zephyr application toggles the blue on-board LED on a WeAct
STM32C552VET6 Core Board V1.0 using a Zephyr kernel timer.

Overview
********

The application obtains the board's ``led0`` GPIO from devicetree, configures
it as an active-output, and starts a recurring timer. The timer callback
toggles the LED on and off at the configured interval. It also enables logging
and prints the board target when the application starts.

The on-board blue LED is active high and is assigned to ``led0`` in the board
devicetree.

Requirements
************

* Zephyr 4.5 or later
* WeAct STM32C552VET6 Core Board V1.0
* STM32CubeProgrammer with the board available through USB DFU
* A serial terminal for console output at 115200 baud

The board is an external board definition in this workspace. The board and
qualifier used by this application are
``weact_stm32c552vet6/stm32c552xx``.

Configuration
*************

The LED toggle interval is configured in :file:`prj.conf`:

.. code-block:: kconfig

   CONFIG_BLINKY_TIMER_MS=200

Change ``CONFIG_BLINKY_TIMER_MS`` to adjust the time in milliseconds between
LED changes. The Kconfig value accepts 1 through 60000 ms.

Building
********

Activate the workspace virtual environment and build for the board:

.. code-block:: console

   .venv\Scripts\activate
   west build -p -b weact_stm32c552vet6/stm32c552xx ^
     -d build\weact_stm32c552vet6\stm32c552xx ^
     . ^
     -- -DBOARD_ROOT=C:/zephyr_ide/zephyr_boards

The existing build directory can be updated with:

.. code-block:: console

   west build -d build\weact_stm32c552vet6\stm32c552xx

Flashing
********

Connect the board through USB, put it in DFU mode if required, and flash the
default build:

.. code-block:: console

   west flash -d build\weact_stm32c552vet6\stm32c552xx

The board's configured flash runner is STM32CubeProgrammer. The generated
runner configuration uses USB port ``USB1`` and starts programming at
``0x08000000``.

Running
*******

After flashing and resetting the board, the blue LED toggles every 200 ms.
Open the board's UART1 console at 115200 baud, 8 data bits, no parity, and 1
stop bit. The application prints a startup message such as:

.. code-block:: text

   [00:00:00.000,000] <inf> main: Hello World! weact_stm32c552vet6/stm32c552xx