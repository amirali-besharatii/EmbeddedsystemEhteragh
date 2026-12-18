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
C11-only desktop simulation in `src/`. Build it with an official FreeRTOS
port/toolchain project by adding `main.c`, using this directory as the
FreeRTOSConfig include directory, and linking the matching FreeRTOS kernel,
heap implementation, and port layer.

The upstream FreeRTOS POSIX GCC demo is one possible host-side demonstration
environment. Its documentation explicitly describes the POSIX port as a
simulation/development test bed, not a source of real-time timing guarantees.
A target-specific port and configuration must be selected for an actual MCU.

## Scope and limitations

All samples are generated in software. No Arduino pin, sensor, relay, valve,
pump, or other physical device is accessed or controlled. The POSIX port can
demonstrate task creation and synchronization, but host scheduling is not a
measurement of embedded WCET or hard real-time behavior.

The configuration header is a starting point for the selected FreeRTOS port;
port-specific configuration requirements must be taken from that port's
official demo/configuration.
