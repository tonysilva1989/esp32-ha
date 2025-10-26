#include "DHT.h"
#include <WiFi.h>
#include <PubSubClient.h>


#define DHTPIN 4        // pino de dados do DHT11
#define DHTTYPE DHT11   // tipo do sensor

DHT dht(DHTPIN, DHTTYPE);

const char* mqtt_server = "192.168.0.11"; // IP do laptop servidor

WiFiClient espClient;
PubSubClient client(espClient);
const char* ssid = "MVT-TONY";
const char* password = "<tony0889>";
const char* mqtt_user = "esp32_sensor";  
const char* mqtt_pass = "123";    


void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando sensor DHT11...");
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println(".");
  }
  client.setServer(mqtt_server, 1883);
  while (!client.connected()) {
    Serial.print("Tentando conectar ao MQTT...");
    if (client.connect("esp32_sensor", mqtt_user, mqtt_pass)) {
      Serial.println("Conectado!");
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5s");
      delay(5000);
    }
  }
  // Print ESP8266 Local IP Address
  Serial.println(WiFi.localIP());
}

void loop() {
  // lê temperatura e umidade
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // verifica se leitura falhou
  if (isnan(h) || isnan(t)) {
    Serial.println("Falha na leitura do sensor DHT11!");
    delay(2000);
    return;
  }

  // exibe no monitor serial
  Serial.print("Umidade: ");
  Serial.print(h);
  Serial.print(" %  |  Temperatura: ");
  Serial.print(t);
  Serial.println(" °C");

  String payload = "{\"temperature\": " + String(t) + ", \"humidity\": " + String(h) + "}";
  client.publish("casa/sala/sensor", payload.c_str());

  delay(2000);  // atualiza a cada 2s
}
