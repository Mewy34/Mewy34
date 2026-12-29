#pragma once

#include <Arduino.h>


// ============================================================
// LOCATOR GLOBAL SYSTEM STATE
// ============================================================

struct LocatorSystemState
{
    // --------------------------------------------------------
    // SECURITY
    // --------------------------------------------------------

    bool securityEnabled;
    bool deviceLocked;

    uint8_t failedPasscodeAttempts;


    // --------------------------------------------------------
    // DISPLAY
    // --------------------------------------------------------

    uint8_t brightness;

    bool displayDimmed;


    // --------------------------------------------------------
    // POWER
    // --------------------------------------------------------

    bool batteryAvailable;
    bool charging;

    int batteryPercent;

    float batteryVoltage;


    // --------------------------------------------------------
    // WI-FI
    // --------------------------------------------------------

    bool wifiAvailable;
    bool wifiEnabled;
    bool wifiConnected;

    int wifiRSSI;

    String wifiSSID;


    // --------------------------------------------------------
    // BLUETOOTH
    // --------------------------------------------------------

    bool bluetoothAvailable;
    bool bluetoothEnabled;
    bool bluetoothConnected;

    uint8_t bluetoothDeviceCount;


    // --------------------------------------------------------
    // WI-FI HALOW
    // --------------------------------------------------------

    bool halowAvailable;
    bool halowConnected;


    // --------------------------------------------------------
    // GPS
    // --------------------------------------------------------

    bool gpsAvailable;
    bool gpsFix;

    double latitude;
    double longitude;

    uint8_t satellites;


    // --------------------------------------------------------
    // MESHTASTIC
    // --------------------------------------------------------

    bool meshtasticAvailable;
    bool meshtasticConnected;

    uint16_t meshtasticNodeCount;

    String meshtasticChannel;


    // --------------------------------------------------------
    // ATTACHMENT SYSTEM
    // --------------------------------------------------------

    bool attachmentDetected;

    String attachmentName;
    String attachmentType;


    // --------------------------------------------------------
    // STORAGE
    // --------------------------------------------------------

    bool sdAvailable;

    uint64_t sdTotalBytes;
    uint64_t sdFreeBytes;


    // --------------------------------------------------------
    // SYSTEM
    // --------------------------------------------------------

    unsigned long bootTime;

    bool diagnosticsWarning;

    uint16_t diagnosticsWarningCount;
};


extern LocatorSystemState locatorState;


// ============================================================
// FUNCTIONS
// ============================================================

void locatorStateInitialize();

unsigned long locatorGetUptimeSeconds();