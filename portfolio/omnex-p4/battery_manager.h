#pragma once

#include <Arduino.h>
#include "locator_state.h"

struct LocatorBatteryInfo
{
    uint32_t adcVoltageMv;
    uint32_t batteryVoltageMv;
    uint8_t percent;
    uint8_t state;
    uint8_t ledState;
    bool valid;
};

void locatorBatteryBegin();
bool locatorBatteryUpdate();
bool locatorBatteryAvailable();

const LocatorBatteryInfo &
locatorBatteryGetInfo();