// 토양 수분 센서를 연결한 GPIO 핀 번호
const int soilSensorPin = 34;

void setup() {
  // 시리얼 통신을 115200 속도로 시작합니다. (컴퓨터와 통신용)
  Serial.begin(115200);
  Serial.println("토양 수분 센서 테스트 시작!");
}

void loop() {
  // 센서의 아날로그 값을 읽어옵니다.
  // ESP32의 ADC는 12비트 해상도를 가져서 0 ~ 4095 범위의 값을 가집니다.
  int sensorValue = analogRead(soilSensorPin);

  // 읽어온 값을 시리얼 모니터에 출력합니다.
  Serial.print("토양 수분 센서 값: ");
  Serial.println(sensorValue);

  // 0.5초마다 값을 반복해서 읽습니다.
  delay(500);
}