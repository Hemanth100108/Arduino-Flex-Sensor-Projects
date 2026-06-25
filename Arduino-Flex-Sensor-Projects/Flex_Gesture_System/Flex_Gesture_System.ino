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

String command = "";
String previousCommand = "";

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

  // Average 10 readings
  long sum = 0;

  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(2);
  }

  int flexValue = sum / 10;

  // Convert to bend percentage
  int bendPercent = map(flexValue,
                        FLEX_MIN,
                        FLEX_MAX,
                        0,
                        100);

  bendPercent = constrain(bendPercent, 0, 100);

  // Detect Gesture
  if (bendPercent <= 25)
    command = "STOP";
  else if (bendPercent <= 50)
    command = "LEFT";
  else if (bendPercent <= 75)
    command = "RIGHT";
  else
    command = "SELECT";

  // Bonus: Beep when command changes
  if (command != previousCommand) {
    tone(BUZZER_PIN, 1000, 120);
    previousCommand = command;
  }

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(20, 0);
  display.println("Gesture Mode");

  display.setCursor(0, 20);
  display.println("Command:");

  display.setTextSize(2);
  display.setCursor(20, 40);
  display.println(command);

  display.display();

  // Serial Monitor
  Serial.print("Flex: ");
  Serial.print(flexValue);
  Serial.print("  Bend: ");
  Serial.print(bendPercent);
  Serial.print("%  Command: ");
  Serial.println(command);

  delay(100);
}