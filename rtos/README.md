# FreeRTOS Task Demonstration

This directory contains a four-task application using the FreeRTOS Kernel API
and the same sensor-classification and FSM modules as the desktop simulation.

## Components

- `T_Sample`: creates synthetic temperature/smoke indices every 100 ms.
- `T_Classify`: consumes samples from a one-item queue, validates the channels,
  classifies the sample, and updates the shared FSM.
- `T_Log`: reads a protected snapshot every 500 ms.
- `T_Report`: receives a binary event semaphore and periodically reports the
  latest state.
- A FreeRTOS mutex protects the complete shared model snapshot.

## Shared project modules

The application reuses:
- `../src/fire_system.c` and `../src/fire_system.h`
- `../src/sensor_model.c` and `../src/sensor_model.h`

When integrating into a FreeRTOS project, add both C source files to the build
along with `rtos/main.c`. The desktop Makefile intentionally does not build
this application because the FreeRTOS kernel and a target port are separate
dependencies.

## Build integration

Use a FreeRTOS project that provides the kernel, a heap implementation, and a
matching port layer. The upstream
[FreeRTOS POSIX GCC demo](https://github.com/FreeRTOS/FreeRTOS/tree/main/FreeRTOS/Demo/Posix_GCC)
is an example host-side integration. Add the shared source files listed above
to that project and merge the required application settings from
`FreeRTOSConfig.h` into the selected port's configuration; retain all
port-specific settings.

Useful upstream references:
- [FreeRTOS task API](https://github.com/FreeRTOS/FreeRTOS-Kernel/blob/main/include/task.h)
- [FreeRTOS Kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel)
- [FreeRTOS Kernel book](https://github.com/FreeRTOS/FreeRTOS-Kernel-Book)

## Synchronization and limits

- The sample queue has length one and is used with `xQueueOverwrite()`.
  This intentionally keeps the newest sample; a consumer that falls behind
  may not process every generated sample.
- The mutex protects the model and its counters. Printing occurs after the
  snapshot has been copied and the mutex released.
- The binary semaphore coalesces multiple updates before the report task runs.
- All sensor values are synthetic normalized indices. No physical input,
  output pin, relay, valve, pump, or other device is accessed.
- A POSIX host port is useful for functional development, but host scheduling
  is not a measurement of embedded WCET and provides no hard real-time
  guarantee.
- The configuration header is a starting point only. The selected port's
  official configuration requirements take precedence.
