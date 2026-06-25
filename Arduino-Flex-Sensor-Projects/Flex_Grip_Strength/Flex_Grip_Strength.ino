#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define FLEX_PIN A0

// Calibrate according to your sensor
const int FLEX_MIN = 50;
const int FLEX_MAX = 300;

int maxBend = 0;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hand Strength");
  delay(2000);
}

void loop() {

  // Average 10 readings
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(2);
  }

  int flexValue = sum / 10;

  // Convert to percentage
  int bendPercent = map(flexValue,
                        FLEX_MIN,
                        FLEX_MAX,
                        0,
                        100);

  bendPercent = constrain(bendPercent, 0, 100);

  // Store maximum bend
  if (bendPercent > maxBend) {
    maxBend = bendPercent;
  }

  String strength;

  if (bendPercent <= 25)
    strength = "WEAK";
  else if (bendPercent <= 50)
    strength = "MODERATE";
  else if (bendPercent <= 75)
    strength = "STRONG";
  else
    strength = "V.STRONG";

  // LCD Display
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(bendPercent);
  lcd.print("% ");
  lcd.print(strength);

  lcd.setCursor(0, 1);
  lcd.print("Max:");
  lcd.print(maxBend);
  lcd.print("%");

  // Serial Monitor
  Serial.print("Bend: ");
  Serial.print(bendPercent);
  Serial.print("%  Strength: ");
  Serial.print(strength);
  Serial.print("  Max: ");
  Serial.print(maxBend);
  Serial.println("%");

  delay(200);
}