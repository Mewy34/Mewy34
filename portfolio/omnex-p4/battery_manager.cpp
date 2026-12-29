#include "battery_manager.h"

#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ============================================================
// ELECROW V1.2 BATTERY CONTROLLER
// Uses SAME legacy I2C driver as ESP32_Display_Panel / GT911
// ============================================================

#define BATTERY_I2C_PORT       I2C_NUM_0
#define STC8_I2C_ADDRESS       0x2F
#define STC8_FIRST_REGISTER    0x00
#define STC8_PACKET_SIZE       11

#define BATTERY_UPDATE_MS      3000
#define BATTERY_TIMEOUT_MS     100


static LocatorBatteryInfo batteryInfo =
{
    0,
    0,
    0,
    0,
    0,
    false
};

static uint32_t lastBatteryUpdate = 0;


// ============================================================
// READ LITTLE-ENDIAN UINT32
// ============================================================

static uint32_t readLE32(const uint8_t *data)
{
    return
        ((uint32_t)data[0]) |
        ((uint32_t)data[1] << 8) |
        ((uint32_t)data[2] << 16) |
        ((uint32_t)data[3] << 24);
}


// ============================================================
// READ ONE STC8 REGISTER
// ============================================================

static bool readSTC8Register(
    uint8_t reg,
    uint8_t &value
)
{
    esp_err_t result =
        i2c_master_write_read_device(
            BATTERY_I2C_PORT,
            STC8_I2C_ADDRESS,
            &reg,
            1,
            &value,
            1,
            pdMS_TO_TICKS(BATTERY_TIMEOUT_MS)
        );

    if (result != ESP_OK)
    {
        Serial.printf(
            "BATTERY: Register 0x%02X read failed: %s\n",
            reg,
            esp_err_to_name(result)
        );

        return false;
    }

    return true;
}


// ============================================================
// READ COMPLETE BATTERY DATA
// ============================================================

static bool readBatteryPacket(uint8_t *packet)
{
    for (uint8_t i = 0; i < STC8_PACKET_SIZE; i++)
    {
        if (!readSTC8Register(
                STC8_FIRST_REGISTER + i,
                packet[i]))
        {
            return false;
        }
    }

    return true;
}


// ============================================================
// BEGIN
// ============================================================

void locatorBatteryBegin()
{
    Serial.println();
    Serial.println("BATTERY: Starting Elecrow STC8 monitor");
    Serial.println("BATTERY: Using existing legacy I2C host");

    batteryInfo.adcVoltageMv = 0;
    batteryInfo.batteryVoltageMv = 0;
    batteryInfo.percent = 0;
    batteryInfo.state = 0;
    batteryInfo.ledState = 0;
    batteryInfo.valid = false;

    locatorState.batteryAvailable = false;
    locatorState.batteryPercent = 0;
    locatorState.batteryVoltage = 0.0f;
    locatorState.charging = false;

    lastBatteryUpdate = millis() - BATTERY_UPDATE_MS;

    locatorBatteryUpdate();
}


// ============================================================
// UPDATE
// ============================================================

bool locatorBatteryUpdate()
{
    uint32_t now = millis();

    if ((now - lastBatteryUpdate) < BATTERY_UPDATE_MS)
    {
        return batteryInfo.valid;
    }

    lastBatteryUpdate = now;


    uint8_t packet[STC8_PACKET_SIZE] =
    {
        0
    };


    if (!readBatteryPacket(packet))
    {
        batteryInfo.valid = false;

        locatorState.batteryAvailable = false;
        locatorState.charging = false;

        return false;
    }


    // ========================================================
    // PRINT RAW PACKET
    // ========================================================

    Serial.print("BATTERY RAW:");

    for (uint8_t i = 0; i < STC8_PACKET_SIZE; i++)
    {
        Serial.printf(" %02X", packet[i]);
    }

    Serial.println();


    // ========================================================
    // ELECROW DATA STRUCTURE
    //
    // 0-3   ADC voltage
    // 4-7   battery voltage
    // 8     battery level
    // 9     battery state
    // 10    LED state
    // ========================================================

    uint32_t adcVoltage =
        readLE32(&packet[0]);

    uint32_t batteryVoltage =
        readLE32(&packet[4]);

    uint8_t batteryLevel =
        packet[8];

    uint8_t batteryState =
        packet[9];

    uint8_t ledState =
        packet[10];


    // ========================================================
    // SANITY CHECK
    // ========================================================

    if (
        batteryVoltage < 2500 ||
        batteryVoltage > 5000 ||
        batteryLevel > 100
    )
    {
        Serial.printf(
            "BATTERY: Invalid data V=%lu mV LEVEL=%u STATE=%u LED=%u\n",
            (unsigned long)batteryVoltage,
            batteryLevel,
            batteryState,
            ledState
        );

        batteryInfo.valid = false;

        locatorState.batteryAvailable = false;
        locatorState.charging = false;

        return false;
    }


    // ========================================================
    // STORE RAW INFORMATION
    // ========================================================

    batteryInfo.adcVoltageMv =
        adcVoltage;

    batteryInfo.batteryVoltageMv =
        batteryVoltage;

    batteryInfo.percent =
        batteryLevel;

    batteryInfo.state =
        batteryState;

    batteryInfo.ledState =
        ledState;

    batteryInfo.valid =
        true;


    // ========================================================
    // UPDATE LOCATOR STATE
    // ========================================================

    locatorState.batteryAvailable =
        true;

    locatorState.batteryPercent =
        batteryLevel;

    locatorState.batteryVoltage =
        batteryVoltage / 1000.0f;


    // Leave charging FALSE until we verify exactly
    // what Elecrow V1.2 reports for batteryState.

    locatorState.charging =
        false;


    // ========================================================
    // DEBUG
    // ========================================================

    Serial.printf(
        "BATTERY: %u%% | %.3f V | ADC=%lu | STATE=%u | LED=%u\n",
        batteryLevel,
        locatorState.batteryVoltage,
        (unsigned long)adcVoltage,
        batteryState,
        ledState
    );


    return true;
}


// ============================================================
// AVAILABLE
// ============================================================

bool locatorBatteryAvailable()
{
    return batteryInfo.valid;
}


// ============================================================
// GET BATTERY INFO
// ============================================================

const LocatorBatteryInfo &
locatorBatteryGetInfo()
{
    return batteryInfo;
}