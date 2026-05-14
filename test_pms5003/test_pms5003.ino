void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("Checking PMS5003...");
}

void loop() {
  if (Serial2.available()) {
    int v = Serial2.read();
    Serial.print(v, HEX); // Nếu hiện ra một dãy các mã Hex, nghĩa là dây nối đã OK
    Serial.print(" ");
  }
}