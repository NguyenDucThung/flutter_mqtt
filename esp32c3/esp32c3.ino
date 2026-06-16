#include <WiFi.h>
#include <PubSubClient.h>


const char* ssid = "iPhone";       
const char* password = "234567Cn";  
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* mqtt_topic = "project_iot_1/esp32/led";  


#define LED_PIN 8

WiFiClient espClient;
PubSubClient client(espClient);


void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }



  if (message == "ON") {
    digitalWrite(LED_PIN, HIGH);  
    Serial.println("-> ON");
  } else if (message == "OFF") {
    digitalWrite(LED_PIN, LOW);  
    Serial.println("-> OFF");
  }
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Dang ket noi WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi da ket noi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {

  while (!client.connected()) {
    Serial.print("Ket noi MQTT");


    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);


    if (client.connect(clientId.c_str())) {
      Serial.println("DA KET NOI");

      client.subscribe(mqtt_topic);
    } else {
      Serial.print("Loi, rc=");
      Serial.print(client.state());
      Serial.println(" Thu lai sau 5 giay");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); 

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();  
}