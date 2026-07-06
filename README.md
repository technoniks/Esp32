# ESP32 Config-Driven IoT Framework

A lightweight, configuration-driven web dashboard framework for the ESP32 (similar to ESPHome). 

By declaring your hardware peripherals in a single C++ struct array in `main.cpp`, the framework automatically handles GPIO setup, REST API route binding, background polling, and dynamic rendering of HTML control cards on the webpage.

---

## How to Use

### 1. Declare Peripherals in `main.cpp`
To add, remove, or modify devices, edit the `devices` configuration array inside [main.cpp](file:///Users/niks/code/Projects/Esp32/src/main.cpp). You don't need to write any C++ route handlers, GPIO initialization code, or HTML components.

```cpp
Peripheral devices[] = {
  // { id, label, type, pin, enablePwm, initialState, initialPwmValue }
  { "led-status", "Status LED (PWM)", TYPE_LED, 4, true, false, 128 },
  { "led-built-in", "Built-in LED", TYPE_LED, 2, false, false, 0 },
  { "relay-switch", "Relay Control", TYPE_SWITCH, 18, false, false, 0 },
  { "fan-dimmer", "Fan Speed (PWM)", TYPE_LED, 5, true, false, 100 },
  { "garage-door", "Garage Switch", TYPE_SWITCH, 19, false, false, 0 }
};
```

#### Parameters:
- **`id`** (`String`): Unique identifier for the device (used in web API calls).
- **`label`** (`String`): Title displayed on the dashboard card.
- **`type`** (`PeripheralType`):
  - `TYPE_LED`: Renders a circular power icon card. Supports optional PWM brightness.
  - `TYPE_SWITCH`: Renders a toggle-switch card.
- **`pin`** (`int`): Physical ESP32 GPIO pin number.
- **`pwm`** (`bool`): Set to `true` to enable analog PWM output (available for `TYPE_LED` only).
- **`state`** (`bool`): Initial power state (`true` for ON, `false` for OFF).
- **`pwmValue`** (`int`): Initial PWM brightness value (`0-255`).

---

## Architecture

```mermaid
graph TD
    subgraph ESP32 (Backend)
        Config[C++ Configuration Array] -->|Dynamic Init| GPIO[GPIO Pins Configuration]
        Config -->|Auto-Generates| REST[REST APIs]
    end
    subgraph Browser (Frontend)
        UI[Dynamic HTML Engine] -->|1. Fetch Configuration| REST
        UI -->|2. Build Cards dynamically| Screen[Web Dashboard]
        Screen -->|3. Trigger Actions| REST
        Screen -->|4. Sync Status| REST
    end
```

### 1. REST API Endpoints
The framework exposes a unified REST API on Port 80:

- **`GET /api/config`**: Serves the active peripheral structural configurations.
  ```json
  [
    {"id":"led-status","label":"Status LED (PWM)","type":0,"pin":4,"pwm":true,"state":false,"value":128},
    {"id":"relay-switch","label":"Relay Control","type":1,"pin":18,"pwm":false,"state":false,"value":0}
  ]
  ```
- **`GET /api/status`**: Serves the live states of all peripherals. Used for background polling sync.
  ```json
  [
    {"id":"led-status","state":false,"value":128},
    {"id":"relay-switch","state":state,"value":0}
  ]
  ```
- **`GET /api/control?id=<id>&state=<on/off>&value=<0-255>`**: Updates the state of a specific peripheral and returns the updated status.
  ```json
  {"id":"led-status","state":true,"value":180}
  ```

### 2. Client UI (`index_html.h`)
The webpage [index_html.h](file:///Users/niks/code/Projects/Esp32/src/index_html.h) is served dynamically.
- It contains **zero hardcoded cards**.
- It fetches `/api/config` on load and uses a JavaScript builder (`ConfigDrivenDashboard`) to render cards, display pin names, and attach interaction listeners.
- Displays the active board IP at the top of the interface.
- Periodically polls `/api/status` every 5 seconds to sync values.

---

## Flashing & Uploading

Verify the build and upload the firmware to your ESP32 board using PlatformIO:

1. **Build Project**:
   ```bash
   pio run
   ```
2. **Upload Firmware**:
   ```bash
   pio run --target upload
   ```
3. **Open Page**:
   Connect to the AP network `ESP32-LED-Control` (Password: `12345678`), and navigate to `http://192.168.4.1` in your browser.
