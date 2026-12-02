/*
 * Hostel Power - Beginner Edition (Room A-193)
 * Stage 2: Phone Wi-Fi Control for LED (Light) + 5V Relay Mini Fan
 *
 * Wiring:
 *   Light LED (+ via 220 ohm resistor) -> GPIO 26 (also mirrors onboard LED GPIO 2)
 *   Fan 5V Relay IN                    -> GPIO 27
 *   Relay VCC -> VIN (5V), Relay GND -> GND
 *
 * How to test:
 *   1. Upload to ESP32 in Arduino IDE
 *   2. Connect phone Wi-Fi to: HostelPower-A193  (Password: PrabiA193)
 *   3. Open http://192.168.4.1 in your phone browser
 */

#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "HostelPower-A193";
const char* AP_PASS = "PrabiA193";

const int LIGHT_PIN = 26;
const int ONBOARD_LED_PIN = 2;
const int FAN_PIN = 27;

// Most 5V blue relay modules switch ON with LOW.
// If your fan turns ON when app says OFF, change true to false.
const bool RELAY_ACTIVE_LOW = true;

bool lightOn = false;
bool fanOn = false;

WebServer server(80);

void applyOutputs() {
  digitalWrite(LIGHT_PIN, lightOn ? HIGH : LOW);
  digitalWrite(ONBOARD_LED_PIN, lightOn ? HIGH : LOW);
  int fanLevel = RELAY_ACTIVE_LOW ? (fanOn ? LOW : HIGH) : (fanOn ? HIGH : LOW);
  digitalWrite(FAN_PIN, fanLevel);
}

void sendCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void sendStatusJson() {
  sendCors();
  String json = "{\"room\":\"A-193\",\"light\":" + String(lightOn ? "true" : "false") +
                ",\"fan\":" + String(fanOn ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Hostel Power - A-193</title>
<style>
body{font-family:system-ui,sans-serif;background:#f3f6fc;color:#17233d;margin:0;padding:16px}
.wrap{max-width:460px;margin:auto}
.hero{background:linear-gradient(120deg,#151d46,#3f53a0);color:#fff;padding:22px;border-radius:20px;margin-bottom:14px}
.hero h1{margin:4px 0 4px;font-size:1.6rem}.ey{font-size:.7rem;letter-spacing:.14em;color:#bfcaff;font-weight:700}
.card{background:#fff;border:1px solid #e1e8f3;border-radius:18px;padding:16px;margin-bottom:12px}
.top{display:flex;justify-content:space-between;align-items:center;margin-bottom:10px}
.badge{padding:4px 12px;border-radius:99px;font-weight:800;font-size:.82rem;background:#eef2f7}
.on{background:#d1fae5;color:#065f46}
.row{display:grid;grid-template-columns:1fr 1fr;gap:8px}
button{padding:13px;border:0;border-radius:12px;font-weight:700;font-size:.95rem;cursor:pointer;background:#eef2f7;color:#17233d}
button.pri{background:#5658d9;color:#fff}
button.dng{width:100%;background:#d64d63;color:#fff;margin-top:6px}
</style></head><body><div class="wrap">
<div class="hero"><div class="ey">HOSTEL POWER · ROOM A-193</div><h1>Control Panel</h1><div>Connected to ESP32</div></div>
<div class="card"><div class="top"><b>Room Light</b><span id="ls" class="badge">OFF</span></div>
<div class="row"><button class="pri" onclick="cmd('/api/light?state=on')">Light ON</button><button onclick="cmd('/api/light?state=off')">Light OFF</button></div></div>
<div class="card"><div class="top"><b>Room Fan</b><span id="fs" class="badge">OFF</span></div>
<div class="row"><button class="pri" onclick="cmd('/api/fan?state=on')">Fan ON</button><button onclick="cmd('/api/fan?state=off')">Fan OFF</button></div></div>
<button class="dng" onclick="cmd('/api/alloff')">BOTH OFF</button>
</div><script>
async function cmd(u){const r=await fetch(u);const d=await r.json();upd(d);}
function upd(d){
  ls.textContent=d.light?'ON':'OFF';ls.className='badge'+(d.light?' on':'');
  fs.textContent=d.fan?'ON':'OFF';fs.className='badge'+(d.fan?' on':'');
}
cmd('/api/status');setInterval(()=>cmd('/api/status'),3000);
</script></body></html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(ONBOARD_LED_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  applyOutputs();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("HostelPower-A193 IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", INDEX_HTML); });
  server.on("/api/status", HTTP_OPTIONS, []() { sendCors(); server.send(204); });
  server.on("/api/status", HTTP_GET, sendStatusJson);
  server.on("/api/light", HTTP_OPTIONS, []() { sendCors(); server.send(204); });
  server.on("/api/light", HTTP_GET, []() {
    String s = server.arg("state");
    if (s == "on") lightOn = true;
    else if (s == "off") lightOn = false;
    applyOutputs();
    sendStatusJson();
  });
  server.on("/api/fan", HTTP_OPTIONS, []() { sendCors(); server.send(204); });
  server.on("/api/fan", HTTP_GET, []() {
    String s = server.arg("state");
    if (s == "on") fanOn = true;
    else if (s == "off") fanOn = false;
    applyOutputs();
    sendStatusJson();
  });
  server.on("/api/alloff", HTTP_OPTIONS, []() { sendCors(); server.send(204); });
  server.on("/api/alloff", HTTP_GET, []() {
    lightOn = false;
    fanOn = false;
    applyOutputs();
    sendStatusJson();
  });
  server.begin();
}

void loop() {
  server.handleClient();
}
