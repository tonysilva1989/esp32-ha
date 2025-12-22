#include <WiFi.h>
#include <PubSubClient.h>
#include <PZEM004Tv30.h>

#define RXD2 16
#define TXD2 17

// Creating instance of PZEM module for data reading
PZEM004Tv30 pzem(Serial2, RXD2, TXD2);

const char* mqtt_server = "192.168.0.11"; // IP do laptop servidor

WiFiClient espClient;
PubSubClient client(espClient);
const char* ssid = "MVT-TONY";
const char* password = "<tony0889>";
const char* mqtt_user = "esp32_sensor";  
const char* mqtt_pass = "123";    

void setup() {
  Serial.begin(115200);

  // UART2 para o PZEM
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  
  // Endereço Modbus padrão do PZEM = 1
  // pzem = PZEM004Tv30(Serial2);

  Serial.println("PZEM-004T iniciado");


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

  uint8_t result;
  
  float voltage = pzem.voltage();
  float current = pzem.current();
  float power = pzem.power();
  float energy = pzem.energy();
  float frequency = pzem.frequency();
  float pf = pzem.pf();
  
  String payload = "{\"voltage\": " + String(voltage) + ", \"current\": " + String(current,3) + ", \"power\": " + String(power,1) 
                      + ", \"energy\": " + String(energy,3) + ", \"frequency\": " + String(frequency,1) + ", \"pf\": " + String(pf) + "}";
  Serial.println(payload);
  client.publish("casa/sala/wattmeter", payload.c_str());


  delay(5000);  // atualiza a cada 5s
}
