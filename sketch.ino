#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definisi Pin 
const int SENSOR_PIN = 34;
const int LED_PIN    = 26;
const int BUZZER_PIN = 25;

void setup() {
  Serial.begin(115200);
  
  // Konfigurasi Pin
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Tampilan Start
  lcd.setCursor(0, 0);
  lcd.print("CareNoise System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Baca nilai dari Potentiometer (0-4095)
  int rawValue = analogRead(SENSOR_PIN);
  
  // Konversi ke range dB (30dB - 120dB)
  int dbLevel = map(rawValue, 0, 4095, 30, 120);

  // Baris 1: Tampilkan Level dB
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(dbLevel);
  lcd.print(" dB   "); 

  // Baris 2: Logika Status
  lcd.setCursor(0, 1);
  if (dbLevel >= 80) {
    // STATUS BERISIK
    lcd.print("STATUS: BERISIK!");
    digitalWrite(LED_PIN, HIGH);
    
    // Bunyi Buzzer (Frekuensi 1000Hz)
    tone(BUZZER_PIN, 1000); 
  } else {
    // STATUS AMAN
    lcd.print("STATUS: Aman    ");
    digitalWrite(LED_PIN, LOW);
    
    // Matikan Buzzer
    noTone(BUZZER_PIN);
  }

  delay(200);
}