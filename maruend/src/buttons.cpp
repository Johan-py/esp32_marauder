#include <Arduino.h>

#include "../include/config.h"
#include "../include/buttons.h"

void initButtons()
{
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_SELECT, INPUT_PULLUP);
}

bool upPressed()
{
    return !digitalRead(BTN_UP);
}

bool downPressed()
{
    return !digitalRead(BTN_DOWN);
}

bool selectPressed()
{
    return !digitalRead(BTN_SELECT);
}