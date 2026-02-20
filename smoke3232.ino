#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define MQ2 34        // ADC1 GPIO34 (แนะนำสำหรับ Analog)
#define LED 5
#define BUZZER 25

int smokeThreshold = 3000;

// กำหนดจอ OLED
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // เริ่มต้น OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while(true); // ถ้าจอไม่ทำงานให้ค้าง
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
}

void loop() {

  int smokeValue = analogRead(MQ2);

  display.clearDisplay();
  display.setCursor(0,0);
  display.println("Smoke Detector");

  display.setCursor(0,20);
  display.print("Value: ");
  display.println(smokeValue);

  display.setCursor(0,40);

  if (smokeValue > smokeThreshold) {
    digitalWrite(LED, HIGH);
    tone(BUZZER, 2000);
    display.println("Status: WARNING!");
  } else {
    digitalWrite(LED, LOW);
    noTone(BUZZER);
    display.println("Status: SAFE");
  }

  display.display();  // อัปเดตหน้าจอ
  delay(500);
}
