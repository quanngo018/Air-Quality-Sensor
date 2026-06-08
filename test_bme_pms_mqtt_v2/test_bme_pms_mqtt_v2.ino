#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Wire.h>
#include <Adafruit_BME680.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"
#include "PMS.h" 

// --- WiFi & MQTT Config ---
#define WLAN_SSID       ""
#define WLAN_PASS       ""
#define IO_USERNAME     ""
#define IO_KEY          ""
#define AIO_SERVER      ""
#define AIO_SERVERPORT  1883

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, IO_USERNAME, IO_KEY);

// Cấu hình 5 Feeds đẩy dữ liệu lên Adafruit IO
Adafruit_MQTT_Publish temp_f = Adafruit_MQTT_Publish(&mqtt, IO_USERNAME "/feeds/nhiet-do");
Adafruit_MQTT_Publish hum_f  = Adafruit_MQTT_Publish(&mqtt, IO_USERNAME "/feeds/do-am");
Adafruit_MQTT_Publish gas_f  = Adafruit_MQTT_Publish(&mqtt, IO_USERNAME "/feeds/gas");
Adafruit_MQTT_Publish pm25_f = Adafruit_MQTT_Publish(&mqtt, IO_USERNAME "/feeds/pm25");
Adafruit_MQTT_Publish pm10_f = Adafruit_MQTT_Publish(&mqtt, IO_USERNAME "/feeds/pm10");

// --- Hardware ---
Adafruit_BME680 bme;
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2); 
PMS pms(Serial2); 
PMS::DATA data;

// --- Timer Variables (Non-blocking) ---
unsigned long prevMqttMillis = 0;
unsigned long prevLcdMillis = 0;
const long mqttInterval = 15000; 
const long lcdInterval = 3000;   
int lcdPage = 0; 

int currentPM25 = 0;
int currentPM10 = 0; // Biến lưu trữ chỉ số PM10 thực tế

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- KHOI DONG HE THONG TOAN DIEN ---");

  // Khởi tạo Serial2 cho PMS5003 tại chân RX2=16, TX2=17 của ESP32
  Serial2.begin(9600, SERIAL_8N1, 16, 17); 

  Serial.println("Dang khoi tao LCD...");
  lcd.init(); 
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Booting...");

  Serial.print("Dang ket noi WiFi...");
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print("."); 
  }
  Serial.println("\nWiFi Connected!");
  
  if (!bme.begin()) { 
    Serial.println("LOI! Khong tim thay BME680."); 
    while(1); 
  }
  if (!rtc.begin()) { 
    Serial.println("LOI! Khong tim thay RTC DS3231."); 
    while(1); 
  }
  
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setGasHeater(320, 150);
  
  lcd.clear();
}

void loop() {
  MQTT_connect();
  unsigned long currentMillis = millis();

  // 1. Đọc dữ liệu từ cảm biến bụi PMS5003 liên tục
  if (pms.read(data)) {
    currentPM25 = data.PM_AE_UG_2_5;
    currentPM10 = data.PM_AE_UG_10_0; // SỬA TẠI ĐÂY: Đổi sang 10_0 để lấy đúng chỉ số PM10
  }

  // 2. Điều khiển hiển thị LCD chuyển trang thông minh
  if (currentMillis - prevLcdMillis >= lcdInterval) {
    prevLcdMillis = currentMillis;
    lcd.clear();
    
    if (lcdPage == 0) {
      // Trang 1: Thông số Khí tượng & Khí độc
      if (bme.performReading()) {
        lcd.setCursor(0, 0); 
        lcd.print("T:"); lcd.print(bme.temperature, 1); lcd.print("C ");
        lcd.print("H:"); lcd.print(bme.humidity, 0); lcd.print("%");
        lcd.setCursor(0, 1); 
        lcd.print("Gas:"); lcd.print(bme.gas_resistance / 1000.0, 1); lcd.print("K");
      }
      lcdPage = 1; 
    } else {
      // Trang 2: Thông số Bụi mịn thực tế môi trường
      lcd.setCursor(0, 0); 
      lcd.print("PM2.5: "); lcd.print(currentPM25); lcd.print(" ug/m3");
      lcd.setCursor(0, 1); 
      lcd.print("PM10 : "); lcd.print(currentPM10); lcd.print(" ug/m3"); // SỬA TẠI ĐÂY: Đổi nhãn hiển thị thành PM10
      lcdPage = 0; 
    }
  }

  // 3. Gửi dữ liệu lên Cloud Adafruit IO (Mỗi 15 giây)
  if (currentMillis - prevMqttMillis >= mqttInterval) {
    prevMqttMillis = currentMillis;
    
    if (bme.performReading()) {
      String temp_str = String(bme.temperature, 1);
      String hum_str = String(bme.humidity, 0);
      String gas_str = String(bme.gas_resistance / 1000.0, 1);
      String pm25_str = String(currentPM25);
      String pm10_str = String(currentPM10);

      temp_f.publish(temp_str.c_str());
      hum_f.publish(hum_str.c_str());
      gas_f.publish(gas_str.c_str());
      pm25_f.publish(pm25_str.c_str());
      pm10_f.publish(pm10_str.c_str());
      
      Serial.println("-> Da dong bo tat ca 5 thong so len Cloud adafruit!");
    }
  }
}

void MQTT_connect() {
  if (mqtt.connected()) return;
  Serial.print("Dang ket noi MQTT... ");
  while (mqtt.connect() != 0) { 
    mqtt.disconnect(); 
    delay(5000); 
    Serial.print(".");
  }
  Serial.println("MQTT Connected!");
}