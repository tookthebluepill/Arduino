#include <Wire.h>

#define ATTINY1_HIGH_ADDR 0x78
#define ATTINY2_LOW_ADDR  0x77
#define THRESHOLD         100  // 이 값 이상이면 물에 닿았다고 판단

uint8_t low_data[8] = {0};
uint8_t high_data[12] = {0};

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);  // ESP32: SDA = GPIO21, SCL = GPIO22
}

void loop() {
  uint32_t touch_val = 0;
  uint8_t trig_section = 0;

  // 하단 8구간 데이터 읽기
  Wire.requestFrom(ATTINY2_LOW_ADDR, 8);
  for (int i = 0; i < 8; i++) {
    if (Wire.available()) {
      low_data[i] = Wire.read();
      if (low_data[i] > THRESHOLD) {
        touch_val |= (1 << i);
      }
    }
  }

  // 상단 12구간 데이터 읽기
  Wire.requestFrom(ATTINY1_HIGH_ADDR, 12);
  for (int i = 0; i < 12; i++) {
    if (Wire.available()) {
      high_data[i] = Wire.read();
      if (high_data[i] > THRESHOLD) {
        touch_val |= (1UL << (8 + i));
      }
    }
  }

  // 수위 단계 계산
  while (touch_val & 0x01) {
    trig_section++;
    touch_val >>= 1;
  }

  // 수위 퍼센트로 환산 (최대 20단계 → 100%)
  int water_level_percent = trig_section * 5;
  Serial.print("Water Level: ");
  Serial.print(water_level_percent);
  Serial.println("%");

  delay(1000);
}
