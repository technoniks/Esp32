#include "api_handlers.h"
#include "peripheral.h"
#include "index_html.h"

void setupWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/config", HTTP_GET, handleConfig);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/control", HTTP_GET, handleControl);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("HTTP Web Server started.");
}

void handleRoot() {
  server.send(200, "text/html", index_html);
}

// 1. GET /api/config -> Returns the registered peripherals
void handleConfig() {
  String json = "[";
  for (int i = 0; i < deviceCount; i++) {
    json += "{";
    json += "\"id\":\"" + devices[i].id + "\",";
    json += "\"label\":\"" + devices[i].label + "\",";
    json += "\"type\":" + String((int)devices[i].type) + ",";
    json += "\"pin\":" + String(devices[i].pin) + ",";
    if (devices[i].type == TYPE_ACCELEROMETER) {
      json += "\"pinY\":" + String(devices[i].pinY) + ",";
      json += "\"pinZ\":" + String(devices[i].pinZ) + ",";
      json += "\"deadband\":" + String(devices[i].deadband) + ",";
    } else if (devices[i].type == TYPE_SONAR) {
      json += "\"pinY\":" + String(devices[i].pinY) + ",";
    }
    json += "\"pwm\":" + String(devices[i].pwm ? "true" : "false") + ",";
    json += "\"state\":" + String(devices[i].state ? "true" : "false") + ",";
    json += "\"value\":" + String(devices[i].pwmValue) + ",";
    json += "\"connected\":" + String(devices[i].isConnected ? "true" : "false");
    json += "}";
    if (i < deviceCount - 1) json += ",";
  }
  json += "]";
  server.send(200, "application/json", json);
}

// 2. GET /api/status -> Returns current live states
void handleStatus() {
  String json = "[";
  for (int i = 0; i < deviceCount; i++) {
    // Perform dynamic connection detection (takes ~10us, completely flicker-free)
    if (devices[i].type == TYPE_ACCELEROMETER) {
      bool connX = detectConnection(devices[i].pin);
      bool connY = (devices[i].pinY == -1 || detectConnection(devices[i].pinY));
      bool connZ = (devices[i].pinZ == -1 || detectConnection(devices[i].pinZ));
      devices[i].isConnected = connX && connY && connZ;

      pinMode(devices[i].pin, INPUT);
      if (devices[i].pinY != -1) pinMode(devices[i].pinY, INPUT);
      if (devices[i].pinZ != -1) pinMode(devices[i].pinZ, INPUT);
    } else if (devices[i].type == TYPE_SONAR) {
      bool connTrig = detectConnection(devices[i].pin);
      bool connEcho = (devices[i].pinY == -1 || detectConnection(devices[i].pinY));
      devices[i].isConnected = connTrig && connEcho;

      pinMode(devices[i].pin, OUTPUT);
      if (devices[i].pinY != -1) pinMode(devices[i].pinY, INPUT);
    } else {
      devices[i].isConnected = detectConnection(devices[i].pin);
      if (devices[i].type == TYPE_SWITCH || !devices[i].pwm) {
        pinMode(devices[i].pin, OUTPUT);
      }
      updatePhysicalHardware(devices[i]);
    }

    json += "{";
    json += "\"id\":\"" + devices[i].id + "\",";
    json += "\"state\":" + String(devices[i].state ? "true" : "false") + ",";
    json += "\"value\":" + String(devices[i].pwmValue) + ",";
    if (devices[i].type == TYPE_ACCELEROMETER) {
      json += "\"accX\":" + String(devices[i].accX) + ",";
      json += "\"accY\":" + String(devices[i].accY) + ",";
      json += "\"accZ\":" + String(devices[i].accZ) + ",";
      json += "\"deadband\":" + String(devices[i].deadband) + ",";
    } else if (devices[i].type == TYPE_SONAR) {
      json += "\"distance\":" + String(devices[i].distance) + ",";
    }
    json += "\"connected\":" + String(devices[i].isConnected ? "true" : "false");
    json += "}";
    if (i < deviceCount - 1) json += ",";
  }
  json += "]";
  server.send(200, "application/json", json);
}

// 3. GET /api/control?id=...&state=on/off&value=0-255 -> Controls a device
void handleControl() {
  if (!server.hasArg("id")) {
    server.send(400, "application/json", "{\"error\":\"Missing device id\"}");
    return;
  }

  String targetId = server.arg("id");
  int targetIdx = -1;
  for (int i = 0; i < deviceCount; i++) {
    if (devices[i].id == targetId) {
      targetIdx = i;
      break;
    }
  }

  if (targetIdx == -1) {
    server.send(404, "application/json", "{\"error\":\"Device not found\"}");
    return;
  }

  if (devices[targetIdx].type == TYPE_BUTTON || devices[targetIdx].type == TYPE_SENSOR || devices[targetIdx].type == TYPE_SONAR) {
    server.send(400, "application/json", "{\"error\":\"Device is read-only input\"}");
    return;
  }

  if (devices[targetIdx].type == TYPE_ACCELEROMETER && !server.hasArg("deadband")) {
    server.send(400, "application/json", "{\"error\":\"Device is read-only input\"}");
    return;
  }

  // Handle deadband change for accelerometer
  if (devices[targetIdx].type == TYPE_ACCELEROMETER && server.hasArg("deadband")) {
    int db = server.arg("deadband").toInt();
    if (db >= 0 && db <= 500) {
      devices[targetIdx].deadband = db;
    }
  }

  // Handle state change (on / off)
  if (server.hasArg("state")) {
    String stateArg = server.arg("state");
    if (stateArg == "on") {
      devices[targetIdx].state = true;
      if (devices[targetIdx].type == TYPE_LED && devices[targetIdx].pwmValue == 0) {
        devices[targetIdx].pwmValue = 128;
      }
    } else if (stateArg == "off") {
      devices[targetIdx].state = false;
    }
    updatePhysicalHardware(devices[targetIdx]);
  }

  // Handle value change (PWM brightness)
  if (server.hasArg("value")) {
    int val = server.arg("value").toInt();
    if (val >= 0 && val <= 255) {
      devices[targetIdx].pwmValue = val;
      if (val > 0) {
        devices[targetIdx].state = true;
      } else {
        devices[targetIdx].state = false;
      }
      updatePhysicalHardware(devices[targetIdx]);
    }
  }

  // Return updated status for single device
  String response = "{\"id\":\"" + devices[targetIdx].id + "\","
                    "\"state\":" + String(devices[targetIdx].state ? "true" : "false") + ","
                    "\"value\":" + String(devices[targetIdx].pwmValue) + ",";
  if (devices[targetIdx].type == TYPE_ACCELEROMETER) {
    response += "\"deadband\":" + String(devices[targetIdx].deadband) + ",";
  }
  response += "\"connected\":" + String(devices[targetIdx].isConnected ? "true" : "false") + "}";
  server.send(200, "application/json", response);
}

void handleNotFound() {
  server.send(404, "text/plain", "Not Found");
}
