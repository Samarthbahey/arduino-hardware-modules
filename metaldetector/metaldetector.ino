#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define OLED_ADDRESS 0x3C // OLED display I2C address

#define IR_SENSOR_PIN 2  // Digital IR sensor pin
#define HALL_SENSOR_PIN A0 // Hall effect sensor pin
#define BUZZER_PIN 3 // Buzzer pin

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);

  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  // Clear the buffer
  display.clearDisplay();
  display.display();

  // Initialize the digital IR sensor
  pinMode(IR_SENSOR_PIN, INPUT_PULLUP); // Use INPUT_PULLUP to enable internal pull-up resistor
  
  // Initialize the buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // Read sensor values
  int irValue = digitalRead(IR_SENSOR_PIN);
  int hallValue = analogRead(HALL_SENSOR_PIN);

  // Print sensor values to Serial Monitor
  Serial.print("IR Sensor: ");
  Serial.println(irValue);
  Serial.print("Hall Sensor: ");
  Serial.println(hallValue);

  // Check if metal is detected
  if (irValue == LOW || hallValue > 1023) {
    Serial.println("Metal Detected!"); // Print "Metal Detected" message on Serial Monitor

    // Activate the buzzer
    digitalWrite(BUZZER_PIN, HIGH);

    // Display "Metal Detected" on OLED screen
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Metal Detected!");
    display.display();
  } else {
    // Deactivate the buzzer
    digitalWrite(BUZZER_PIN, LOW);

    // Clear OLED screen if no metal detected
    display.clearDisplay();
    display.display();
  }

  delay(100); // Adjust delay as needed
}
