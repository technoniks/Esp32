#include "framework.h"
#include <Arduino.h>

// --- Wi-Fi Configuration ---
#define WIFI_SSID "Pogo"
#define WIFI_PASS "12345678"

// --- USER CONFIGURATION (ESPHome-Style Declaration) ---
// Add, remove, or modify devices in this list. Pin setup and server routes will
// adapt automatically!
Peripheral devicesConfig[] = {
    // {"Green LED (PWM)", TYPE_LED, 2, false, false, 128},
    // {"Red LED", TYPE_LED, 4, false, false, 0},
    // {"Red (PWM)", TYPE_LED, 5, false, false, 100},
    // {"GPIO 18", TYPE_LED, 18, false, false, 0},
    // {"GPIO 19", TYPE_LED, 19, false, false, 0},
    // {"Yellow LED", TYPE_LED, 21, false, false, 0},
    // {"3-Axis Accelerometer", TYPE_ACCELEROMETER, 34, 35, 32},
    {"Ultrasonic Sonar", TYPE_SONAR, 34, 35}};

void setup() {
  // Initialize the dynamic framework. Array size is automatically inferred!
  initFramework(devicesConfig, WIFI_SSID, WIFI_PASS);
}

void loop() {
  // Poll clients and connection status
  runFrameworkLoop();
  delay(2); // yield to RTOS scheduler
}
