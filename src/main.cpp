#include "framework.h"
#include <Arduino.h>

// --- Wi-Fi Configuration ---
#define WIFI_SSID "Pogo"
#define WIFI_PASS "12345678"

// --- USER CONFIGURATION (ESPHome-Style Declaration) ---
// Add, remove, or modify devices in this list. Pin setup and server routes will
// adapt automatically!
Peripheral devicesConfig[] = {
    {"Status LED (PWM)", TYPE_LED, 2, true, false, 128},
    {"Built-in LED", TYPE_LED, 5, true, false, 0},
    {"Relay Control", TYPE_RELAY, 18, false, false, 0},
    {"Fan Speed (PWM)", TYPE_FAN, 5, true, false, 100},
    {"Garage Switch", TYPE_SWITCH, 19, false, false, 0},
    {"User Button", TYPE_BUTTON, 4, false, false, 0},
    {"Motion Sensor", TYPE_SENSOR, 12, false, false, 0}};

void setup() {
  // Initialize the dynamic framework. Array size is automatically inferred!
  initFramework(devicesConfig, WIFI_SSID, WIFI_PASS);
}

void loop() {
  // Poll clients and connection status
  runFrameworkLoop();
  delay(2); // yield to RTOS scheduler
}
