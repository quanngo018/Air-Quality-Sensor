#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  Serial.println("\nĐang khởi động I2C Scanner...");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Đang quét...");

  for(address = 1; address < 127; address++ ) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Tìm thấy thiết bị I2C tại địa chỉ: 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      nDevices++;
    }
  }
  
  if (nDevices == 0) {
    Serial.println("Không tìm thấy thiết bị nào.\n");
  } else {
    Serial.println("Quét hoàn tất.\n");
  }

  delay(5000);
}