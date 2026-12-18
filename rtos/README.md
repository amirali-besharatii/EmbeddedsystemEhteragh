# FreeRTOS Task Demonstration

This directory contains a C implementation of the four-task design using the
FreeRTOS Kernel API.

## Components

- `T_Sample`: produces synthetic input samples every 100 ms.
- `T_Classify`: consumes samples from a FreeRTOS queue and updates the model.
- `T_Log`: reads a protected snapshot every 500 ms.
- `T_Report`: checks the binary event semaphore every 1000 ms and reports updates.
- A FreeRTOS mutex protects the shared model. The queue transfers samples between
  producer and consumer Tasks; the binary semaphore signals model updates.

## Build integration

The application targets the FreeRTOS Kernel API and is kept separate from the
C11-only desktop simulation in `src/`. To build it, use a FreeRTOS project that
provides the kernel, a heap implementation, and a matching port layer. The
upstream [FreeRTOS POSIX GCC demo](https://github.com/FreeRTOS/FreeRTOS/tree/main/FreeRTOS/Demo/Posix_GCC)
provides an example host-side project and build configuration. Integrate
`main.c` as the application entry point and merge the required application
settings from `FreeRTOSConfig.h` into the selected port's configuration;
do not discard port-specific configuration settings.

Useful upstream API references:
- [Task API and periodic delay](https://github.com/FreeRTOS/FreeRTOS-Kernel/blob/main/include/task.h)
- [FreeRTOS Kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel)
- [FreeRTOS Kernel book: semaphores and mutexes](https://github.com/FreeRTOS/FreeRTOS-Kernel-Book/blob/main/ch07.md)

## Scope and limitations

All samples are generated in software. No Arduino pin, sensor, relay, valve,
pump, or other physical device is accessed or controlled. The POSIX port is a
simulation/development environment; host scheduling is not a measurement of
embedded WCET and does not provide hard real-time timing guarantees. A
target-specific port and configuration must be selected for an actual MCU.

The configuration header is a starting point for the selected FreeRTOS port;
port-specific configuration requirements must be taken from that port's
official demo/configuration.
