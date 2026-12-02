HOSTEL POWER - BEGINNER EDITION (Room A-193)

STEP 1  Install Arduino IDE (arduino.cc). 
STEP 2  File > Preferences > Additional boards manager URLs, add:
        https://espressif.github.io/arduino-esp32/package_esp32_index.json
        Then Tools > Board > Boards Manager > search "esp32" > Install.
STEP 3  Open HostelPower_Beginner/HostelPower_Beginner.ino
STEP 4  Tools > Board > "ESP32 Dev Module", choose your Port, click Upload.
        (If upload stalls, hold the BOOT button on the ESP32 while it says "Connecting".)
STEP 5  Tools > Serial Monitor (115200). You should see the Wi-Fi name and 192.168.4.1.

DEMO
  1. Phone Wi-Fi: HostelPower-A193   Password: PrabiA193
  2. Open http://192.168.4.1 in the browser (if the phone says "no internet", stay connected).
  3. Light ON -> LED glows. Fan ON -> fan runs. BOTH OFF -> both stop.

TIPS
  - Do stage 1 first: only the LED. Add the relay and fan after the LED works.
  - Fan runs when you press OFF and stops when you press ON? Change
    RELAY_ACTIVE_LOW to true in the code and upload again.
  - Everyone who joins the Wi-Fi sees the same buttons and the same status.
  - Anyone with the Wi-Fi password can control it. Change the password in the code.

LATER (future scope): occupancy tracking, automatic cutoff when all members leave,
current sensor, many rooms, Firebase link.
