#include <WiFi.h>
#include <PubSubClient.h>

// ====== ตั้งค่า Wi-Fi ======
//const char* ssid = "Nine";
const char* password = "11223344";

// ====== ตั้งค่า ThingSpeak MQTT ======
const char* mqtt_server = "mqtt3.thingspeak.com";
const int mqtt_port = 1883;

// ข้อมูลจาก MQTT Device ของ ThingSpeak
const char* mqttClientID = "DA4UJA8pNDgBEREBLw4LJBw";    // Client ID
const char* mqttUsername = "DA4UJA8pNDgBEREBLw4LJBw";    // Username
const char* mqttPassword = "PCYCIPV2UPeNoVncq4fVAzjf";   // MQTT API Key

// เปลี่ยน CHANNEL_ID ของคุณ
const char* publishTopic = "channels/3017026/publish";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
const long interval = 5000; // ส่งทุก 5 วินาที

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect(mqttClientID, mqttUsername, mqttPassword)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;

    // สุ่มค่า 2 ค่า
    int value1 = random(20, 40);   // ตัวอย่าง: อุณหภูมิ
    int value2 = random(50, 100);  // ตัวอย่าง: ความชื้น

    char payload[100];
    sprintf(payload, "field1=%d&field2=%d", value1, value2);
    Serial.print("Publishing: ");
    Serial.println(payload);

    client.publish(publishTopic, payload);
  }
}
