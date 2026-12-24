// --- Arduino Libraries ---

#include <Arduino.h>
#include <LiquidCrystal.h>

// --- Local Modules ---
#include "RTClib.h"
#include "clock.h"
#include "display.h"

// --- Raw Init ---
// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

RTC_DS1307 rtc;

// ================== SETUP ==================
void setup() {
  Serial.begin(9600);
  // -------- LCD CONFIG ----------------
  lcd = init_display();

  // -------- RTC CONFIG ----------------
  rtc = init_rtc();
}

// ================== LOOP ==================

void loop() {
  // Get datetime
  DateTime now = get_datetime(rtc);
  // Display time on LCD
  display_hour(lcd, now);
}
