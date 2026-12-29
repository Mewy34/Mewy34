# OMNEX P4 — embedded engineering samples

Selected C++ modules from the October 14, 2026 SD power ownership fix candidate of my ESP32-P4 touchscreen project. Built with AI assistance as an iterative hands-on learning project.

| Module | Engineering focus |
| --- | --- |
| battery_manager | I2C battery readings and power status |
| clock_manager | Clock state and NTP synchronization |
| locator_state / locator_config | Shared device state, display configuration and feature flags |
| lvgl_port | Display abstraction and LVGL task synchronization |
| board_config | Touch-controller pin assignments |
| shared_sd | Native SDMMC mount ownership and recursive-mutex guards |

These are genuine source files from the development candidate, not a standalone firmware distribution. Dependencies include Arduino ESP32 core 3.3.12, LVGL 9.1.0 and ESP32_Display_Panel 1.0.4. The complete private project contains other modules not included here.

## Validation

Earlier development successfully compiled and linked the firmware and passed 22 model assertions and 27 presentation assertions. The later October 14 storage candidate passed source syntax checks for the affected firmware files; a complete firmware build, flash and board-level validation were not performed for that candidate. The SD change addresses a conflicting LDO claim by sharing a single native mount and serializing access.

The source samples intentionally omit private project history, captured data, external backend commands and deployment-specific configuration. Original upstream notices are retained (including the Espressif CC0 LVGL port).
