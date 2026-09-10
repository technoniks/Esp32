#include "peripheral.h"
#include <esp_mac.h>

void updatePhysicalHardware(Peripheral& dev) {
  if (dev.type == TYPE_BUTTON || dev.type == TYPE_SENSOR) {
    pinMode(dev.pin, INPUT_PULLUP);
    return;
  }

  if (dev.type == TYPE_ACCELEROMETER) {
    pinMode(dev.pin, INPUT);
    if (dev.pinY != -1) pinMode(dev.pinY, INPUT);
    if (dev.pinZ != -1) pinMode(dev.pinZ, INPUT);
    return;
  }

  if (dev.type == TYPE_SONAR) {
    pinMode(dev.pin, OUTPUT);
    if (dev.pinY != -1) pinMode(dev.pinY, INPUT);
    return;
  }

  if (dev.pwm) {
    // analogWrite on ESP32 dynamically sets up and re-attaches the LEDC channel
    analogWrite(dev.pin, dev.state ? dev.pwmValue : 0);
  } else {
    pinMode(dev.pin, OUTPUT);
    digitalWrite(dev.pin, dev.state ? HIGH : LOW);
  }
}

bool detectConnection(int pin) {
  // ESP32 input-only pins (34-39) do not support output mode.
  // Attempting to drive them as OUTPUT triggers hardware errors; we assume they are connected.
  if (pin >= 34 && pin <= 39) {
    return true;
  }

  // Disable any strapping registers/pulls first
  gpio_pullup_dis((gpio_num_t)pin);
  gpio_pulldown_dis((gpio_num_t)pin);

  // --- Test A: Drive HIGH, then check if it stays HIGH (floating) or decays (GND load) ---
  pinMode(pin, OUTPUT);
  digitalWrite(pin, HIGH);
  delayMicroseconds(2);
  
  pinMode(pin, INPUT); // High-impedance, no pulls
  gpio_pullup_dis((gpio_num_t)pin);
  gpio_pulldown_dis((gpio_num_t)pin);
  delayMicroseconds(20); // 20 µs is perfect for external loads to pull it down, while floating pins retain state
  int testA = digitalRead(pin);

  // --- Test B: Drive LOW, then check if it stays LOW (floating) or rises (VCC load) ---
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  delayMicroseconds(2);

  pinMode(pin, INPUT); // High-impedance, no pulls
  gpio_pullup_dis((gpio_num_t)pin);
  gpio_pulldown_dis((gpio_num_t)pin);
  delayMicroseconds(20);
  int testB = digitalRead(pin);

  // Restore input mode
  pinMode(pin, INPUT);

  // Signature:
  // - Floating: testA == HIGH && testB == LOW
  // - Connected: any other signature (clamped to GND or VCC)
  bool isFloating = (testA == HIGH && testB == LOW);
  
  Serial.printf("Diagnostic [GPIO %d]: TestA=%d, TestB=%d -> %s\n", 
                pin, testA, testB, isFloating ? "FLOATING" : "CONNECTED");

  return !isFloating;
}

String generateUUID() {
  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  
  // Seed using a blend of the unique hardware MAC address and the microsecond timer
  uint32_t seed = micros();
  for (int i = 0; i < 6; i++) {
    seed ^= ((uint32_t)mac[i] << (i * 4));
  }
  randomSeed(seed);

  char uuid[37];
  snprintf(uuid, sizeof(uuid), "%08lx-%04lx-4%03lx-%04lx-%02x%02x%02x%02x%02x%02x",
           (unsigned long)random(0, 0xFFFFFFFF),
           (unsigned long)random(0, 0xFFFF),
           (unsigned long)random(0, 0x0FFF),
           (unsigned long)(random(0, 0x3FFF) | 0x8000),
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(uuid);
}
