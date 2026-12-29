#include "locator_state.h"
#include "locator_config.h"


// ============================================================
// GLOBAL STATE INSTANCE
// ============================================================

LocatorSystemState locatorState;


// ============================================================
// INITIALIZE STATE
// ============================================================

void locatorStateInitialize()
{
    // --------------------------------------------------------
    // SECURITY
    // --------------------------------------------------------

    locatorState.securityEnabled =
        LOCATOR_SECURITY_ENABLED_DEFAULT;

    locatorState.deviceLocked =
        locatorState.securityEnabled;

    locatorState.failedPasscodeAttempts = 0;


    // --------------------------------------------------------
    // DISPLAY
    // --------------------------------------------------------

    locatorState.brightness =
        LOCATOR_BRIGHTNESS_DEFAULT;

    locatorState.displayDimmed = false;


    // --------------------------------------------------------
    // POWER
    //
    // Unknown until actual battery hardware is queried.
    // --------------------------------------------------------

    locatorState.batteryAvailable = false;

    locatorState.charging = false;

    locatorState.batteryPercent = -1;

    locatorState.batteryVoltage = 0.0f;


    // --------------------------------------------------------
    // WI-FI
    // --------------------------------------------------------

    locatorState.wifiAvailable = false;

    locatorState.wifiEnabled = false;

    locatorState.wifiConnected = false;

    locatorState.wifiRSSI = 0;

    locatorState.wifiSSID = "";


    // --------------------------------------------------------
    // BLUETOOTH
    // --------------------------------------------------------

    locatorState.bluetoothAvailable = false;

    locatorState.bluetoothEnabled = false;

    locatorState.bluetoothConnected = false;

    locatorState.bluetoothDeviceCount = 0;


    // --------------------------------------------------------
    // HALOW
    // --------------------------------------------------------

    locatorState.halowAvailable = false;

    locatorState.halowConnected = false;


    // --------------------------------------------------------
    // GPS
    // --------------------------------------------------------

    locatorState.gpsAvailable = false;

    locatorState.gpsFix = false;

    locatorState.latitude = 0.0;

    locatorState.longitude = 0.0;

    locatorState.satellites = 0;


    // --------------------------------------------------------
    // MESHTASTIC
    // --------------------------------------------------------

    locatorState.meshtasticAvailable = false;

    locatorState.meshtasticConnected = false;

    locatorState.meshtasticNodeCount = 0;

    locatorState.meshtasticChannel = "";


    // --------------------------------------------------------
    // ATTACHMENT
    // --------------------------------------------------------

    locatorState.attachmentDetected = false;

    locatorState.attachmentName = "NONE";

    locatorState.attachmentType = "";


    // --------------------------------------------------------
    // STORAGE
    // --------------------------------------------------------

    locatorState.sdAvailable = false;

    locatorState.sdTotalBytes = 0;

    locatorState.sdFreeBytes = 0;


    // --------------------------------------------------------
    // DIAGNOSTICS
    // --------------------------------------------------------

    locatorState.diagnosticsWarning = false;

    locatorState.diagnosticsWarningCount = 0;


    // --------------------------------------------------------
    // SYSTEM
    // --------------------------------------------------------

    locatorState.bootTime = millis();
}


// ============================================================
// UPTIME
// ============================================================

unsigned long locatorGetUptimeSeconds()
{
    return
        (millis() - locatorState.bootTime)
        / 1000UL;
}