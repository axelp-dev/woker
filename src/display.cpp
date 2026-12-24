#include "display.h"
#include "LiquidCrystal.h"

LiquidCrystal init_display() {
  // Init LiquidCrystal library and object.

  LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

  // Set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  return lcd;
}

void display_hour(LiquidCrystal lcd, DateTime now) {
  // Display given hour on LCD screen
  // Init char[8] container
  char timeStr[9];
  // Fill the array with DateTime values
  snprintf(timeStr, sizeof(timeStr), "%02u:%02u:%02u", now.hour(), now.minute(),
           now.second());
  lcd.setCursor(0, 0);
  lcd.print(timeStr);
}
