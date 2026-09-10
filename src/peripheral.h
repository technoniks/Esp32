#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include <Arduino.h>
#include "config.h"

enum PeripheralType {
  TYPE_LED = 0,
  TYPE_RELAY = 1,
  TYPE_SWITCH = 2,
  TYPE_FAN = 3,
  TYPE_BUTTON = 4,
  TYPE_BUZZER = 5,
  TYPE_SENSOR = 6,
  TYPE_ACCELEROMETER = 7,
  TYPE_SONAR = 8
};

struct Peripheral {
  String id;
  String label;
  PeripheralType type;
  int pin; // acts as pinX or Trig
  int pinY; // acts as pinY or Echo
  int pinZ;
  bool pwm;
  bool state;
  int pwmValue;
  bool isConnected; // Cached diagnostic result
  int accX;
  int accY;
  int accZ;
  int deadband;
  int distance;

  // Parameterized constructor for standard/single-pin devices
  Peripheral(String lbl, PeripheralType t, int p, bool pw = false, bool st = false, int val = 0)
      : id(""), label(lbl), type(t), pin(p), pinY(-1), pinZ(-1), pwm(pw), state(st), pwmValue(val), isConnected(false), accX(0), accY(0), accZ(0), deadband(ACCEL_DEADBAND), distance(0) {}

  // Parameterized constructor for 3-axis devices (accelerometer)
  Peripheral(String lbl, PeripheralType t, int pX, int pY, int pZ)
      : id(""), label(lbl), type(t), pin(pX), pinY(pY), pinZ(pZ), pwm(false), state(false), pwmValue(0), isConnected(false), accX(0), accY(0), accZ(0), deadband(ACCEL_DEADBAND), distance(0) {}

  // Parameterized constructor for 2-pin devices (sonar)
  Peripheral(String lbl, PeripheralType t, int trigP, int echoP)
      : id(""), label(lbl), type(t), pin(trigP), pinY(echoP), pinZ(-1), pwm(false), state(false), pwmValue(0), isConnected(false), accX(0), accY(0), accZ(0), deadband(0), distance(0) {}

  // Default constructor
  Peripheral()
      : id(""), label(""), type(TYPE_LED), pin(0), pinY(-1), pinZ(-1), pwm(false), state(false), pwmValue(0), isConnected(false), accX(0), accY(0), accZ(0), deadband(ACCEL_DEADBAND), distance(0) {}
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
