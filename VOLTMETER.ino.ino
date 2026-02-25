// Name:  Daniel Finney
// Class: CMPE 310
// Date:  11/20/2025
// Voltage Meter

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to 0x3F if needed

// Pins
const int modePin = 2;         // DIP switch
const int continuityPin = 3;   // probe input
const int ledPin = 8;          // one LED from DIP LED bar

void setup() {
  pinMode(modePin, INPUT_PULLUP);       // start at 0 unless pulled HIGH
  pinMode(continuityPin, INPUT_PULLUP); // continuity test reads HIGH only when probes touch
  pinMode(ledPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Measurement");
}

void loop() {

  int mode = digitalRead(modePin);

  if (mode == HIGH) {
    // ---------- CONTINUITY MODE ----------
    int cont = digitalRead(continuityPin);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mode: Continuity");

    if (cont == LOW) {
      digitalWrite(ledPin, HIGH); // LED lights up
      lcd.setCursor(0,1);
      lcd.print("CONTINUITY OK ");
    } else {
      digitalWrite(ledPin, LOW);  // LED does not light up
      lcd.setCursor(0,1);
      lcd.print("NO CONTINUITY ");
    }

    delay(150);
  }

  else {
    // ---------- VOLTAGE MODE ----------
    int adc = analogRead(A0);
    float voltage = adc * (5.0 / 1023.0); // convert ADC integer into voltage

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mode: Voltage");

    lcd.setCursor(0,1);
    lcd.print("V = ");
    lcd.print(voltage, 2); // 2 decimal places

    delay(150);
  }
}