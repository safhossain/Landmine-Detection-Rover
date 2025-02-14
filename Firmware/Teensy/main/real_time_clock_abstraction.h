#ifndef REAL_TIME_CLOCK_ABSTRACTION_H
#define REAL_TIME_CLOCK_ABSTRACTION_H

#include <TimeLib.h>
#include <Arduino.h>  // Include Arduino core for Serial and other functions


// Macro definitions
#define TIME_HEADER  "T"   // Header tag for serial time sync message

// Function prototypes
void setup_rtc();
String get_time();
String digitalClockDisplay();
time_t getTeensy3Time();
unsigned long processSyncMessage();
String getDigits(int digits);
String getMonth(int month_num);
String getSessionTimeStamp();

#endif // REAL_TIME_CLOCK_ABSTRACTION_H

