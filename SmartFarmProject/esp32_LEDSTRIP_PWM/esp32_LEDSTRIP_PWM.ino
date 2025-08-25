const int mosfetPin = 23;

// PWM 설정
const int pwmChannel = 0;
const int pwmFrequency = 5000;
const int pwmResolution = 8;

void setup() {
  ledcSetup(pwmChannel, pwmFrequency, pwmResolution);
  ledcAttachPin(mosfetPin, pwmChannel);
}

void loop() {
  // 점점 밝게
  for (int dutyCycle = 0; dutyCycle <= 255; dutyCycle++) {
    ledcWrite(pwmChannel, dutyCycle);
    delay(10);
  }
  // 점점 어둡게
  for (int dutyCycle = 255; dutyCycle >= 0; dutyCycle--) {
    ledcWrite(pwmChannel, dutyCycle);
    delay(10);
  }
}