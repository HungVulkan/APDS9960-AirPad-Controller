# APDS9960-AirPad-Controller
A small project in Measurement and Measurement Instruments subject (based on [Arduino-Game-Controller](https://github.com/evansachie/Arduino-Game-Controller))

## Subway Controller — ESP32 Gesture-Based BLE Game Controller
 
A gesture-controlled Bluetooth keyboard built with an **ESP32** and an **APDS9960** proximity/gesture sensor. It reads hand gestures (up, down, left, right) and translates them into arrow-key presses over Bluetooth Low Energy (BLE), letting you play swipe-based mobile games — such as *Subway Surfers* — by simply waving your hand instead of touching the screen.
## How It Works
 
1. The ESP32 initializes I2C communication with the APDS9960 sensor and starts a BLE HID keyboard service advertised as **"Subway Controller"**.
2. The sensor's onboard infrared LED emitter and photodiodes are configured to detect directional hand motion above the chip.
3. To improve gesture detection range and reliability, the firmware manually accesses the sensor's `CONFIG2` register (`0x90`) over I2C and boosts the IR LED drive current to its maximum level (LED Boost 300%), rather than relying solely on the default library settings.
4. In the main loop, each detected gesture (`UP`, `DOWN`, `LEFT`, `RIGHT`) is mapped to a corresponding arrow-key press/release sent via `BleKeyboard`, mimicking a real keyboard input on the connected phone or PC.

## Hardware
<img width="975" height="503" alt="image" src="https://github.com/user-attachments/assets/b580bc74-77f6-400a-9ba3-6d6bd6d7dc0a" />
<img width="767" height="466" alt="image" src="https://github.com/user-attachments/assets/fec4ebee-14fb-45c4-acf4-b63172400c2f" />

## Software / Libraries
 
- [`Arduino_APDS9960`](https://github.com/arduino-libraries/Arduino_APDS9960) — gesture, proximity, and color sensing driver
- [`ESP32-BLE-Keyboard`](https://github.com/T-vK/ESP32-BLE-Keyboard) — emulates a BLE HID keyboard from the ESP32
- `Wire.h` — I2C communication, also used for direct low-level register access to the sensor

## Key Features
 
- **Touch-free control**: play swipe-based games using only hand gestures.
- **Manual LED power boost**: directly manipulates the APDS9960's `CONFIG2` register to push IR LED drive current to 300%, improving gesture sensitivity and detection distance beyond default settings.
- **Configurable sensitivity**: gesture sensitivity threshold adjustable via `APDS.setGestureSensitivity()`.
- **Plug-and-play BLE pairing**: appears as a standard Bluetooth keyboard on any paired device — no special app or driver required.
## Setup
 
1. Wire the APDS9960 to the ESP32:
   - `SDA` → GPIO 21
   - `SCL` → GPIO 22
   - `VCC` → 3.3V, `GND` → GND
2. Install the required libraries in the Arduino IDE (`Arduino_APDS9960`, `ESP32-BLE-Keyboard`).
3. Flash the firmware to the ESP32.
4. On your phone/PC, pair with the Bluetooth device named **"Subway Controller"**.
5. Once connected, swipe your hand over the sensor (up, down, left, right) to send the corresponding arrow key.
## Notes
 
- Boosting the IR LED current improves range/sensitivity but also increases power draw — worth keeping in mind for battery-powered builds.
- Gesture sensitivity (`setGestureSensitivity`) may need tuning depending on ambient lighting and sensor mounting distance.
