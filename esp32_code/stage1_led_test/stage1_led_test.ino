/*
 * Hostel Power - Beginner Edition (Stage 1)
 * Goal: Make one LED glow and blink on your ESP32 before adding Wi-Fi or the fan.
 *
 * Wiring:
 *   ESP32 GPIO 26 -> 220 ohm resistor -> LED long leg (+ Anode)
 *   LED short leg (- Cathode) -> ESP32 GND
 *   (This also blinks the blue onboard LED on GPIO 2 so you can test right away!)
 */

const int LIGHT_PIN = 26;
const int ONBOARD_LED_PIN = 2;

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(ONBOARD_LED_PIN, OUTPUT);
  Serial.println("Stage 1 started: LED blink test");
}

void loop() {
  digitalWrite(LIGHT_PIN, HIGH);
  digitalWrite(ONBOARD_LED_PIN, HIGH);
  Serial.println("Room Light LED: ON");
  delay(1000);

  digitalWrite(LIGHT_PIN, LOW);
  digitalWrite(ONBOARD_LED_PIN, LOW);
  Serial.println("Room Light LED: OFF");
  delay(1000);
}
