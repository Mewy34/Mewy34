#pragma once

// ============================================================
// LOCATOR
// GLOBAL SYSTEM CONFIGURATION
// ============================================================


// ------------------------------------------------------------
// SOFTWARE IDENTITY
// ------------------------------------------------------------

#define LOCATOR_DEVICE_NAME        "LOCATOR"
#define LOCATOR_SYSTEM_NAME        "MODULAR FIELD SYSTEM"

#define LOCATOR_VERSION_MAJOR      0
#define LOCATOR_VERSION_MINOR      1
#define LOCATOR_VERSION_PATCH      0

#define LOCATOR_BUILD_NAME         "ALPHA"


// ------------------------------------------------------------
// DISPLAY
// ------------------------------------------------------------

#define LOCATOR_SCREEN_WIDTH       1024
#define LOCATOR_SCREEN_HEIGHT      600

#define LOCATOR_STATUS_BAR_HEIGHT  34
#define LOCATOR_BOTTOM_BAR_HEIGHT  38


// ------------------------------------------------------------
// ELECROW 10.1" BACKLIGHT
//
// Verified working on our current hardware.
// ------------------------------------------------------------

#define LOCATOR_LCD_BK_POWER       29
#define LOCATOR_LCD_BK_PWM         31

#define LOCATOR_BACKLIGHT_FREQ     5000
#define LOCATOR_BACKLIGHT_BITS     10

#define LOCATOR_BRIGHTNESS_DEFAULT 100
#define LOCATOR_BRIGHTNESS_MIN     10
#define LOCATOR_BRIGHTNESS_MAX     100


// ------------------------------------------------------------
// SECURITY
// ------------------------------------------------------------

#define LOCATOR_PASSCODE_LENGTH    4

#define LOCATOR_SECURITY_ENABLED_DEFAULT false

#define LOCATOR_AUTOLOCK_DEFAULT_MINUTES 5

#define LOCATOR_MAX_FAILED_ATTEMPTS      5


// ------------------------------------------------------------
// USER INTERFACE
// ------------------------------------------------------------

#define LOCATOR_TILE_WIDTH         295
#define LOCATOR_TILE_HEIGHT        170

#define LOCATOR_UI_MARGIN          35

#define LOCATOR_ENABLE_ANIMATIONS  true


// ------------------------------------------------------------
// STATUS BAR
// ------------------------------------------------------------

#define LOCATOR_SHOW_TIME          true
#define LOCATOR_SHOW_BATTERY       true
#define LOCATOR_SHOW_WIFI          true
#define LOCATOR_SHOW_BLUETOOTH     true
#define LOCATOR_SHOW_GPS           true
#define LOCATOR_SHOW_MESHTASTIC    true
#define LOCATOR_SHOW_ATTACHMENT    true


// ------------------------------------------------------------
// STORAGE
// ------------------------------------------------------------

#define LOCATOR_ENABLE_SD          true

#define LOCATOR_LOG_DIRECTORY      "/locator/logs"
#define LOCATOR_DATA_DIRECTORY     "/locator/data"
#define LOCATOR_CONFIG_DIRECTORY   "/locator/config"


// ------------------------------------------------------------
// MODULE SUPPORT
// ------------------------------------------------------------

#define LOCATOR_ENABLE_LOCATOR_APP       true
#define LOCATOR_ENABLE_VEHICLE_APP       true
#define LOCATOR_ENABLE_MESHTASTIC_APP    true
#define LOCATOR_ENABLE_DIAGNOSTICS_APP   true
#define LOCATOR_ENABLE_FILES_APP         true


// ------------------------------------------------------------
// FUTURE HARDWARE
// ------------------------------------------------------------

#define LOCATOR_ENABLE_GPS         true
#define LOCATOR_ENABLE_IMU         true
#define LOCATOR_ENABLE_HALOW       true
#define LOCATOR_ENABLE_AUDIO       true
#define LOCATOR_ENABLE_CAMERA      true


// ------------------------------------------------------------
// DEBUG
// ------------------------------------------------------------

#define LOCATOR_DEBUG              true
#define LOCATOR_SERIAL_BAUD        115200