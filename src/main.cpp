#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <secrets.h>

WebServer clareeeeeserver(80);
bool lightIsOn = false;
String myNetwork = "";
String myPage(){
  return  R"====(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>My ESP32 Setup</title>
<style>
  body { font-family: -apple-system, Arial, sans-serif; background:#f2f4f7; margin:0; padding:20px; color:#222; }
  h2 { margin-top:0; }
  .row-cards { display:flex; gap:16px; flex-wrap:wrap; }
  .card {
    background:#fff; border-radius:12px; padding:16px;
    box-shadow:0 2px 6px rgba(0,0,0,0.08); box-sizing:border-box;
  }
  .row-cards .card { flex:1 1 0; min-width:220px; }
  .card.full { width:100%; margin-top:16px; box-sizing:border-box; }
  button { border:none; border-radius:8px; padding:10px 16px; font-size:15px; cursor:pointer; }
  .btn-primary { background:#3b82f6; color:#fff; width:100%; margin-top:6px; }
  .btn-scan { background:#10b981; color:#fff; width:100%; }
  .btn-toggle { background:#e5e7eb; color:#111; flex-shrink:0; }
  .btn-toggle.on { background:#22c55e; color:#fff; }
  input[type=text], input[type=password] {
    width:100%; padding:10px; margin:6px 0; box-sizing:border-box;
    border:1px solid #ccc; border-radius:8px; font-size:15px;
  }
  ul#wifiList { list-style:none; padding:0; margin:10px 0 0; max-height:200px; overflow-y:auto; }
  ul#wifiList li {
    padding:8px; border-bottom:1px solid #eee; cursor:pointer; display:flex; justify-content:space-between; font-size:13px;
  }
  ul#wifiList li:hover { background:#f0f7ff; }
  .row { display:flex; justify-content:space-between; align-items:center; padding:4px 0; font-size:14px; gap:12px; }
  .row span:first-child { color:#666; }
  .status { font-size:13px; color:#666; margin-top:6px; }
  label { font-size:14px; color:#444; }
</style>
</head>
<body>
  <h2>Clare's ESP32 Setup</h2>

  <div class="row-cards">
    <div class="card">
      <div class="row"><label>Light</label>
        <button id="lightBtn" class="btn-toggle" onclick="flipLight()">On/Off</button>
      </div>
      <input type="text" id="wifiName" placeholder="Network name (SSID)">
      <input type="password" id="wifiPass" placeholder="Password">
      <button class="btn-primary" onclick="sendWifi()">Send</button>
      <div class="status" id="sendMsg"></div>
    </div>

    <div class="card">
      <button class="btn-scan" onclick="findWifi()">Scan me</button>
      <ul id="wifiList"></ul>
    </div>
  </div>

  <div class="card full">
    <h3 style="margin-top:0;">ESP Information</h3>
    <div id="espDetails">Loading…</div>
  </div>


</body>
</html>
)====";

}

const  char* ssid= "ANITAB LAB";
const  char* password= "Akirachix@2011";
const int LED_PIN = 2;


void handleRoot(){
  clareeeeeserver.send(200, "text/html",myPage());
}

void showPage() {
  clareeeeeserver.send(200, "text/html", myPage());
}

void handleLight(){
digitalWrite (2, HIGH);
clareeeeeserver.sendHeader("location", "/");
clareeeeeserver.send(303);
}


void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  while(
WiFi.status ()
!= WL_CONNECTED
){
Serial.println("connecting");
delay(1000);
}
Serial.println("connected");
Serial.print(WiFi.localIP());

clareeeeeserver.on("/", handleRoot);
clareeeeeserver.begin();

clareeeeeserver.on("/on",handleLight);
}



void loop() {
  clareeeeeserver.handleClient();
}

