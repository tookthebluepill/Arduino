// 테스트에 사용할 핀 번호
const int TEST_PIN = 13;
// ESP32 보드에 내장된 LED 핀 (보통 GPIO 2)
const int LED_PIN = 2;

void setup() {
  Serial.begin(115200);
  // LED 핀은 출력으로 설정
  pinMode(LED_PIN, OUTPUT);
  // 테스트 핀은 내부 풀업 저항을 사용하는 입력으로 설정
  pinMode(TEST_PIN, INPUT_PULLUP);
  
  Serial.println("ESP32 Continuity Tester Ready!");
  Serial.println("Connect GND and Pin 13 to test a wire.");
}

void loop() {
  // 테스트 핀의 상태를 읽어옴
  int pinState = digitalRead(TEST_PIN);

  // 핀 상태가 LOW이면 (GND와 연결되면)
  if (pinState == LOW) {
    digitalWrite(LED_PIN, HIGH); // LED 켜기
    Serial.println("Connected! --- 연결됨!");
  } 
  // 핀 상태가 HIGH이면 (끊어져 있으면)
  else {
    digitalWrite(LED_PIN, LOW); // LED 끄기
    Serial.println("Disconnected --- 끊어짐");
  }
  delay(500); // 0.5초마다 상태 출력
}