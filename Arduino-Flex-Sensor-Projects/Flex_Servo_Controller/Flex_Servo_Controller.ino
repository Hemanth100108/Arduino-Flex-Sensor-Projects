#include <Wire.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Servo fingerServo;

#define FLEX_PIN  A0
#define SERVO_PIN 9

// Calibrate according to your sensor
const int FLEX_MIN = 50;    // Straight
const int FLEX_MAX = 300;   // Fully Bent

int currentAngle = 0;

void setup() {

  Serial.begin(9600);

  fingerServo.attach(SERVO_PIN);
  fingerServo.write(0);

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

  // Convert flex value to servo angle
  int targetAngle = map(flexValue,
                        FLEX_MIN,
                        FLEX_MAX,
                        0,
                        180);

  targetAngle = constrain(targetAngle, 0, 180);

  // Smooth servo movement
  if (currentAngle < targetAngle) {
    currentAngle++;
  }
  else if (currentAngle > targetAngle) {
    currentAngle--;
  }

  fingerServo.write(currentAngle);

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(15, 0);
  display.println("ROBOTIC FINGER");

  display.setCursor(0, 22);
  display.print("Flex: ");
  display.println(flexValue);

  display.setCursor(0, 40);
  display.print("Servo: ");
  display.print(currentAngle);
  display.write(247); // degree symbol
  display.println();

  display.display();

  // Serial Monitor
  Serial.print("Flex: ");
  Serial.print(flexValue);
  Serial.print("  Servo: ");
  Serial.println(currentAngle);

  delay(10);
}