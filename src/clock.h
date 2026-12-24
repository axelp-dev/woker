#ifndef CLOCK_H
#define CLOCK_H

// Include DS1307 library
#include <RTClib.h>
#include <Wire.h>

RTC_DS1307 init_rtc();
DateTime get_datetime(RTC_DS1307 rtc);

#endif
