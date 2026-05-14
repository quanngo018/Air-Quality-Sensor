#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <LiquidCrystal_I2C.h>

Adafruit_BME680 bme;
LiquidCrystal_I2C lcd(0x27, 16, 2); // Khai báo LCD 16x2 tại địa chỉ 0x27

void setup() {
  Serial.begin(115200);
  
  // Khởi tạo LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Starting...");
  
  // Khởi tạo BME680
  if (!bme.begin(0x77)) {
    lcd.setCursor(0, 1);
    lcd.print("BME680 Error!");
    while (1);
  }

  // Cấu hình BME680 (như bài trước)
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);
  
  delay(2000);
  lcd.clear();
}

void loop() {
  if (!bme.performReading()) return;

  // Hiển thị dòng 1: Nhiệt độ & Độ ẩm
  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print(bme.temperature, 1); lcd.print("C ");
  lcd.print("H:"); lcd.print(bme.humidity, 0); lcd.print("%");

  // Hiển thị dòng 2: Khí Gas (đơn vị KOhms)
  lcd.setCursor(0, 1);
  lcd.print("Gas:"); lcd.print(bme.gas_resistance / 1000.0, 1); lcd.print("K ");
  lcd.print("P:"); lcd.print(bme.pressure / 1000, 0); lcd.print("kP");

  delay(2000); // Cập nhật sau mỗi 2 giây
}

