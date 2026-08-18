#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <DHT.h>

// ===== PIN DEFINISI =====
// OLED I2C
#define OLED_SDA 2          // GPIO2 untuk SDA
#define OLED_SCL 3          // GPIO3 untuk SCL (SCK)

// DHT11
#define DHTPIN 4            // GPIO4 untuk DATA DHT11
#define DHTTYPE DHT11       // Tipe sensor DHT11

// ===== INISIALISASI OBJEK =====
DHT dht(DHTPIN, DHTTYPE);

// OLED dengan library SH110X
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

// Variabel data
float suhu = 0;
float kelembaban = 0;
unsigned long waktuSebelumnya = 0;
const unsigned long intervalBaca = 2000; // Baca setiap 2 detik

void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32-C3 SuperMini");
  Serial.println("DHT11 + OLED SH1106");
  Serial.println("========================\n");
  
  // ===== INISIALISASI I2C =====
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000); // Kecepatan I2C 400kHz
  delay(100);
  
  // ===== INISIALISASI OLED =====
  Serial.println("Menginisialisasi OLED...");
  
  // Coba alamat 0x3C (umum)
  if (!display.begin(0x3C, false)) {
    Serial.println("OLED tidak ditemukan di alamat 0x3C!");
    Serial.println("Mencoba alamat 0x3D...");
    
    // Coba alamat 0x3D
    if (!display.begin(0x3D, false)) {
      Serial.println("OLED tidak ditemukan di kedua alamat!");
      Serial.println("Periksa koneksi:");
      Serial.println(" - SDA -> GPIO2");
      Serial.println(" - SCL -> GPIO3");
      Serial.println(" - VCC -> 3.3V");
      Serial.println(" - GND -> GND");
      while (1) {
        delay(1000);
      }
    }
  }
  
  // Konfigurasi OLED
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("=== SYSTEM ===");
  display.println("ESP32-C3");
  display.println("OLED SH1106");
  display.println("DHT11 Ready!");
  display.display();
  delay(2000);
  
  // ===== INISIALISASI DHT11 =====
  Serial.println("Menginisialisasi DHT11...");
  dht.begin();
  delay(100);
  
  // ===== TAMPILAN AWAL =====
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("=== MONITOR ===");
  display.println("Menunggu data...");
  display.display();
  
  Serial.println("Sistem siap!");
  Serial.println("Menampilkan data ke OLED...\n");
  delay(500);
}

void loop() {
  unsigned long waktuSekarang = millis();
  
  // Baca sensor setiap interval tertentu
  if (waktuSekarang - waktuSebelumnya >= intervalBaca) {
    waktuSebelumnya = waktuSekarang;
    
    // Baca data DHT11
    bacaSensorDHT();
    
    // Tampilkan ke OLED
    tampilkanOLED();
    
    // Tampilkan ke Serial Monitor
    tampilkanSerial();
  }
  
  delay(10); // Biarkan CPU istirahat
}

void bacaSensorDHT() {
  // Baca kelembaban
  kelembaban = dht.readHumidity();
  // Baca suhu (Celcius)
  suhu = dht.readTemperature();
  
  // Cek jika pembacaan gagal
  if (isnan(kelembaban) || isnan(suhu)) {
    Serial.println("⚠️ Gagal membaca DHT11!");
    kelembaban = 0;
    suhu = 0;
    return;
  }
  
  // Validasi data (DHT11: suhu 0-50°C, RH 20-90%)
  if (suhu < 0 || suhu > 50 || kelembaban < 20 || kelembaban > 90) {
    Serial.println("⚠️ Data tidak valid!");
    kelembaban = 0;
    suhu = 0;
  }
}

void tampilkanOLED() {
  display.clearDisplay();
  
  // ===== HEADER =====
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println("===== DHT11 =====");
  
  // Garis pemisah
  display.drawLine(0, 10, SCREEN_WIDTH, 10, SH110X_WHITE);
  
  // ===== SUHU =====
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print("Suhu : ");
  
  // Warna berbeda jika suhu ekstrem
  if (suhu > 35) {
    display.setTextColor(SH110X_WHITE);
  }
  display.print(suhu, 1);
  display.print((char)247); // Simbol derajat
  display.print("C");
  
  // ===== KELEMBABAN =====
  display.setTextSize(2);
  display.setCursor(0, 44);
  display.print("RH   : ");
  display.print(kelembaban, 1);
  display.print(" %");
  
  // Update tampilan
  display.display();
}

void tampilkanSerial() {
  Serial.println("========================");
  Serial.print("🌡️ Suhu      : ");
  Serial.print(suhu, 1);
  Serial.println(" °C");
  
  Serial.print("💧 Kelembaban: ");
  Serial.print(kelembaban, 1);
  Serial.println(" %");
  
  if (suhu == 0 && kelembaban == 0) {
    Serial.println("⚠️ Sensor tidak terbaca!");
  }
  Serial.println("========================");
  Serial.println();
}

// ===== FUNGSI TAMBAHAN: Tampilan Alternatif =====
void tampilkanOLEDSimple() {
  display.clearDisplay();
  
  // Tampilkan suhu besar
  display.setTextSize(3);
  display.setCursor(0, 0);
  display.print(suhu, 1);
  display.print((char)247);
  display.println("C");
  
  // Tampilkan kelembaban
  display.setTextSize(2);
  display.setCursor(0, 42);
  display.print("RH ");
  display.print(kelembaban, 0);
  display.println("%");
  
  display.display();
}