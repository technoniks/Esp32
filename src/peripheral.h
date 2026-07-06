#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include <Arduino.h>

enum PeripheralType {
  TYPE_LED = 0,
  TYPE_RELAY = 1,
  TYPE_SWITCH = 2,
  TYPE_FAN = 3,
  TYPE_BUTTON = 4,
  TYPE_BUZZER = 5,
  TYPE_SENSOR = 6
};

struct Peripheral {
  String id;
  String label;
  PeripheralType type;
  int pin;
  bool pwm;
  bool state;
  int pwmValue;
  bool isConnected; // Cached diagnostic result

  // Parameterized constructor (omits ID to allow automatic UUID generation)
  Peripheral(String lbl, PeripheralType t, int p, bool pw = false, bool st = false, int val = 0)
      : id(""), label(lbl), type(t), pin(p), pwm(pw), state(st), pwmValue(val), isConnected(false) {}

  // Default constructor
  Peripheral()
      : id(""), label(""), type(TYPE_LED), pin(0), pwm(false), state(false), pwmValue(0), isConnected(false) {}
};

// Access the global peripheral state pointers managed by the framework
extern Peripheral* devices;
extern int deviceCount;

// Writes state logic/PWM duty cycle to the hardware GPIO pin
void updatePhysicalHardware(Peripheral& dev);

// Checks if a peripheral is connected to a GPIO pin
bool detectConnection(int pin);

// Generates an RFC 4122 version 4 compliant UUID using ESP32 hardware entropy
String generateUUID();

#endif // PERIPHERAL_H
