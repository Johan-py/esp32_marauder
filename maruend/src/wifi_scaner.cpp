#include "wifi_scaner.h"
#include <WiFi.h>
#include <ArduinoJson.h>

// Si usas logger
#include "logger.h"

// -------------------------
// WIFI SCAN (CORE)
// -------------------------
JsonDocument scanWifi()
{
    JsonDocument doc;

    int n = WiFi.scanNetworks(false, true);

    JsonArray networks = doc["networks"].to<JsonArray>();

    for (int i = 0; i < n; i++)
    {
        JsonObject net = networks.add<JsonObject>();

        net["ssid"] = WiFi.SSID(i);
        net["rssi"] = WiFi.RSSI(i);
        net["channel"] = WiFi.channel(i);

        // tipo de cifrado más legible
        switch (WiFi.encryptionType(i))
        {
            case WIFI_AUTH_OPEN:
                net["encryption"] = "open";
                break;
            case WIFI_AUTH_WEP:
                net["encryption"] = "wep";
                break;
            case WIFI_AUTH_WPA_PSK:
                net["encryption"] = "wpa";
                break;
            case WIFI_AUTH_WPA2_PSK:
                net["encryption"] = "wpa2";
                break;
            case WIFI_AUTH_WPA_WPA2_PSK:
                net["encryption"] = "wpa/wpa2";
                break;
            case WIFI_AUTH_WPA2_ENTERPRISE:
                net["encryption"] = "enterprise";
                break;
            default:
                net["encryption"] = "unknown";
                break;
        }

        net["hidden"] = (WiFi.SSID(i).length() == 0);
    }

    doc["count"] = n;

    WiFi.scanDelete(); // liberar memoria

    addLog("WiFi scan executed");

    return doc;
}