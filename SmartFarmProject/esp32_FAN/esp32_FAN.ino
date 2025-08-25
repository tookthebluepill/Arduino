#include <LiquidCrystal_I2C.h>

// I2C 주소와 LCD 크기(20칸, 4줄)를 설정합니다.
// 주소는 대부분 0x27 또는 0x3F 입니다.
LiquidCrystal_I2C lcd(0x3F, 20, 4);

void setup() {
  // LCD 시작
  lcd.init();
  // 백라이트 켜기
  lcd.backlight();
  
  // 0열, 0행(첫 번째 칸)으로 커서 이동
  lcd.setCursor(0, 0);
  
  // 메시지 출력
  lcd.print("UMA MUSUME");
}

void loop() {
  // 아무것도 하지 않습니다.
}