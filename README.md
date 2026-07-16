# QEMU-FreeRTOS-Telemetry-Simulator


## Build and Run

You'll need the ARM cross-compiler and QEMU installed.

```bash
make
qemu-system-arm -machine mps2-an385 -cpu cortex-m3 -kernel ./build/RTOSDemo.axf -nographic -serial stdio
