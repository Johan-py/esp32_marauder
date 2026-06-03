#include <WiFi.h>
#include <ArduinoJson.h>

#include "../include/logger.h"
#include <ble_scanner.h>

#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

// Server global
AsyncWebServer server(80);

// -------------------------
// INFO ROUTE
// -------------------------
void infoRoute(AsyncWebServerRequest *request)
{
    JsonDocument doc;

    doc["chip"] = "ESP32";
    doc["flash"] = ESP.getFlashChipSize();
    doc["heap"] = ESP.getFreeHeap();

    String response;
    serializeJson(doc, response);

    request->send(200, "application/json", response);
}

// -------------------------
// WIFI SCAN ROUTE
// -------------------------
void wifiScanRoute(AsyncWebServerRequest *request)
{
    int count = WiFi.scanNetworks();

    JsonDocument doc;
    JsonArray arr = doc["networks"].to<JsonArray>();

    for (int i = 0; i < count; i++)
    {
        JsonObject net = arr.add<JsonObject>();

        net["ssid"] = WiFi.SSID(i);
        net["rssi"] = WiFi.RSSI(i);
        net["channel"] = WiFi.channel(i);
        net["encryption"] = WiFi.encryptionType(i);
    }

    String response;
    serializeJson(doc, response);

    request->send(200, "application/json", response);

    addLog("WiFi Scan Executed");
}

// -------------------------
// BLE SCAN ROUTE
// -------------------------
void bleScanRoute(AsyncWebServerRequest *request)
{
    addLog("BLE Scan");

    JsonDocument doc = scanBLE();

    String response;
    serializeJson(doc, response);

    request->send(200, "application/json", response);
}

// -------------------------
// LOGS ROUTE
// -------------------------
void logsRoute(AsyncWebServerRequest *request)
{
    request->send(200, "application/json", getLogsJson());
}

// =========================
// INIT API
// =========================
void initApi()
{
    server.on("/api/info", HTTP_GET, infoRoute);
    server.on("/api/wifi/scan", HTTP_GET, wifiScanRoute);
    server.on("/api/ble/scan", HTTP_GET, bleScanRoute);
    server.on("/api/logs", HTTP_GET, logsRoute);

    server.begin();
}