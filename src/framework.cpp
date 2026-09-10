#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "framework.h"
#include "wifi_setup.h"
#include "api_handlers.h"
#include "peripheral.h"
#include "config.h"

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
    if (devices[i].type == TYPE_ACCELEROMETER) {
      bool connX = detectConnection(devices[i].pin);
      bool connY = (devices[i].pinY == -1 || detectConnection(devices[i].pinY));
      bool connZ = (devices[i].pinZ == -1 || detectConnection(devices[i].pinZ));
      devices[i].isConnected = connX && connY && connZ;
    } else if (devices[i].type == TYPE_SONAR) {
      bool connTrig = detectConnection(devices[i].pin);
      bool connEcho = (devices[i].pinY == -1 || detectConnection(devices[i].pinY));
      devices[i].isConnected = connTrig && connEcho;
    } else {
      devices[i].isConnected = detectConnection(devices[i].pin);
    }

    if (devices[i].type == TYPE_ACCELEROMETER) {
      pinMode(devices[i].pin, INPUT);
      if (devices[i].pinY != -1) pinMode(devices[i].pinY, INPUT);
      if (devices[i].pinZ != -1) pinMode(devices[i].pinZ, INPUT);
      
      devices[i].accX = analogRead(devices[i].pin);
      if (devices[i].pinY != -1) devices[i].accY = analogRead(devices[i].pinY);
      if (devices[i].pinZ != -1) devices[i].accZ = analogRead(devices[i].pinZ);
    } else if (devices[i].type == TYPE_SONAR) {
      pinMode(devices[i].pin, OUTPUT);
      if (devices[i].pinY != -1) pinMode(devices[i].pinY, INPUT);
      devices[i].distance = 0;
    } else if (devices[i].type == TYPE_BUTTON || devices[i].type == TYPE_SENSOR) {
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

    if (devices[i].type == TYPE_ACCELEROMETER) {
      Serial.printf("Initialized Accelerometer: %s (Pins X/Y/Z: %d/%d/%d, Connected: %s)\n", 
                    devices[i].label.c_str(), devices[i].pin, devices[i].pinY, devices[i].pinZ,
                    devices[i].isConnected ? "YES" : "NO (Floating)");
    } else if (devices[i].type == TYPE_SONAR) {
      Serial.printf("Initialized Sonar: %s (Pins Trig/Echo: %d/%d, Connected: %s)\n", 
                    devices[i].label.c_str(), devices[i].pin, devices[i].pinY,
                    devices[i].isConnected ? "YES" : "NO (Floating)");
    } else {
      Serial.printf("Initialized Device: %s (Type: %d, Pin: %d, Connected: %s)\n", 
                    devices[i].label.c_str(), devices[i].type, devices[i].pin,
                    devices[i].isConnected ? "YES" : "NO (Floating)");
    }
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

  // Poll accelerometer every 30ms for smooth real-time response with Exponential Moving Average (EMA) filtering
  static unsigned long lastAccelPoll = 0;
  if (millis() - lastAccelPoll >= 30) {
    lastAccelPoll = millis();
    for (int i = 0; i < deviceCount; i++) {
      if (devices[i].type == TYPE_ACCELEROMETER) {
        float alpha = 0.15f; // Filter coefficient (0.0 to 1.0). Smaller is smoother.
        int rawX = analogRead(devices[i].pin);
        // Only apply change if difference is at least deadband points
        if (abs(rawX - devices[i].accX) >= devices[i].deadband) {
          devices[i].accX = (int)(alpha * rawX + (1.0f - alpha) * devices[i].accX);
        }

        if (devices[i].pinY != -1) {
          int rawY = analogRead(devices[i].pinY);
          if (abs(rawY - devices[i].accY) >= devices[i].deadband) {
            devices[i].accY = (int)(alpha * rawY + (1.0f - alpha) * devices[i].accY);
          }
        }
        if (devices[i].pinZ != -1) {
          int rawZ = analogRead(devices[i].pinZ);
          if (abs(rawZ - devices[i].accZ) >= devices[i].deadband) {
            devices[i].accZ = (int)(alpha * rawZ + (1.0f - alpha) * devices[i].accZ);
          }
        }
      }
    }
  }

  // Poll sonar sensors every 200ms
  static unsigned long lastSonarPoll = 0;
  if (millis() - lastSonarPoll >= 200) {
    lastSonarPoll = millis();
    for (int i = 0; i < deviceCount; i++) {
      if (devices[i].type == TYPE_SONAR) {
        int trig = devices[i].pin;
        int echo = devices[i].pinY;
        if (echo != -1) {
          digitalWrite(trig, LOW);
          delayMicroseconds(2);
          digitalWrite(trig, HIGH);
          delayMicroseconds(10);
          digitalWrite(trig, LOW);
          
          long duration = pulseIn(echo, HIGH, 20000); // 20ms timeout (~3.4m range limit)
          if (duration == 0) {
            devices[i].distance = -1; // Out of range or disconnected
          } else {
            devices[i].distance = (int)(duration * 0.0343 / 2.0);
          }
        }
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
