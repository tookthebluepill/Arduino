const int mosfetPin = 23; // 제어 핀은 GPIO 23

void setup() {
  pinMode(mosfetPin, OUTPUT);
}

void loop() {
  digitalWrite(mosfetPin, HIGH); // LED 켜기
  delay(2000);
  digitalWrite(mosfetPin, LOW);  // LED 끄기
  delay(2000);
}