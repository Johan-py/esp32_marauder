#include <Arduino.h>

#include "../include/display.h"
#include "../include/menu.h"
#include "../include/buttons.h"
#include "api.h"
#include <WiFi.h>
#include <logger.h>
void setup()
{
    Serial.begin(115200);

    initDisplay();
    initButtons();

    drawMenu(selectedMenu);

    WiFi.mode(WIFI_AP);

    WiFi.softAP(
        "MiniMarauder",
        "12345678"
    );

    Serial.println(
        WiFi.softAPIP()
    );
    addLog("System Boot");
    initApi();
}

void loop()
{
    static int previous = -1;

    updateMenu();

    if(previous != selectedMenu)
    {
        drawMenu(selectedMenu);
        previous = selectedMenu;
    }
    handleApi();
}