#ifndef DISPLAY_H
#define DISPLAY_H

#include "LiquidCrystal.h"
#include "RTClib.h"

LiquidCrystal init_display();
void display_hour(LiquidCrystal lcd, DateTime now);

#endif
