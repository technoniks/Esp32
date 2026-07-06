#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "framework.h"
#include "wifi_setup.h"
#include "api_handlers.h"
#include "peripheral.h"

// Define the global peripheral state pointers declared in peripheral.h
Peripheral* devices = nullptr;
int deviceCount = 0;

// Central WebServer instance owned by the framework
WebServer server(80);

void initFramework(Peripheral* devList, int count, const char* wifiSSID, const char* wifiPassword) {
  // Bind framework state pointers to user configurations
  devices = devList;
  deviceCount = count;

  Serial.begin(115200);
  delay(100);
  Serial.println("\n--- ESPHome-Like Framework Starting ---");

  // Dynamically initialize all registered device pins
  for (int i = 0; i < deviceCount; i++) {
    // Auto-generate UUID if the ID is empty
    if (devices[i].id.length() == 0) {
      devices[i].id = generateUUID();
    }

    // Run diagnostics while pin is in default high-impedance input state
    devices[i].isConnected = detectConnection(devices[i].pin);

    if (devices[i].type == TYPE_BUTTON || devices[i].type == TYPE_SENSOR) {
      // Inputs: configure with pull-up by default for stable reading
      pinMode(devices[i].pin, INPUT_PULLUP);
      devices[i].state = (digitalRead(devices[i].pin) == LOW);
    } else {
      // Re-initialize as output only if not using PWM (analogWrite handles PWM routing)
      if (devices[i].type == TYPE_SWITCH || devices[i].type == TYPE_RELAY || devices[i].type == TYPE_BUZZER || !devices[i].pwm) {
        pinMode(devices[i].pin, OUTPUT);
      }
      updatePhysicalHardware(devices[i]);
    }

    Serial.printf("Initialized Device: %s (Type: %d, Pin: %d, Connected: %s)\n", 
                  devices[i].label.c_str(), devices[i].type, devices[i].pin,
                  devices[i].isConnected ? "YES" : "NO (Floating)");
  }

  // Setup Wi-Fi AP + Connection
  setupWiFi(wifiSSID, wifiPassword);

  // Setup Server endpoints
  setupWebServer();
}

void runFrameworkLoop() {
  server.handleClient();
  
  // Poll input devices (buttons, sensors) every 100ms
  static unsigned long lastInputPoll = 0;
  if (millis() - lastInputPoll >= 100) {
    lastInputPoll = millis();
    for (int i = 0; i < deviceCount; i++) {
      if (devices[i].type == TYPE_BUTTON || devices[i].type == TYPE_SENSOR) {
        devices[i].state = (digitalRead(devices[i].pin) == LOW);
      }
    }
  }
  
  static bool connected = false;
  if (WiFi.status() == WL_CONNECTED && !connected) {
    connected = true;
    Serial.println("\nConnected to STA Wi-Fi Network!");
    Serial.print("Local IP Address: ");
    Serial.println(WiFi.localIP());
  } else if (WiFi.status() != WL_CONNECTED && connected) {
    connected = false;
    Serial.println("\nDisconnected from STA Wi-Fi Network!");
  }
}
