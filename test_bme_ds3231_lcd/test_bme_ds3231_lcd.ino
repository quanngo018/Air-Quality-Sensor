#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"

Adafruit_BME680 bme;
LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

void setup() {
  Serial.begin(115200);
  
  // Khởi tạo các ngoại vi
  lcd.init();
  lcd.backlight();
  
  if (!rtc.begin()) {
    lcd.print("RTC Error!");
    while (1);
  }

  if (!bme.begin(0x77)) {
    lcd.print("BME680 Error!");
    while (1);
  }

  // Nếu RTC bị mất nguồn (hết pin), code này sẽ cập nhật lại thời gian theo máy tính lúc nạp code
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  // Cấu hình BME680
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);

  lcd.clear();
}

void loop() {
  if (!bme.performReading()) return;
  
  DateTime now = rtc.now(); // Đọc thời gian hiện tại

  // Hiển thị Dòng 1: Nhiệt độ & Độ ẩm
  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print(bme.temperature, 1); lcd.print("C ");
  lcd.print("H:"); lcd.print(bme.humidity, 0); lcd.print("%  ");

  // Hiển thị Dòng 2: Thời gian & Gas
  // Định dạng thời gian HH:mm:ss
  char timeBuffer[9];
  sprintf(timeBuffer, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
  
  lcd.setCursor(0, 1);
  lcd.print(timeBuffer); 
  lcd.print(" G:"); lcd.print(bme.gas_resistance / 1000.0, 0); lcd.print("K ");

  delay(1000); // Cập nhật mỗi giây để nhìn thấy kim giây chạy
}