#include "real_time_clock_abstraction.h"
#include <Arduino.h>  // Include Arduino core for Serial and other functions
#include <TimeLib.h>

#define ESP_WIFI_SEND_MODULE Serial2


// Setup the RTC and initialize Serial communication
void setup_rtc() {
    setSyncProvider(getTeensy3Time);
    if (timeStatus() != timeSet) {
        Serial.println("Unable to sync with the RTC");
    } else {
        Serial.println("RTC has set the system time");
    }
}

// Main loop for RTC functionality
String get_time() {
    if (Serial.available()) {
        time_t t = processSyncMessage();
        if (t != 0) {
            Teensy3Clock.set(t); // Set the RTC
            setTime(t);
        }
    }
    return digitalClockDisplay();
}

// Get time from Teensy 3 RTC
time_t getTeensy3Time() {
    return Teensy3Clock.get();
}

// Process time sync messages from the serial port
unsigned long processSyncMessage() {
    unsigned long pctime = 0L;
    const unsigned long DEFAULT_TIME = 1357041600; // Jan 1 2013

    if (Serial.find(TIME_HEADER)) {
        pctime = Serial.parseInt();
        if (pctime >= DEFAULT_TIME) { // Check if the time is valid
            return pctime;
        }
    }
    return 0L; // Return 0 to indicate that the time is not valid
}

// Display digital clock in Serial Monitor
String digitalClockDisplay() {
    return getDigits(hour(), true) + getDigits(minute(), false) + getDigits(second(), false);
}

// Print utility for leading zeros and colon
String getDigits(int digits, bool is_hour) {
    String time;
    if (!is_hour){
      time += ":";      
  }
    if (digits < 10) {
        time += "0";      
    }
    time += String(digits);
  return time;
}
