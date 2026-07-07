#include <Wire.h>
#include <Arduino_APDS9960.h>
#include <BleKeyboard.h>
BleKeyboard bleKeyboard("Subway Controller", "ESP32", 100);
#define SDA_PIN 21
#define SCL_PIN 22
void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  bleKeyboard.begin();
  Serial.println("Đang khởi động BLE Keyboard...");
if (!APDS.begin()) {
    Serial.println("Error initializing APDS9960 sensor!");
    while (1);
  }
  Wire.beginTransmission(0x39);
  Wire.write(0x90);
  Wire.endTransmission();
  Wire.requestFrom(0x39, 1);
  if (Wire.available()) {
    uint8_t config2 = Wire.read();
    config2 &= 0xCF;
    config2 |= 0x30;
    Wire.beginTransmission(0x39);
    Wire.write(0x90);
    Wire.write(config2); 
    Wire.endTransmission();
    Serial.println("-> Đã kích hoạt LED Boost 300% thành công!");
  }
  APDS.setGestureSensitivity(75);
  APDS.setGestureSensitivity(75); 
  Serial.println("Ready! Hãy kết nối Bluetooth với 'Subway Controller'...");
}
void loop() {
  if (bleKeyboard.isConnected()) {
    if (APDS.gestureAvailable()) {
      int gesture = APDS.readGesture();
      switch (gesture) {
        case GESTURE_UP:
          sendKey(KEY_UP_ARROW);
          Serial.println("UP -> Nhảy");
          break;
        case GESTURE_DOWN:
          sendKey(KEY_DOWN_ARROW);
          Serial.println("DOWN -> Trượt");
          break;
        case GESTURE_LEFT:
          sendKey(KEY_LEFT_ARROW);
          Serial.println("LEFT -> Qua Trái");
          break;
        case GESTURE_RIGHT:
          sendKey(KEY_RIGHT_ARROW);
          Serial.println("RIGHT -> Qua Phải");
          break;
        default:
          break;
      }

    }

  }

}

void sendKey(uint8_t key) {
  bleKeyboard.press(key);
  delay(30); 
  bleKeyboard.release(key);
} 

