#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
// #define OLED_SDA 6
// #define OLED_SCL 5
#define OLED_SDA 2
#define OLED_SCL 3

// TANPA parameter reset_pin
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

void setup() {
  Serial.begin(115200);
  
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);  // PENTING: stabilkan I2C
  
  // Inisialisasi TANPA reset
  if (!display.begin(0x3C, false)) {
    Serial.println("SH1106 tidak ditemukan!");
    while (1);
  }
  
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("HELLO");
  display.display();
}

void loop() {}