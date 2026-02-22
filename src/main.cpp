#include <WiFi.h>
#include <PubSubClient.h>
#include <PZEM004Tv30.h>
#include <WebServer.h>

#define RXD2 16
#define TXD2 17

PZEM004Tv30 pzem(Serial2, RXD2, TXD2);

// WiFi
const char* ssid = "MVT-TONY";
const char* password = "<tony0889>";

// MQTT
const char* mqtt_server = "192.168.0.11";
const char* mqtt_user = "esp32_sensor";
const char* mqtt_pass = "123";

WiFiClient espClient;
PubSubClient client(espClient);

// Web server
WebServer server(80);

// Variáveis globais (usadas por MQTT e Web)
float voltage, current, power, energy, frequency, pf;

/* ---------- HTML ---------- */
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <title>ESP32 Power Meter</title>
  <style>
    body { font-family: Arial; background: #111; color: #eee; text-align: center; }
    h1 { color: #00ffcc; }
    .box { font-size: 1.4em; margin: 10px; }
  </style>
</head>
<body>
  <h1>⚡ Power Meter ESP32</h1>
  <div class="box">Tensão: <span id="v">--</span> V</div>
  <div class="box">Corrente: <span id="i">--</span> A</div>
  <div class="box">Potência: <span id="p">--</span> W</div>
  <div class="box">Energia: <span id="e">--</span> kWh</div>
  <div class="box">Frequência: <span id="f">--</span> Hz</div>
  <div class="box">FP: <span id="pf">--</span></div>

<script>
setInterval(() => {
  fetch("/data")
    .then(r => r.json())
    .then(d => {
      document.getElementById("v").innerText = d.voltage.toFixed(1);
      document.getElementById("i").innerText = d.current.toFixed(3);
      document.getElementById("p").innerText = d.power.toFixed(1);
      document.getElementById("e").innerText = d.energy.toFixed(3);
      document.getElementById("f").innerText = d.frequency.toFixed(1);
      document.getElementById("pf").innerText = d.pf.toFixed(2);
    });
}, 1000);
</script>
</body>
</html>
)rawliteral";

/* ---------- Handlers ---------- */

void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

void handleData() {
  String json = "{";
  json += "\"voltage\":" + String(voltage) + ",";
  json += "\"current\":" + String(current) + ",";
  json += "\"power\":" + String(power) + ",";
  json += "\"energy\":" + String(energy) + ",";
  json += "\"frequency\":" + String(frequency) + ",";
  json += "\"pf\":" + String(pf);
  json += "}";

  server.send(200, "application/json", json);
}

/* ---------- Setup ---------- */

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_server, 1883);
  while (!client.connected()) {
    Serial.print("Conectando ao MQTT...");
    if (client.connect("esp32_sensor", mqtt_user, mqtt_pass)) {
      Serial.println(" OK");
    } else {
      Serial.print(" falhou (");
      Serial.print(client.state());
      Serial.println(")");
      delay(3000);
    }
  }

  // Web server
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Servidor Web iniciado");
}

/* ---------- Loop ---------- */

void loop() {
  server.handleClient();
  client.loop();

  voltage   = pzem.voltage();
  current   = pzem.current();
  power     = pzem.power();
  energy    = pzem.energy();
  frequency = pzem.frequency();
  pf        = pzem.pf();

  String payload = "{";
  payload += "\"voltage\":" + String(voltage) + ",";
  payload += "\"current\":" + String(current,3) + ",";
  payload += "\"power\":" + String(power,1) + ",";
  payload += "\"energy\":" + String(energy,3) + ",";
  payload += "\"frequency\":" + String(frequency,1) + ",";
  payload += "\"pf\":" + String(pf,2);
  payload += "}";

  client.publish("casa/sala/wattmeter", payload.c_str());

  delay(5000);
}
