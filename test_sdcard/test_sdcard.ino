#include "FS.h"
#include "SD.h"
#include "SPI.h"

void setup() {
  Serial.begin(115200);

  // Khởi tạo SD card với chân CS là GPIO 5
  if (!SD.begin(5)) {
    Serial.println("Thẻ nhớ bị lỗi hoặc không tồn tại!");
    return;
  }

  uint8_t cardType = SD.cardType();
  if (cardType == CARD_NONE) {
    Serial.println("Không tìm thấy loại thẻ phù hợp");
    return;
  }

  Serial.print("Loại thẻ nhớ: ");
  if (cardType == CARD_MMC) Serial.println("MMC");
  else if (cardType == CARD_SD) Serial.println("SDSC");
  else if (cardType == CARD_SDHC) Serial.println("SDHC");
  else Serial.println("Unknown");

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("Dung lượng thẻ: %lluMB\n", cardSize);
  Serial.println("Test thẻ nhớ THÀNH CÔNG!");
}

void loop() {
  // Không làm gì trong vòng lặp test
}