#include <WiFi.h>
#include <WebServer.h>
#include "FS.h"
#include "SD_MMC.h"

// —— EDIT THESE ——
const char* WIFI_SSID = "Devansh";
const char* WIFI_PASS = "dev182005";
const char* LOG_FILE  = "/bmp_readings.txt";
const uint16_t HTTP_PORT = 80;
// ————————————

WebServer server(HTTP_PORT);

// ———— HTML + CSS + JS ————
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <title>ESP32‑CAM BMP Logger</title>
  <style>
    body { font-family: sans-serif; margin: 1rem; }
    h1 { font-size: 1.5rem; }
    #controls { margin-bottom: 1rem; }
    button { margin-right: .5rem; padding: .4rem .8rem; }
    pre { background:#f4f4f4; padding:1rem; height:300px; overflow:auto; }
  </style>
</head>
<body>
  <h1>📟 BMP280 Log Viewer</h1>
  <div id="controls">
    <button onclick="downloadLog()">Download Full Log</button>
    <button onclick="clearLog()">Clear Log</button>
    <button onclick="deleteLog()">Delete Log</button>
  </div>
  <pre id="liveLog">Loading…</pre>

<script>
const logPath = '/read';
async function fetchLog() {
  try {
    const res = await fetch(logPath + '?f=bmp_readings.txt');
    if (!res.ok) throw '';
    const txt = await res.text();
    document.getElementById('liveLog').textContent = txt;
  } catch(e) {
    document.getElementById('liveLog').textContent = 'Error loading log';
  }
}
function downloadLog() {
  window.location = '/download?f=bmp_readings.txt';
}
async function clearLog() {
  await fetch('/clear?f=bmp_readings.txt', { method:'POST' });
  fetchLog();
}
async function deleteLog() {
  await fetch('/delete?f=bmp_readings.txt', { method:'DELETE' });
  document.getElementById('liveLog').textContent = 'Log deleted.';
}
// initial & loop
fetchLog();
setInterval(fetchLog, 2000);
</script>
</body>
</html>
)rawliteral";
// ——————————————————

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleDownload() {
  if (!server.hasArg("f")) return server.send(400);
  String path = "/" + server.arg("f");
  if (!SD_MMC.exists(path)) return server.send(404);
  File file = SD_MMC.open(path, FILE_READ);
  server.streamFile(file, "text/plain");
  file.close();
}

void handleRead() {
  if (!server.hasArg("f")) return server.send(400);
  String path = "/" + server.arg("f");
  if (!SD_MMC.exists(path)) return server.send(404);
  File file = SD_MMC.open(path, FILE_READ);
  server.streamFile(file, "text/plain");
  file.close();
}

void handleClear() {
  if (!server.hasArg("f")) return server.send(400);
  String path = "/" + server.arg("f");
  if (SD_MMC.exists(path)) {
    // truncate by opening for WRITE and immediately closing
    File f = SD_MMC.open(path, FILE_WRITE);
    f.close();
  }
  server.send(200, "text/plain", "cleared");
}

void handleDelete() {
  if (!server.hasArg("f")) return server.send(400);
  String path = "/" + server.arg("f");
  if (SD_MMC.exists(path)) SD_MMC.remove(path);
  server.send(200, "text/plain", "deleted");
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  Serial.println("\n🟢 Booting Web‑SD Logger…");

  // 1) Mount SD
  if (!SD_MMC.begin()) {
    Serial.println("❌ SD_MMC.begin() failed");
    while (1) delay(1000);
  }
  // 2) Ensure log exists
  if (!SD_MMC.exists(LOG_FILE)) {
    File f = SD_MMC.open(LOG_FILE, FILE_WRITE);
    f.println("=== New Log Started ===");
    f.close();
  }

  // 3) Wi‑Fi
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting Wi‑Fi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(500);
  }
  Serial.println();
  Serial.print("➡️  IP = ");
  Serial.println(WiFi.localIP());

  // 4) Ser2 for BMP data
  Serial2.begin(9600, SERIAL_8N1, 16, -1);

  // 5) HTTP routes
  server.on("/",         HTTP_GET,     handleRoot);
  server.on("/download", HTTP_GET,     handleDownload);
  server.on("/read",     HTTP_GET,     handleRead);
  server.on("/clear",    HTTP_POST,    handleClear);
  server.on("/delete",   HTTP_DELETE,  handleDelete);
  server.begin();

  Serial.printf("🌐 HTTP server @ port %d\n", HTTP_PORT);
}

void loop() {
  server.handleClient();

  // 6) Append incoming BMP lines
  if (Serial2.available()) {
    String line = Serial2.readStringUntil('\n');
    File f = SD_MMC.open(LOG_FILE, FILE_APPEND);
    if (f) {
      f.println(line);
      f.close();
      Serial.print("Appended → "); Serial.println(line);
    }
  }
}
