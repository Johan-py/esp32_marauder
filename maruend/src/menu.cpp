#include <Arduino.h>

#include "../include/menu.h"
#include "../include/buttons.h"

int selectedMenu = 0;

void updateMenu()
{
    static unsigned long lastPress = 0;

    if(millis() - lastPress < 200)
        return;

    if(upPressed())
    {
        selectedMenu--;

        if(selectedMenu < 0)
            selectedMenu = 3;

        lastPress = millis();
    }

    if(downPressed())
    {
        selectedMenu++;

        if(selectedMenu > 3)
            selectedMenu = 0;

        lastPress = millis();
    }
}