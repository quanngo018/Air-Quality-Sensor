#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>

Adafruit_BME680 bme; // Tạo đối tượng bme

void setup() {
  Serial.begin(115200);
  
  // Khởi tạo cảm biến với địa chỉ 0x77
  if (!bme.begin(0x77)) { 
    Serial.println("Không tìm thấy cảm biến BME680. Kiểm tra lại dây nối!");
    while (1);
  }

  // Thiết lập các thông số lấy mẫu (Oversampling)
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320°C trong 150ms để đo khí Gas
}

void loop() {
  if (!bme.performReading()) {
    Serial.println("Lỗi khi đọc dữ liệu từ cảm biến :(");
    return;
  }

  Serial.print("Nhiệt độ: "); Serial.print(bme.temperature); Serial.println(" *C");
  Serial.print("Độ ẩm: ");    Serial.print(bme.humidity);    Serial.println(" %");
  Serial.print("Áp suất: ");  Serial.print(bme.pressure / 100.0); Serial.println(" hPa");
  Serial.print("Khí Gas: ");   Serial.print(bme.gas_resistance / 1000.0); Serial.println(" KOhms");
  Serial.println("-----------------------");

  delay(2000);
}