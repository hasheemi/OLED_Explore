#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 6
#define OLED_SCL 5

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32-C3 Starting...");
  
  // ***** KRUSIAL: Beri waktu untuk OLED stabil *****
  delay(500);  // Tunggu 500ms setelah power-up
  
  Wire.begin(OLED_SDA, OLED_SCL);
  
  // ***** Turunkan ke 100kHz untuk stabilitas *****
  Wire.setClock(100000);  // Bukan 400kHz!
  
  // ***** Coba inisialisasi dengan reset manual *****
  // Jika menggunakan pin reset, hubungkan GPIO ke RST OLED
  // pinMode(4, OUTPUT);
  // digitalWrite(4, LOW);
  // delay(50);
  // digitalWrite(4, HIGH);
  // delay(100);
  
  // Inisialisasi dengan retry
  bool initSuccess = false;
  for (int attempt = 0; attempt < 3; attempt++) {
    Serial.print("Init attempt ");
    Serial.println(attempt + 1);
    
    if (display.begin(0x3C, false)) {
      initSuccess = true;
      break;
    }
    delay(200);
  }
  
  if (!initSuccess) {
    Serial.println("SH1106 GAGAL!");
    while (1) {
      delay(1000);
      Serial.println("Retrying...");
      // Coba reset I2C bus
      Wire.end();
      delay(100);
      Wire.begin(OLED_SDA, OLED_SCL);
      Wire.setClock(100000);
      if (display.begin(0x3C, false)) {
        break;
      }
    }
  }
  
  Serial.println("SH1106 OK!");
  
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("HELLO");
  display.display();
  
  Serial.println("Display updated");
}

void loop() {
  // Optional: heartbeat untuk monitoring
  delay(5000);
  Serial.println("Running...");
}