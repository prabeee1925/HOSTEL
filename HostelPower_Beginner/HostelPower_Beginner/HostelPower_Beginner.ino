/*
  Hostel Power - Beginner Edition (Room A-193 demo)
  The ESP32 makes its own Wi-Fi and shows a control page.
  No internet and no Firebase needed.

  Light = LED on GPIO 23 (with 220 ohm resistor)
  Fan   = 5V relay module signal pin on GPIO 22
*/
#include <WiFi.h>
#include <WebServer.h>

// ---- Settings you can change ----
const char* AP_SSID = "HostelPower-A193";
const char* AP_PASS = "PrabiA193";      // must be 8+ characters
const int LIGHT_PIN = 23;
const int FAN_PIN   = 22;
const bool RELAY_ACTIVE_LOW = false;    // set true if your relay turns ON when the pin is LOW

WebServer server(80);
bool lightOn = false;
bool fanOn   = false;

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Room A-193</title>
<style>
body{font-family:Verdana,sans-serif;background:#f6f3ea;color:#1d2b24;margin:0;padding:16px;text-align:center}
h1{margin:6px 0}
.card{background:#fffdf7;border:2px solid #d9d3c2;border-radius:16px;padding:16px;margin:14px auto;max-width:420px}
.state{font-size:26px;font-weight:bold;margin:6px 0 12px}
.on{color:#c0392b}.off{color:#1f7a4d}
button{font-size:20px;font-weight:bold;padding:16px;margin:4px;width:44%;border:0;border-radius:12px;color:#fff;cursor:pointer}
.b-on{background:#c0392b}.b-off{background:#1f7a4d}
.all{width:92%;background:#1d2b24}
</style></head><body>
<h1>Room A-193</h1>
<div class="card"><div>Light</div><div class="state" id="ls">...</div>
<button class="b-on" onclick="go('/light/on')">Light ON</button>
<button class="b-off" onclick="go('/light/off')">Light OFF</button></div>
<div class="card"><div>Fan</div><div class="state" id="fs">...</div>
<button class="b-on" onclick="go('/fan/on')">Fan ON</button>
<button class="b-off" onclick="go('/fan/off')">Fan OFF</button></div>
<button class="all" onclick="go('/all/off')">BOTH OFF</button>
<p id="msg"></p>
<script>
function show(d){
  var l=document.getElementById('ls'),f=document.getElementById('fs');
  l.textContent=d.light?'ON':'OFF'; l.className='state '+(d.light?'on':'off');
  f.textContent=d.fan?'ON':'OFF';   f.className='state '+(d.fan?'on':'off');
  document.getElementById('msg').textContent='';
}
function go(p){
  fetch(p).then(function(r){return r.json();}).then(show)
  .catch(function(){document.getElementById('msg').textContent='Not connected to HostelPower-A193';});
}
go('/status'); setInterval(function(){go('/status');},3000);
</script></body></html>
)rawliteral";

void applyOutputs() {
  digitalWrite(LIGHT_PIN, lightOn ? HIGH : LOW);
  bool level = RELAY_ACTIVE_LOW ? !fanOn : fanOn;
  digitalWrite(FAN_PIN, level ? HIGH : LOW);
}

void sendStatus() {
  String json = "{\"light\":";
  json += lightOn ? "true" : "false";
  json += ",\"fan\":";
  json += fanOn ? "true" : "false";
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  applyOutputs();                       // start with everything OFF

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("Wi-Fi: ");  Serial.println(AP_SSID);
  Serial.print("Open: http://");  Serial.println(WiFi.softAPIP());   // 192.168.4.1

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/status", sendStatus);
  server.on("/light/on",  []() { lightOn = true;  applyOutputs(); sendStatus(); });
  server.on("/light/off", []() { lightOn = false; applyOutputs(); sendStatus(); });
  server.on("/fan/on",    []() { fanOn = true;    applyOutputs(); sendStatus(); });
  server.on("/fan/off",   []() { fanOn = false;   applyOutputs(); sendStatus(); });
  server.on("/all/off",   []() { lightOn = false; fanOn = false; applyOutputs(); sendStatus(); });
  server.begin();
}

void loop() {
  server.handleClient();
}
