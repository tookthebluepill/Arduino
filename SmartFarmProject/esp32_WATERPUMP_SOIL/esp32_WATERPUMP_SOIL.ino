// 핀 번호 설정
const int soilSensorPin = 34; // 토양수분센서 아날로그 출력(AO) 핀
const int pumpPin = 23;       // 워터펌프를 제어하는 MOSFET 모듈의 IN1 핀

// 물을 주기 시작할 건조함의 임계값 설정
// 이 값은 실제 토양에 센서를 꽂아보고 조절해야 합니다. (아래 '설정 방법' 참고)
// 값이 높을수록 건조함을 의미합니다. (0~4095)
int drynessThreshold = 2500; 

void setup() {
  // 시리얼 통신 시작 (값 확인용)
  Serial.begin(115200);

  // 펌프 제어 핀을 출력으로 설정
  pinMode(pumpPin, OUTPUT);
  digitalWrite(pumpPin, LOW); // 처음에는 펌프를 꺼둡니다.
}

void loop() {
  // 토양수분센서의 아날로그 값을 읽습니다.
  // ESP32의 ADC는 12비트이므로 0(매우 축축함) ~ 4095(공기 중, 매우 건조함) 범위의 값을 가집니다.
  int sensorValue = analogRead(soilSensorPin);

  // 현재 센서 값을 시리얼 모니터에 출력
  Serial.print("Soil Moisture: ");
  Serial.println(sensorValue);

  // 토양이 설정한 임계값보다 건조하다면
  if (sensorValue > drynessThreshold) {
    Serial.println("Soil is dry. Turning pump ON.");
    digitalWrite(pumpPin, HIGH); // 펌프를 켠다
    delay(2000);                 // 2초 동안 물을 준다 (이 시간도 조절 필요)
    digitalWrite(pumpPin, LOW);  // 펌프를 끈다
    Serial.println("Pump OFF. Waiting...");
    // 물을 준 후 바로 다시 측정하지 않도록 잠시 대기
    delay(10000); // 10초 대기
  } 
  else { // 토양이 충분히 축축하다면
    Serial.println("Soil is moist. Pump remains OFF.");
    digitalWrite(pumpPin, LOW); // 펌프를 꺼둔다
  }

  // 5초마다 습도를 확인
  delay(5000); 
}