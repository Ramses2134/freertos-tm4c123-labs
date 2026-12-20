# FreeRTOS Labs on TM4C123 (ARM Cortex-M4)

Five FreeRTOS applications on the Tiva C TM4C123GH6PM LaunchPad, each showing one real-time concept.

| Folder | Concept | What it does |
| --- | --- | --- |
| `01_periodic_tasks` | Tasks, priorities, `vTaskDelay` | Several LED tasks with different periods share the CPU |
| `02_binary_semaphore` | Binary semaphore, producer/consumer | A button task gives a semaphore; a higher-priority task takes it and toggles the LED |
| `03_traffic_light` | Semaphore-based synchronisation | Traffic-light and pedestrian-button tasks coordinated by a semaphore |
| `04_software_timers` | Software timers, callbacks | One auto-reload timer (1 s) and one one-shot timer (2 s) toggle LEDs from a shared callback |
| `05_runtime_measurement` | Task run-time measurement | Task tags and a hardware timer (GPTM wide timer 0) measure each task's execution time and report it over UART |

Each folder holds `main.c`, `FreeRTOSConfig.h`, the startup file, the linker command file and the MCAL drivers (GPIO, GPTM, UART0) it uses, in one flat folder.

## Building

Projects were built in TI Code Composer Studio. The FreeRTOS kernel source is not included here: add the [FreeRTOS kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel) (`tasks.c`, `queue.c`, `list.c`, `timers.c`, `event_groups.c`, the ARM_CM4F port and `heap_4.c`) to each project.

## Tools

Embedded C · FreeRTOS · TI Code Composer Studio · TM4C123GH6PM (ARM Cortex-M4F)

## Credits

RTOS course labs (Edges for Training), 2025. The MCAL drivers and project template come from the course material and keep their author headers; the task design and application code in each `main.c` are my own.
