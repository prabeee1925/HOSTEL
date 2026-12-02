# Hostel Power – Beginner Edition (Room A-193)
## Step-by-Step Wiring & Setup Guide

> **Safety First:** This prototype uses **3.3V / 5V low-voltage DC components only** (an LED + 5V mini DC fan). **Never** connect this circuit to 230V AC hostel wiring without a qualified electrician.

---

## 1. Parts List
1. **ESP32 Development Board** (30-pin or 38-pin DevKit) + USB data cable
2. **1x LED** (any color) + **1x 220Ω or 330Ω resistor** (represents **Room Light**)
3. **1x 5V Single-Channel Relay Module**
4. **1x 5V Mini DC Fan** (represents **Room Fan**)
5. **Breadboard** + **Jumper wires** (Male-to-Male & Male-to-Female)

---

## 2. Wiring Connections

### A. Room Light (LED + Resistor)
- **ESP32 `GPIO 26`** ➔ **220Ω Resistor** ➔ **LED Long Leg (`+` Anode)**
- **LED Short Leg (`-` Cathode)** ➔ **ESP32 `GND`**

*(Note: The code also mirrors the Light state to the ESP32 onboard blue LED on `GPIO 2`, so you can verify it even before attaching the external LED.)*

### B. Room Fan (5V Relay + 5V Mini Fan)
**Control side (ESP32 to Relay):**
- **ESP32 `GPIO 27`** ➔ **Relay `IN`**
- **ESP32 `VIN` (5V)** ➔ **Relay `VCC`**
- **ESP32 `GND`** ➔ **Relay `GND`**

**Load side (5V Power through Relay to Mini Fan):**
- **5V (`VIN`)** ➔ **Relay `COM`**
- **Relay `NO` (Normally Open)** ➔ **Mini Fan `+` (Red wire)**
- **Mini Fan `-` (Black wire)** ➔ **ESP32 `GND`**

---

## 3. Arduino IDE Setup (One-Time)
1. Install **Arduino IDE** on your laptop.
2. Open **File ➔ Preferences**, and in *Additional Boards Manager URLs* paste:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Tools ➔ Board ➔ Boards Manager**, search **esp32**, and install **esp32 by Espressif Systems**.
4. Plug in your ESP32 via USB and pick your board (e.g., **DOIT ESP32 DEVKIT V1**) and the active **COM port**.

---

## 4. Build in Two Easy Stages

### Stage 1: Test the LED First
1. Open `esp32_code/stage1_led_test/stage1_led_test.ino` in Arduino IDE.
2. Click **Upload**.
3. Your LED on `GPIO 26` (and the blue onboard LED) will blink ON/OFF every 1 second!

### Stage 2: Phone Wi-Fi Control
1. Open `esp32_code/hostel_power_a193/hostel_power_a193.ino` in Arduino IDE.
2. Click **Upload**.
3. On your phone, open Wi-Fi settings and connect to:
   - **Network (SSID):** `HostelPower-A193`
   - **Password:** `PrabiA193`
4. Open Chrome or Safari on your phone and go to: **`http://192.168.4.1`**
5. Test:
   - Tap **Light ON** ➔ LED glows.
   - Tap **Fan ON** ➔ Relay clicks & 5V fan spins.
   - Tap **BOTH OFF** ➔ Both turn off!

---

## 5. Common Beginner Troubleshooting
- **Fan runs when app says OFF (and stops when app says ON):**
  Your relay module is Active-HIGH instead of Active-LOW. Open `hostel_power_a193.ino`, change `const bool RELAY_ACTIVE_LOW = true;` to `false`, and upload again.
- **Phone says "No Internet" on `HostelPower-A193`:**
  That is normal! The ESP32 creates a local Wi-Fi hotspot without internet. If your phone asks "Stay connected?", tap **Yes / Keep Wi-Fi connection**.
- **Arduino IDE fails to upload ("Connecting........"):**
  Hold down the **BOOT** button on the ESP32 while clicking Upload until "Writing at 0x..." appears, then release it.
