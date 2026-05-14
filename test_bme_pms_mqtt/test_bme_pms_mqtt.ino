#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Wire.h>
#include <Adafruit_BME680.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"
#include "PMS.h"

// --- WiFi & MQTT Config ---
#define WLAN_SSID       "AnhQuan"
#define WLAN_PASS       "88888888"
#define AIO_USERNAME    "quanngo018"
#define AIO_KEY         ""
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);
Adafruit_MQTT_Publish temp_f = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/nhiet-do");
Adafruit_MQTT_Publish hum_f  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/do-am");
Adafruit_MQTT_Publish gas_f  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/gas");
Adafruit_MQTT_Publish pm25_f = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/pm25");
Adafruit_MQTT_Publish pm10_f = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/pm10");

// --- Hardware ---
Adafruit_BME680 bme;
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
PMS pms(Serial2);
PMS::DATA data;

// --- Timer Variables (Non-blocking) ---
unsigned long prevMqttMillis = 0;
unsigned long prevLcdMillis = 0;
const long mqttInterval = 15000; // 15s gửi Cloud 1 lần
const long lcdInterval = 3000;   // 3s đổi trang LCD 1 lần
int lcdPage = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // PMS5003 chân 16, 17
  lcd.init(); lcd.backlight();
  
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  
  if (!bme.begin() || !rtc.begin()) { while(1); }
  
  // Cấu hình BME680
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setGasHeater(320, 150); // 320*C trong 150ms
}

void loop() {
  MQTT_connect();
  unsigned long currentMillis = millis();

  // 1. Luôn đọc dữ liệu PMS (Không dùng delay ở đây)
  static int currentPM25 = 0, currentPM10 = 0;
  if (pms.read(data)) {
    currentPM25 = data.PM_AE_UG_2_5;
    currentPM10 = data.PM_AE_UG_1_0;
  }

  // 2. Điều khiển hiển thị LCD (Chuyển trang mỗi 3s)
  if (currentMillis - prevLcdMillis >= lcdInterval) {
    prevLcdMillis = currentMillis;
    lcd.clear();
    if (bme.performReading()) {
      if (lcdPage == 0) {
        // Trang 1: Môi trường
        lcd.setCursor(0, 0); lcd.print("T:"); lcd.print(bme.temperature, 1);
        lcd.print("C H:"); lcd.print(bme.humidity, 0); lcd.print("%");
        lcd.setCursor(0, 1); lcd.print("Gas:"); lcd.print(bme.gas_resistance / 1000.0, 1); lcd.print("K");
        lcdPage = 1;
      } else {
        // Trang 2: Bụi mịn
        lcd.setCursor(0, 0); lcd.print("PM2.5: "); lcd.print(currentPM25);
        lcd.setCursor(0, 1); lcd.print("PM1.0: "); lcd.print(currentPM10);
        lcdPage = 0;
      }
    }
  }

  // 3. Gửi dữ liệu lên Cloud (Mỗi 15s)
  if (currentMillis - prevMqttMillis >= mqttInterval) {
    prevMqttMillis = currentMillis;
    if (bme.performReading()) {
      temp_f.publish(bme.temperature);
      hum_f.publish(bme.humidity);
      gas_f.publish((double)(bme.gas_resistance / 1000.0));
      pm25_f.publish((int32_t)currentPM25);
      pm10_f.publish((int32_t)currentPM10);
      Serial.println("Cloud updated!");
    }
  }
}

void MQTT_connect() {
  if (mqtt.connected()) return;
  while (mqtt.connect() != 0) { mqtt.disconnect(); delay(5000); }
}