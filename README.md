# ⚡ Smart Energy Meter with Remote Appliance Control

An ESP32-based IoT energy monitoring system that measures real-time **voltage**, **current**, **power**, and **energy consumption (kWh)**, calculates electricity cost, and allows remote control of two appliances via the **Blynk** mobile app.

---

## 🔧 Features

- 📊 Real-time monitoring of Voltage, Current, Power, and Energy (kWh)
- 💰 Automatic electricity cost calculation (₹6.5/kWh)
- 📱 Remote appliance control via Blynk app (2 relay channels)
- 🖥️ Dual 16×2 I2C LCD display (data + branding/status)
- 🔔 Buzzer feedback on relay toggle
- 💾 EEPROM-based energy data persistence (survives reboots)
- 🔄 OTA (Over-The-Air) firmware update support
- 🔁 Physical reset button to clear stored energy data
- 📶 WiFi RSSI display on secondary screen

---

## 🛠️ Hardware Required

| Component | Quantity |
|---|---|
| ESP32 Dev Board | 1 |
| ZMPT101B Voltage Sensor | 1 |
| ACS712 / SCT-013 Current Sensor | 1 |
| 16×2 I2C LCD (PCF8574, 0x27) | 2 |
| 5V Relay Module (2-channel) | 1 |
| Active Buzzer | 1 |
| Push Button | 1 |
| Connecting Wires, Enclosure | - |

---

## 📌 Pin Configuration

| Component | ESP32 Pin |
|---|---|
| Voltage Sensor (analog) | GPIO 35 |
| Current Sensor (analog) | GPIO 34 |
| LCD 1 SDA / SCL | GPIO 21 / 22 |
| LCD 2 SDA / SCL | GPIO 25 / 26 |
| Relay 1 | GPIO 32 |
| Relay 2 | GPIO 27 |
| Buzzer | GPIO 19 |
| Reset Button | GPIO 4 |

---

## 📲 Blynk Virtual Pins

| Virtual Pin | Function |
|---|---|
| V0 | Voltage (Vrms) |
| V1 | Current (Irms) |
| V2 | Power (Watts) |
| V3 | Energy (kWh) |
| V4 | Cost (₹) |
| V6 | Relay 1 Control |
| V7 | Relay 2 Control |

---

## 📦 Libraries Required

Install via Arduino Library Manager:

- `EmonLib` — Energy monitoring
- `BlynkSimpleEsp32` — Blynk IoT
- `LiquidCrystal_PCF8574` — I2C LCD
- `EEPROM` (built-in ESP32)
- `WiFi` (built-in ESP32)
- `ArduinoOTA` (built-in ESP32)

---

## ⚙️ Setup & Configuration

1. Clone this repository
2. Open `Smart_Energy_Meter.ino` in Arduino IDE
3. Install all required libraries
4. Update credentials in the code:
   ```cpp
   const char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
   const char ssid[] = "YOUR_WIFI_SSID";
   const char pass[] = "YOUR_WIFI_PASSWORD";
   ```
5. Adjust calibration values if needed:
   ```cpp
   const float vCalibration = 42.5;
   const float currCalibration = 1.80;
   ```
6. Select **ESP32 Dev Module** as the board
7. Flash the firmware and power the circuit

---

## 🔐 OTA Update

After initial flash, future updates can be pushed wirelessly:
- Device hostname: `IoT-Energy-Meter`
- OTA port: `3232`
- Use Arduino IDE → Ports → (network port) to upload OTA

---

## 👨‍💻 Team

| Name | Role |
|---|---|
| Nitish | Hardware & Circuit Design |
| Shivam | Firmware Development |
| Rajneesh | App Integration & Testing |

---

## 📄 License

This project is open-source under the [MIT License](LICENSE).

---

## ⭐ If you found this useful, please give the repo a star!
