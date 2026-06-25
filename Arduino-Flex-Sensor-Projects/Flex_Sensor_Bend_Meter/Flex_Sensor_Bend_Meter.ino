#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define FLEX_PIN A0

// Calibration values
const int FLEX_MIN = 50;   // Straight
const int FLEX_MAX = 300;  // Fully Bent

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  display.clearDisplay();
  display.display();
}

void loop() {

  // Average 10 readings for stability
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(2);
  }

  int flexValue = sum / 10;

  // Convert sensor value to bend percentage
  int bendPercent = map(flexValue, FLEX_MIN, FLEX_MAX, 0, 100);
  bendPercent = constrain(bendPercent, 0, 100);

  // Progress bar width (0-120 pixels)
  int barWidth = map(flexValue, FLEX_MIN, FLEX_MAX, 0, 120);
  barWidth = constrain(barWidth, 0, 120);

  // OLED Display
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(30, 0);
  display.println("Flex Meter");

  // Raw Value
  display.setCursor(0, 18);
  display.print("Value: ");
  display.println(flexValue);

  // Bend Percentage
  display.setCursor(0, 32);
  display.print("Bend: ");
  display.print(bendPercent);
  display.println("%");

  // Progress Bar Border
  display.drawRect(4, 50, 120, 10, SSD1306_WHITE);

  // Filled Progress Bar
  display.fillRect(4, 50, barWidth, 10, SSD1306_WHITE);

  display.display();

  // Serial Monitor Output
  Serial.print("Raw Value: ");
  Serial.print(flexValue);
  Serial.print(" | Bend: ");
  Serial.print(bendPercent);
  Serial.println("%");

  delay(100);
}