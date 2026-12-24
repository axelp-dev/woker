#include "clock.h"
#include "RTClib.h"

RTC_DS1307 init_rtc() {
  /*
   * Init RTC_DS1307 module for time & clock
   * and return object for reading calls.
   */
  // Init object
  RTC_DS1307 rtc;

  Serial.println("Initialize RTC module");

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1)
      ;
  }

  if (!rtc.isrunning()) {
    Serial.println("RTC lost power, setting compile time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  return rtc;
}

DateTime get_datetime(RTC_DS1307 rtc) {
  // Get current date and time from RTC module.

  if (Serial.available() >= 19) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() >= 19) {
      int year = input.substring(0, 4).toInt();
      int month = input.substring(5, 7).toInt();
      int day = input.substring(8, 10).toInt();
      int hour = input.substring(11, 13).toInt();
      int minute = input.substring(14, 16).toInt();
      int second = input.substring(17, 19).toInt();

      rtc.adjust(DateTime(year, month, day, hour, minute, second));
      Serial.println("Time set successfully!");
    }
  }

  DateTime now = rtc.now();
  return now;
}
