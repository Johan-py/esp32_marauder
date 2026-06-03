#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "../include/config.h"
#include "../include/display.h"

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

const char* menuItems[] = {
    "Scan WiFi",
    "BLE Scan",
    "Info",
    "Settings"
};

void initDisplay()
{
    if (!display.begin(
            SSD1306_SWITCHCAPVCC,
            OLED_ADDR))
    {
        while(true);
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();
}

void drawMenu(int selected)
{
    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0,0);
    display.println("Mini Marauder");

    for(int i = 0; i < 4; i++)
    {
        display.setCursor(0, 16 + (i * 12));

        if(i == selected)
            display.print("> ");
        else
            display.print("  ");

        display.println(menuItems[i]);
    }

    display.display();
}