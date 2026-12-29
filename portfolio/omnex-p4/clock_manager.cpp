#include "clock_manager.h"
#include <Preferences.h>
#include <WiFi.h>
#include <esp_sntp.h>
#include <sys/time.h>
#include <atomic>

static Preferences prefs;
static bool prefsOpen = false, initialized = false;
static uint8_t zoneIndex = 0;
static bool automatic = true, format24 = false;
static bool requested = false, awaiting = false, wasOnline = false;
static uint32_t lastAttempt = 0;
static const char *status = "Waiting for Wi-Fi";
static std::atomic<bool> syncArrived{false};
static const char *zones[] = {
    "CST6CDT,M3.2.0/2,M11.1.0/2", "EST5EDT,M3.2.0/2,M11.1.0/2",
    "MST7MDT,M3.2.0/2,M11.1.0/2", "PST8PDT,M3.2.0/2,M11.1.0/2",
    "UTC0", "MST7", "AKST9AKDT,M3.2.0/2,M11.1.0/2", "HST10"
};

static void synced(struct timeval *) { syncArrived.store(true); }
static void applyZone() { setenv("TZ", zones[zoneIndex], 1); tzset(); }
bool omnexClockValid() { return time(nullptr) >= 1704067200; }
uint8_t omnexClockZone() { return zoneIndex; }
bool omnexClockAuto() { return automatic; }
bool omnexClock24Hour() { return format24; }
const char *omnexClockStatus() { return status; }
const char *omnexClockZoneOptions()
{
    return "Central (auto DST)\nEastern (auto DST)\nMountain (auto DST)\nPacific (auto DST)\nUTC\nArizona (no DST)\nAlaska (auto DST)\nHawaii (no DST)";
}

void omnexClockBegin()
{
    if (initialized) return;
    initialized = true;
    prefsOpen = prefs.begin("omnex_clock", false);
    if (prefsOpen)
    {
        zoneIndex = prefs.getUChar("zone", 0);
        automatic = prefs.getBool("auto", true);
        format24 = prefs.getBool("24hour", false);
    }
    if (zoneIndex >= sizeof(zones)/sizeof(zones[0])) zoneIndex = 0;
    applyZone();
    sntp_set_time_sync_notification_cb(synced);
    requested = automatic;
    status = automatic ? "Waiting for Wi-Fi" : "Automatic sync off";
}

void omnexClockSync()
{
    requested = true;
    status = WiFi.status() == WL_CONNECTED ? "Sync requested" : "Waiting for Wi-Fi";
}

void omnexClockUpdate()
{
    omnexClockBegin();
    bool online = WiFi.status() == WL_CONNECTED;
    if (syncArrived.exchange(false))
    {
        awaiting = false;
        status = "Synchronized with internet time";
        // A one-shot request must not silently re-enable recurring sync.
        if (!automatic) esp_sntp_stop();
    }
    if (automatic && online && !wasOnline) requested = true;
    wasOnline = online;
    if (awaiting && millis() - lastAttempt >= 20000)
    {
        awaiting = false;
        status = "No NTP reply. Check internet access or retry.";
        if (!automatic) esp_sntp_stop();
    }
    if (automatic && online && !omnexClockValid() && !awaiting && millis()-lastAttempt >= 60000)
        requested = true;
    if (requested && online && !awaiting)
    {
        requested = false;
        awaiting = true;
        lastAttempt = millis();
        status = "Synchronizing...";
        configTzTime(zones[zoneIndex], "pool.ntp.org", "time.nist.gov", "time.google.com");
    }
    else if (requested && !online) status = "Waiting for Wi-Fi";
}

bool omnexClockSetZone(uint8_t zone)
{
    if (zone >= sizeof(zones)/sizeof(zones[0])) return false;
    if (!prefsOpen || prefs.putUChar("zone", zone) != sizeof(uint8_t)) return false;
    zoneIndex = zone;
    applyZone();
    return true;
}
bool omnexClockSet24Hour(bool value)
{
    if (!prefsOpen || prefs.putBool("24hour", value) != sizeof(bool)) return false;
    format24 = value;
    return true;
}
bool omnexClockSetAuto(bool value)
{
    if (!prefsOpen || prefs.putBool("auto", value) != sizeof(bool)) return false;
    automatic = value;
    if (value) omnexClockSync();
    else
    {
        esp_sntp_stop();
        requested = awaiting = false;
        syncArrived.store(false);
        status = "Automatic sync off";
    }
    return true;
}

void omnexClockFormat(char *out, size_t size, bool fullDate)
{
    if (!omnexClockValid()) { strlcpy(out, fullDate ? "Time not set" : "--:--", size); return; }
    time_t now = time(nullptr);
    struct tm local;
    localtime_r(&now, &local);
    const char *format = fullDate ? (format24 ? "%Y-%m-%d  %H:%M:%S %Z" : "%Y-%m-%d  %I:%M:%S %p %Z")
                                  : (format24 ? "%H:%M" : "%I:%M %p");
    strftime(out, size, format, &local);
}

bool omnexClockSetManual(const char *text)
{
    int y, m, d, h, minute, used = 0;
    if (sscanf(text, "%d-%d-%d %d:%d%n", &y, &m, &d, &h, &minute, &used) != 5 || text[used] ||
        y < 2024 || y > 2099 || m < 1 || m > 12 || d < 1 || d > 31 || h < 0 || h > 23 || minute < 0 || minute > 59)
        return false;
    struct tm local = {};
    local.tm_year = y - 1900; local.tm_mon = m - 1; local.tm_mday = d;
    local.tm_hour = h; local.tm_min = minute; local.tm_isdst = -1;
    time_t epoch = mktime(&local);
    struct tm check;
    localtime_r(&epoch, &check);
    if (check.tm_year != y-1900 || check.tm_mon != m-1 || check.tm_mday != d || check.tm_hour != h || check.tm_min != minute)
        return false; // Reject impossible dates and the skipped DST hour.
    if (!omnexClockSetAuto(false)) return false;
    timeval tv = {epoch, 0};
    if (settimeofday(&tv, nullptr) != 0) return false;
    status = "Manual local time set; automatic sync off";
    return true;
}
