#include "HX711.h"
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define DOUT_PIN   3
#define CLK_PIN    2
#define BUZZER_PIN 7

HX711 scale;
LiquidCrystal_I2C lcd(0x27, 16, 2);

float calibration_factor = -290.0;

// ⚡ réglage vitesse
#define READINGS 5
#define ZERO_THRESHOLD 5.0
#define CHANGE_THRESHOLD 0.5

float lastStableWeight = 0.0;

// état buzzer
bool buzzerState = false;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH); // OFF (active LOW)

  delay(2000); // temps pour poser panier

  scale.begin(DOUT_PIN, CLK_PIN);
  scale.set_scale(calibration_factor);

  scale.tare(30);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Balance ready");
  delay(1000);
  lcd.clear();
}

void loop() {

  // 🔥 1. LIRE TOUTES LES COMMANDES QT (IMPORTANT)
  while (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'B') {
      buzzerState = true;
    }

    if (cmd == 'S') {
      buzzerState = false;
    }

    if (cmd == 'T') {
      scale.tare(30);
      lastStableWeight = 0.0;
      buzzerState = false;
    }
  }

  // 🔊 appliquer état buzzer
  digitalWrite(BUZZER_PIN, buzzerState ? LOW : HIGH);

  // ⚖️ lecture poids
  if (scale.is_ready()) {

    float raw = scale.get_units(READINGS);

    // filtrage bruit
    if (abs(raw) < ZERO_THRESHOLD) {
      raw = 0.0;
    }

    // stabilisation rapide
    if (abs(raw - lastStableWeight) >= CHANGE_THRESHOLD || raw == 0.0) {
      lastStableWeight = raw;

      // envoyer à Qt
      Serial.println(lastStableWeight, 1);

      // affichage LCD
      lcd.setCursor(0, 0);
      lcd.print("Poids:          ");
      lcd.setCursor(0, 1);
      String display = String(lastStableWeight, 1) + " g        ";
      lcd.print(display.substring(0, 16));
    }

  } else {
    lcd.setCursor(0, 0);
    
  }

  delay(50); // ⚡ rapide (avant 200ms → trop lent)
}