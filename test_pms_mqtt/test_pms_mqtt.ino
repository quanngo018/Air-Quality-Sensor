#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include "PMS.h"

// --- Cấu hình WiFi ---
#define WLAN_SSID       "AnhQuan"
#define WLAN_PASS       "88888888"

// --- Cấu hình Adafruit IO ---
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
#define AIO_USERNAME    "quanngo018"
#define AIO_KEY         ""

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);
Adafruit_MQTT_Publish pm10_f = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/pm10");
Adafruit_MQTT_Publish pm25_f = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/pm25");

// --- Khởi tạo PMS5003 ---
PMS pms(Serial2);
PMS::DATA data;

unsigned long lastPublish = 0;
const long interval = 10000; // Gửi dữ liệu mỗi 10 giây

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // Khởi tạo UART2
  
  Serial.print("Connecting to WiFi");
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
}

void loop() {
  MQTT_connect();

  // Đọc dữ liệu PMS liên tục để tránh tràn bộ đệm
  if (pms.read(data)) {
    Serial.print("PM 1.0: "); Serial.print(data.PM_AE_UG_1_0);
    Serial.print(" | PM 2.5: "); Serial.println(data.PM_AE_UG_2_5);
  }

  // Gửi lên Cloud theo chu kỳ
  if (millis() - lastPublish >= interval) {
    lastPublish = millis();
    
    Serial.println("--- Sending to Cloud ---");
    if (!pm10_f.publish((int32_t)data.PM_AE_UG_1_0)) Serial.println("PM1.0 Fail");
    if (!pm25_f.publish((int32_t)data.PM_AE_UG_2_5)) Serial.println("PM2.5 Fail");
  }
}

void MQTT_connect() {
  if (mqtt.connected()) return;
  Serial.print("Connecting to MQTT... ");
  while (mqtt.connect() != 0) {
    mqtt.disconnect();
    delay(5000);
  }
  Serial.println("Connected!");
}