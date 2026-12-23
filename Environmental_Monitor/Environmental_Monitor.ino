#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>
#include <WiFi.h>
#include <WebServer.h>

Adafruit_BME280 bme;
BH1750 lightMeter;

const char* ssid = "ESP32_Monitor";
const char* password = "Monitor123";

WebServer server(80);

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 Environmental Monitor</title>

<style>
* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 25px;
  background: #0f172a;
  color: #ffffff;
  font-family: Arial, sans-serif;
}

.container {
  max-width: 1000px;
  margin: auto;
}

header {
  margin-bottom: 30px;
}

h1 {
  margin-bottom: 8px;
  font-size: 28px;
}

.subtitle {
  color: #94a3b8;
}

.status {
  color: #4ade80;
  font-size: 14px;
  margin-top: 15px;
}

.grid {
  display: grid;
  grid-template-columns: repeat(2, 1fr);
  gap: 20px;
}

.card {
  background: #1e293b;
  padding: 25px;
  border-radius: 15px;
  border: 1px solid #334155;
}

.label {
  color: #94a3b8;
  font-size: 13px;
  letter-spacing: 1px;
}

.value {
  font-size: 36px;
  font-weight: bold;
  margin-top: 15px;
}

.unit {
  font-size: 16px;
  color: #94a3b8;
}

.temperature {
  border-top: 4px solid #fb923c;
}

.humidity {
  border-top: 4px solid #38bdf8;
}

.pressure {
  border-top: 4px solid #a78bfa;
}

.light {
  border-top: 4px solid #facc15;
}

.secondary {
  color: #94a3b8;
  margin-top: 10px;
}

.chart {
  background: #1e293b;
  margin-top: 25px;
  padding: 20px;
  border-radius: 15px;
  border: 1px solid #334155;
}

canvas {
  width: 100%;
  height: 220px;
}

select {
  background: #334155;
  color: white;
  border: none;
  padding: 10px;
  border-radius: 6px;
  margin-bottom: 15px;
}

footer {
  text-align: center;
  color: #64748b;
  font-size: 13px;
  margin-top: 30px;
  line-height: 1.8;
}

@media (max-width: 600px) {
  body {
    padding: 15px;
  }

  .grid {
    gap: 12px;
  }

  .card {
    padding: 15px;
  }

  .value {
    font-size: 25px;
  }

  h1 {
    font-size: 23px;
  }
}
</style>
</head>

<body>

<div class="container">

<header>
  <h1>Environmental Monitor</h1>
  <div class="subtitle">
    ESP32 Wireless IoT Monitoring System
  </div>
  <div class="status" id="status">
    Connecting...
  </div>
</header>

<div class="grid">

  <div class="card temperature">
    <div class="label">TEMPERATURE</div>
    <div class="value">
      <span id="temperature">--</span>
      <span class="unit">&deg;C</span>
    </div>
    <div class="secondary">
      <span id="fahrenheit">--</span> &deg;F
    </div>
  </div>

  <div class="card humidity">
    <div class="label">HUMIDITY</div>
    <div class="value">
      <span id="humidity">--</span>
      <span class="unit">%</span>
    </div>
    <div class="secondary">Relative humidity</div>
  </div>

  <div class="card pressure">
    <div class="label">PRESSURE</div>
    <div class="value">
      <span id="pressure">--</span>
      <span class="unit">hPa</span>
    </div>
    <div class="secondary">Atmospheric pressure</div>
  </div>

  <div class="card light">
    <div class="label">LIGHT INTENSITY</div>
    <div class="value">
      <span id="lux">--</span>
      <span class="unit">lx</span>
    </div>
    <div class="secondary">Ambient light</div>
  </div>

</div>

<div class="chart">

  <h2>Sensor History</h2>

  <select id="sensorSelect" onchange="drawChart()">
    <option value="temperature">Temperature</option>
    <option value="humidity">Humidity</option>
    <option value="pressure">Pressure</option>
    <option value="lux">Light Intensity</option>
  </select>

  <canvas id="historyChart"></canvas>

  <div class="secondary">
    Rolling history - up to 60 readings
  </div>

</div>

<footer>
  ESP32 Feather V2 | BME280 | BH1750
  <br>
  Local IP: 192.168.4.1
  <br>
  Last updated: <span id="updated">--</span>
</footer>

</div>

<script>

const history = {
  temperature: [],
  humidity: [],
  pressure: [],
  lux: []
};

const colors = {
  temperature: "#fb923c",
  humidity: "#38bdf8",
  pressure: "#a78bfa",
  lux: "#facc15"
};

const units = {
  temperature: "C",
  humidity: "%",
  pressure: "hPa",
  lux: "lx"
};

function drawChart() {

  const sensor =
    document.getElementById("sensorSelect").value;

  const data = history[sensor];

  const canvas =
    document.getElementById("historyChart");

  canvas.width = canvas.clientWidth;
  canvas.height = canvas.clientHeight;

  const ctx = canvas.getContext("2d");

  const width = canvas.width;
  const height = canvas.height;

  const left = 60;
  const right = 15;
  const top = 15;
  const bottom = 30;

  ctx.clearRect(0, 0, width, height);

  if (data.length < 2) {
    ctx.fillStyle = "#94a3b8";
    ctx.fillText("Collecting readings...", 20, 40);
    return;
  }

  let min = Math.min(...data);
  let max = Math.max(...data);

  if (min === max) {
    min -= 1;
    max += 1;
  }

  const padding = (max - min) * 0.1;

  min -= padding;
  max += padding;

  if (sensor === "lux") {
    min = Math.max(0, min);
  }
  
  ctx.font = "11px Arial";

  for (let i = 0; i <= 4; i++) {

    const y =
      top + i * (height - top - bottom) / 4;

    const value =
      max - i * (max - min) / 4;

    ctx.strokeStyle = "#334155";
    ctx.lineWidth = 1;

    ctx.beginPath();
    ctx.moveTo(left, y);
    ctx.lineTo(width - right, y);
    ctx.stroke();

    ctx.fillStyle = "#94a3b8";

    ctx.fillText(
      value.toFixed(2), 4, y + 4
    );
  }

  ctx.strokeStyle = colors[sensor];
  ctx.lineWidth = 2.5;

  ctx.beginPath();

  data.forEach((value, index) => {

    const x = left +
      index * (width - left - right) /
      (data.length - 1);

    const y = height - bottom -
      (value - min) / (max - min) *
      (height - top - bottom);

    if (index === 0) {
      ctx.moveTo(x, y);
    }
    else {
      ctx.lineTo(x, y);
    }

  });

  ctx.stroke();

  ctx.fillStyle = "#94a3b8";

  ctx.fillText(
    "Oldest", left, height - 8
  );

  ctx.fillText(
    "Latest", width - 45, height - 8
  );

  ctx.fillText(
    units[sensor], 4, height - 8
  );
}

async function updateData() {

  try {

    const response = await fetch("/data", {
      cache: "no-store"
    });

    if (!response.ok) {
      throw new Error("Connection failed");
    }

    const data = await response.json();

    for (const key of Object.keys(history)) {
      if (!Number.isFinite(data[key])) {
        throw new Error("Invalid sensor reading");
      }
    }

    document.getElementById("temperature")
      .textContent = data.temperature.toFixed(2);

    document.getElementById("fahrenheit")
      .textContent =
      (data.temperature * 9 / 5 + 32).toFixed(2);

    document.getElementById("humidity")
      .textContent = data.humidity.toFixed(2);

    document.getElementById("pressure")
      .textContent = data.pressure.toFixed(2);

    document.getElementById("lux")
      .textContent = data.lux.toFixed(2);

    for (const key of Object.keys(history)) {

      history[key].push(data[key]);

      if (history[key].length > 60) {
        history[key].shift();
      }
    }

    document.getElementById("status")
      .textContent = "● System Online";

    document.getElementById("status")
      .style.color = "#4ade80";

    document.getElementById("updated")
      .textContent = new Date().toLocaleTimeString();

    drawChart();

  }
  catch (error) {

    document.getElementById("status")
      .textContent = "● Connection or Sensor Error";

    document.getElementById("status")
      .style.color = "#f87171";
  }

  setTimeout(updateData, 2000);
}

window.addEventListener("resize", drawChart);

updateData();

</script>

</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

void handleData() {

  float temperature = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0;
  float lux = lightMeter.readLightLevel();

  if (!isfinite(temperature) ||
      !isfinite(humidity) ||
      !isfinite(pressure) ||
      !isfinite(lux) || lux < 0) {

    server.send(503, "application/json",
                "{\"error\":\"Invalid sensor reading\"}");
    return;
  }

  String json = "{";

  json += "\"temperature\":";
  json += String(temperature, 2);

  json += ",\"humidity\":";
  json += String(humidity, 2);

  json += ",\"pressure\":";
  json += String(pressure, 2);

  json += ",\"lux\":";
  json += String(lux, 2);

  json += "}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  Wire.begin();

  if (!bme.begin(0x77) && !bme.begin(0x76)) {
    Serial.println("BME280 not found!");

    while (1) {
      delay(1000);
    }
  }

  if (!lightMeter.begin()) {
    Serial.println("BH1750 not found!");

    while (1) {
      delay(1000);
    }
  }

  Serial.println("Sensors initialized successfully!");

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(ssid, password)) {
    Serial.println("WiFi setup failed!");

    while (1) {
      delay(1000);
    }
  }

  Serial.println("WiFi Access Point created!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Environmental Monitoring System Ready!");
}

void loop() {
  server.handleClient();
}

