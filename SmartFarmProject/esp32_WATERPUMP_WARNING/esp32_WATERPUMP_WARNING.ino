// 펌프 강제 테스트 코드
const int pumpPin = 23;

void setup() {
  pinMode(pumpPin, OUTPUT);
}

void loop() {
  digitalWrite(pumpPin, HIGH); // 펌프 켜기
  delay(3000);
  digitalWrite(pumpPin, LOW);  // 펌프 끄기
  delay(3000);
}