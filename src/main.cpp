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

<script>
function findWifi() {
  document.getElementById('wifiList').innerHTML = '<li>Scanning…</li>';
  fetch('/findwifi').then(r => r.json()).then(found => {
    const list = document.getElementById('wifiList');
    list.innerHTML = '';
    if (found.length === 0) { list.innerHTML = '<li>No networks found</li>'; return; }
    found.forEach(spot => {
      const item = document.createElement('li');
      item.innerHTML = '<span>' + spot.name + (spot.locked ? ' 🔒' : '') + '</span><span>' + spot.strength + ' dBm</span>';
      item.onclick = () => { document.getElementById('wifiName').value = spot.name; };
      list.appendChild(item);
    });
  });
}

function sendWifi() {
  const name = document.getElementById('wifiName').value;
  const pass = document.getElementById('wifiPass').value;
  const msg = document.getElementById('sendMsg');
  if (!name) { msg.textContent = 'Enter a network name first.'; return; }
  msg.textContent = 'Connecting…';
  fetch('/sendwifi', {
    method: 'POST',
    headers: {'Content-Type':'application/x-www-form-urlencoded'},
    body: 'name=' + encodeURIComponent(name) + '&pass=' + encodeURIComponent(pass)
  }).then(r => r.json()).then(result => {
    msg.textContent = result.itWorked ? ('Connected! Light is now ON. IP: ' + result.myIp)
                                       : 'Could not connect. Check password and try again.';
    getDetails();
  });
}

function flipLight() {
  fetch('/flipLight').then(r => r.json()).then(result => {
    const btn = document.getElementById('lightBtn');
    btn.classList.toggle('on', result.lightOn);
  });
}

function getDetails() {
  fetch('/details').then(r => r.json()).then(d => {
    document.getElementById('espDetails').innerHTML =
      '<div class="row"><span>Board</span><span>' + d.board + '</span></div>' +
      '<div class="row"><span>ID</span><span>' + d.id + '</span></div>' +
      '<div class="row"><span>Mode</span><span>' + d.mode + '</span></div>' +
      '<div class="row"><span>IP</span><span>' + d.myIp + '</span></div>' +
      '<div class="row"><span>Signal</span><span>' + d.strength + ' dBm</span></div>' +
      '<div class="row"><span>Awake for</span><span>' + d.awakeFor + 's</span></div>' +
      '<div class="row"><span>Light</span><span>' + (d.lightOn ? 'ON' : 'OFF') + '</span></div>';
    document.getElementById('lightBtn').classList.toggle('on', d.lightOn);
  });
}

getDetails();
setInterval(getDetails, 5000);
</script>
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

void findWifiSpots() {
  int howMany = WiFi.scanNetworks();
  String list = "[";
  for (int i = 0; i < howMany; i++) {
    if (i > 0) list += ",";
    list += "{\"name\":\"" + WiFi.SSID(i) + "\",";
    list += "\"strength\":" + String(WiFi.RSSI(i)) + ",";
    list += "\"locked\":" + String(WiFi.encryptionType(i) != WIFI_AUTH_OPEN ? "true" : "false") + "}";
  }
  list += "]";
  WiFi.scanDelete();
  clareeeeeserver.send(200, "application/json", list);
}

void connectToWifi() {
  String name = clareeeeeserver.arg("name");
  String pass = clareeeeeserver.arg("pass");

  WiFi.begin(name.c_str(), pass.c_str());
  unsigned long startTime = millis();
  bool itWorked = false;
  while (millis() - startTime < 12000) {
    if (WiFi.status() == WL_CONNECTED) { itWorked = true; break; }
    delay(200);
  }

  String myIp = itWorked ? WiFi.localIP().toString() : "";
  if (itWorked) {
    lightIsOn = true;
    digitalWrite(LED_PIN, HIGH);
    myNetwork = name;
  }

  String answer = "{\"itWorked\":" + String(itWorked ? "true" : "false") +
                   ",\"myIp\":\"" + myIp + "\"}";
  clareeeeeserver.send(200, "application/json", answer);
}

void flipTheLight() {
  lightIsOn = !lightIsOn;
  digitalWrite(LED_PIN, lightIsOn ? HIGH : LOW);
  clareeeeeserver.send(200, "application/json", String("{\"lightOn\":") + (lightIsOn ? "true" : "false") + "}");
}

void giveDetails() {
  String mode = (WiFi.getMode() == WIFI_AP) ? "Access Point" :
                (WiFi.status() == WL_CONNECTED ? "Connected" : "Not connected");
  String myIp = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  String answer = "{";
  answer += "\"board\":\"ESP32\",";
  answer += "\"id\":\"" + WiFi.macAddress() + "\",";
  answer += "\"mode\":\"" + mode + "\",";
  answer += "\"myIp\":\"" + myIp + "\",";
  answer += "\"strength\":" + String(WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0) + ",";
  answer += "\"awakeFor\":" + String(millis() / 1000) + ",";
  answer += "\"lightOn\":" + String(lightIsOn ? "true" : "false");
  answer += "}";
  clareeeeeserver.send(200, "application/json", answer);
}


void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  clareeeeeserver.on("/", showPage);
  clareeeeeserver.on("/findwifi", findWifiSpots);
  clareeeeeserver.on("/sendwifi", HTTP_POST, connectToWifi);
  clareeeeeserver.on("/flipLight", flipTheLight);
  clareeeeeserver.on("/details", giveDetails);
  clareeeeeserver.begin();
  Serial.println("Server started");
}

void loop() {
  clareeeeeserver.handleClient();
}

