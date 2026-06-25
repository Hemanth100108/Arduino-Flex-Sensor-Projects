#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define FLEX_PIN A0

// Adjust after calibration
const int FLEX_MIN = 50;   // Straight
const int FLEX_MAX = 300;  // Full Bend

String fingerStatus = "";

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  display.clearDisplay();
  display.display();
}

void loop() {

  // Average readings for stability
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(2);
  }

  int flexValue = sum / 10;

  // Convert to bend percentage
  int bendPercent = map(flexValue, FLEX_MIN, FLEX_MAX, 0, 100);
  bendPercent = constrain(bendPercent, 0, 100);

  // Finger Status
  if (bendPercent < 25) {
    fingerStatus = "STRAIGHT";
  }
  else if (bendPercent < 50) {
    fingerStatus = "SLIGHT BEND";
  }
  else if (bendPercent < 75) {
    fingerStatus = "MEDIUM BEND";
  }
  else {
    fingerStatus = "FULL BEND";
  }

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(20, 5);
  display.println("Finger Status");

  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  display.setTextSize(2);

  if (fingerStatus == "STRAIGHT") {
    display.setCursor(10, 35);
  }
  else if (fingerStatus == "SLIGHT BEND") {
    display.setCursor(0, 35);
  }
  else if (fingerStatus == "MEDIUM BEND") {
    display.setCursor(0, 28);
  }
  else {
    display.setCursor(15, 35);
  }

  display.println(fingerStatus);

  display.display();

  // Serial Monitor
  Serial.print("Value: ");
  Serial.print(flexValue);
  Serial.print("  Bend: ");
  Serial.print(bendPercent);
  Serial.print("%  Status: ");
  Serial.println(fingerStatus);

  delay(100);
}