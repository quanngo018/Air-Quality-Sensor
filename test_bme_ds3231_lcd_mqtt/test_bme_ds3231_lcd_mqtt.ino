#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"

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
Adafruit_MQTT_Publish temp_feed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/nhiet-do");
Adafruit_MQTT_Publish hum_feed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/do-am");

// --- Khai báo linh kiện ---
Adafruit_BME680 bme;
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void MQTT_connect();

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  
  lcd.print("Connecting WiFi");
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  lcd.clear();
  lcd.print("WiFi Connected!");
  delay(1000);

  if (!bme.begin() || !rtc.begin()) {
    lcd.clear();
    lcd.print("Sensor Error!");
    while (1);
  }
}

void loop() {
  // Đảm bảo kết nối MQTT luôn sống
  MQTT_connect();

  if (bme.performReading()) {
    float t = bme.temperature;
    float h = bme.humidity;
    DateTime now = rtc.now();

    // 1. Hiển thị LCD
    lcd.setCursor(0, 0);
    lcd.print("T:"); lcd.print(t, 1);
    lcd.print(" H:"); lcd.print(h, 0);
    lcd.setCursor(0, 1);
    lcd.print(now.hour()); lcd.print(":"); lcd.print(now.minute());
    lcd.print(" Sending...");

    // 2. Publish lên MQTT Cloud
    if (!temp_feed.publish(t)) Serial.println(F("Failed to publish Temp"));
    if (!hum_feed.publish(h)) Serial.println(F("Failed to publish Hum"));

    delay(2000);
    lcd.setCursor(10, 1);
    lcd.print("Done  ");
  }

  // Adafruit IO bản miễn phí giới hạn tần suất gửi dữ liệu (nên để >= 10s)
  delay(10000); 
}

void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) return;

  Serial.print("Connecting to MQTT... ");
  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) { 
       Serial.println(mqtt.connectErrorString(ret));
       Serial.println("Retrying in 5 seconds...");
       mqtt.disconnect();
       delay(5000); 
       retries--;
       if (retries == 0) while (1);
  }
  Serial.println("MQTT Connected!");
}