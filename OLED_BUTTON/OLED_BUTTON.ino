#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 6
#define OLED_SCL 5

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

// Matrix
const byte rowPins[3] = {2, 3, 4};

// COL_1, COL_2, COL_3, COL_4
const byte colPins[4] = {7, 8, 20, 10};

const char keys[3][4] =
{
  {'A','B','C','D'},
  {'E','F','G','H'},
  {'I','J','K','L'}
};

void showKey(char key)
{
  display.clearDisplay();

  display.setTextColor(SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(15,0);
  display.println("BUTTON");

  display.setTextSize(5);
  display.setCursor(42,22);
  display.print(key);

  display.display();
}

void setup()
{
  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);

  if (!display.begin(0x3C, false)) {
    Serial.println("OLED gagal");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(10,20);
  display.println("READY");
  display.display();

  // Row
  for (int r = 0; r < 3; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  // Column
  for (int c = 0; c < 4; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }
}

void loop()
{
  for (byte r = 0; r < 3; r++)
  {
    // Matikan semua row
    for (byte i = 0; i < 3; i++)
      digitalWrite(rowPins[i], HIGH);

    // Aktifkan satu row
    digitalWrite(rowPins[r], LOW);

    delayMicroseconds(20);

    for (byte c = 0; c < 4; c++)
    {
      if (digitalRead(colPins[c]) == LOW)
      {
        char key = keys[r][c];

        Serial.print("Button : ");
        Serial.println(key);

        showKey(key);

        // debounce
        delay(15);

        while (digitalRead(colPins[c]) == LOW)
          delay(2);

        delay(15);
      }
    }
  }
}
