#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME680.h>
#include <RTClib.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ================== CẤU HÌNH HỆ THỐNG ==================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SDA_PIN 21
#define SCL_PIN 22
#define PMS_RX 16
#define PMS_TX 17
#define PMS_TIMEOUT 3000 

// --- WiFi & MQTT ---
const char* ssid = "TEN_WIFI_CUA_BAN";
const char* password = "MAT_KHAU_WIFI";
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "hust/env/sensor_data";

// ================== KHỞI TẠO ĐỐI TƯỢNG ==================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_BME680 bme;
RTC_DS3231 rtc;
HardwareSerial pmsSerial(2);
WiFiClient espClient;
PubSubClient client(espClient);

struct PMSData {
  uint16_t pm1_0, pm2_5, pm10;
  bool valid;
};

PMSData pms = {0, 0, 0, false};
unsigned long lastPMSRead = 0;
unsigned long lastMQTTMsg = 0;
unsigned long lastDisplayUpdate = 0;

// ================== HÀM HỖ TRỢ WIFI & MQTT ==================
void setup_wifi() {
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  if (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32-AirQuality-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" - wait 5s");
    }
  }
}

// ================== ĐỌC CẢM BIẾN PMS5003 ==================
bool readPMS5003(PMSData &data) {
  uint8_t buffer[32];
  while (pmsSerial.available() >= 32) {
    if (pmsSerial.read() != 0x42) continue;
    if (pmsSerial.read() != 0x4D) continue;
    buffer[0] = 0x42; buffer[1] = 0x4D;
    for (int i = 2; i < 32; i++) buffer[i] = pmsSerial.read();
    
    uint16_t sum = 0;
    for (int i = 0; i < 30; i++) sum += buffer[i];
    uint16_t checksum = ((uint16_t)buffer[30] << 8) | buffer[31];

    if (sum != checksum) return false;

    data.pm1_0 = ((uint16_t)buffer[10] << 8) | buffer[11];
    data.pm2_5 = ((uint16_t)buffer[12] << 8) | buffer[13];
    data.pm10  = ((uint16_t)buffer[14] << 8) | buffer[15];
    data.valid = true;
    return true;
  }
  return false;
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  pmsSerial.begin(9600, SERIAL_8N1, PMS_RX, PMS_TX);

  setup_wifi();
  client.setServer(mqtt_server, 1883);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED FAIL");
    while (1);
  }
  
  if (!bme.begin(0x76) && !bme.begin(0x77)) {
    Serial.println("BME680 FAIL");
  } else {
    bme.setTemperatureOversampling(BME680_OS_8X);
    bme.setHumidityOversampling(BME680_OS_2X);
    bme.setPressureOversampling(BME680_OS_4X);
    bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
    bme.setGasHeater(320, 150);
  }

  if (!rtc.begin()) {
    Serial.println("RTC FAIL");
  } else if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

// ================== LOOP ==================
void loop() {
  // 1. Duy trì kết nối MQTT
  if (!client.connected()) {
    static unsigned long lastReconnect = 0;
    if (millis() - lastReconnect > 5000) {
      lastReconnect = millis();
      reconnect();
    }
  }
  client.loop();

  // 2. Đọc PMS5003 (Non-blocking)
  if (readPMS5003(pms)) {
    lastPMSRead = millis();
  }
  bool pmsOK = (millis() - lastPMSRead < PMS_TIMEOUT);

  // 3. Thực hiện đọc BME680 và Cập nhật màn hình mỗi 2 giây
  if (millis() - lastDisplayUpdate > 2000) {
    lastDisplayUpdate = millis();
    
    bool bmeReadOK = bme.performReading();
    DateTime now = rtc.now();
    float temp = bmeReadOK ? bme.temperature : 0;
    float hum  = bmeReadOK ? bme.humidity : 0;
    float pres = bmeReadOK ? bme.pressure / 100.0 : 0;
    float gasK = bmeReadOK ? bme.gas_resistance / 1000.0 : 0;

    // --- Hiển thị OLED ---
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.printf("%02d/%02d %02d:%02d", now.day(), now.month(), now.hour(), now.minute());
    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 14);
    display.printf("PM2.5: %s", pmsOK ? String(pms.pm2_5).c_str() : "--");
    display.setCursor(64, 14);
    display.printf("PM10: %s", pmsOK ? String(pms.pm10).c_str() : "--");

    display.setCursor(0, 30);
    display.printf("T: %.1fC  H: %.0f%%", temp, hum);
    display.setCursor(0, 42);
    display.printf("P: %.0fhPa G: %.0fK", pres, gasK);

    display.fillRect(0, 56, 128, 8, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    display.setCursor(2, 57);
    display.print(pmsOK ? (pms.pm2_5 > 120 ? "AIR BAD" : "AIR OK") : "PMS WAIT...");
    display.display();

    // 4. Gửi MQTT mỗi 10 giây
    if (millis() - lastMQTTMsg > 10000) {
      lastMQTTMsg = millis();
      
      StaticJsonDocument<300> doc;
      char timeBuf[250];
      sprintf(timeBuf, "%04d-%02d-%02d %02d:%02d:%02d", now.year(), now.month(), now.day(), now.hour(), now.minute(), now.second());
      
      doc["time"] = timeBuf;
      JsonObject pmsJ = doc.createNestedObject("pms");
      pmsJ["pm25"] = pmsOK ? pms.pm2_5 : -1;
      pmsJ["pm10"] = pmsOK ? pms.pm10 : -1;
      
      JsonObject envJ = doc.createNestedObject("env");
      envJ["temp"] = bmeReadOK ? temp : -1;
      envJ["hum"] = bmeReadOK ? hum : -1;
      envJ["gas"] = bmeReadOK ? gasK : -1;

      char buffer[300];
      serializeJson(doc, buffer);
      client.publish(mqtt_topic, buffer);
      Serial.println("MQTT Sent!");
    }
  }
}