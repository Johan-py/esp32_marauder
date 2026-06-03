#include "ble_scanner.h"
#include <ArduinoJson.h>
#include <NimBLEDevice.h>
#include "logger.h"

// -------------------------
// BLE SCAN (STABLE VERSION)
// -------------------------
JsonDocument scanBLE()
{
    JsonDocument doc;

    static bool initialized = false;
    if (!initialized)
    {
        NimBLEDevice::init("");
        initialized = true;
    }

    NimBLEScan* scan = NimBLEDevice::getScan();

    scan->setActiveScan(true);
    scan->setInterval(45);
    scan->setWindow(15);

    addLog("BLE scan started");

    // ⚠️ FIX CLAVE: usar firma compatible
    NimBLEScanResults results = scan.start(5);

    JsonArray arr = doc["devices"].to<JsonArray>();

    int count = results.getCount();
    doc["count"] = count;

    for (int i = 0; i < count; i++)
    {
        NimBLEAdvertisedDevice dev = results.getDevice(i);

        JsonObject obj = arr.add<JsonObject>();

        obj["name"] = dev.getName();
        obj["address"] = dev.getAddress().toString();
        obj["rssi"] = dev.getRSSI();

        obj["uuid"] = dev.haveServiceUUID()
            ? dev.getServiceUUID().toString()
            : "";
    }

    scan->clearResults();

    addLog("BLE scan finished");

    return doc;
}