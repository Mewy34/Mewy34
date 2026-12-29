#pragma once
#include <Arduino.h>
#include <time.h>

// All functions except the SNTP callback run under the LVGL lock.
void omnexClockBegin();
void omnexClockUpdate();
bool omnexClockValid();
void omnexClockFormat(char *out, size_t size, bool fullDate = false);
const char *omnexClockStatus();
const char *omnexClockZoneOptions();
uint8_t omnexClockZone();
bool omnexClockSetZone(uint8_t zone);
bool omnexClockAuto();
bool omnexClockSetAuto(bool enabled);
bool omnexClock24Hour();
bool omnexClockSet24Hour(bool enabled);
void omnexClockSync();
bool omnexClockSetManual(const char *text);
