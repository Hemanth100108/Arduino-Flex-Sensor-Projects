#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define FLEX_PIN A0
#define BUZZER_PIN 8

// Calibrate according to your sensor
const int FLEX_MIN = 50;
const int FLEX_MAX = 300;

// Alarm threshold (percentage)
const int THRESHOLD = 70;

bool alarmState = false;
int violationCount = 0;

void setup() {

  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  display.clearDisplay();
  display.display();
}

void loop() {

  // Average sensor readings
  long sum = 0;

  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(2);
  }

  int flexValue = sum / 10;

  int bendPercent = map(flexValue,
                        FLEX_MIN,
                        FLEX_MAX,
                        0,
                        100);

  bendPercent = constrain(bendPercent, 0, 100);

  // Alarm Logic
  if (bendPercent >= THRESHOLD) {

    digitalWrite(BUZZER_PIN, HIGH);

    if (!alarmState) {
      violationCount++;
      alarmState = true;
    }

  } else {

    digitalWrite(BUZZER_PIN, LOW);
    alarmState = false;
  }

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if (alarmState) {

    display.setCursor(35, 5);
    display.println("ALERT!");

    display.setCursor(10, 25);
    display.println("BEND LIMIT");

    display.setCursor(15, 40);
    display.println("EXCEEDED");

  } else {

    display.setCursor(20, 5);
    display.println("SYSTEM NORMAL");

    display.setCursor(0, 25);
    display.print("Bend: ");
    display.print(bendPercent);
    display.println("%");
  }

  // Bonus: Violation Counter
  display.setCursor(0, 56);
  display.print("Count: ");
  display.print(violationCount);

  display.display();

  // Serial Monitor
  Serial.print("Bend: ");
  Serial.print(bendPercent);
  Serial.print("%  Alarm: ");

  if (alarmState)
    Serial.print("ON");
  else
    Serial.print("OFF");

  Serial.print("  Count: ");
  Serial.println(violationCount);

  delay(100);
}