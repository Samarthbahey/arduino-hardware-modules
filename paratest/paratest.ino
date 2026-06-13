#include <Arduino.h>
#include <ESP32Servo.h>

// --- Servo Setup ---
Servo leftServo;
Servo rightServo;

const int servoLeftPin = 5;
const int servoRightPin = 4;

// --- Servo Properties ---
int leftPos = 0;
int rightPos = 0;

// --- Input Buffer ---
String inputString = "";

void setup() {
  Serial.begin(115200);

  // Allocate PWM timers
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  leftServo.setPeriodHertz(50);
  rightServo.setPeriodHertz(50);

  leftServo.attach(servoLeftPin, 500, 2400);
  rightServo.attach(servoRightPin, 500, 2400);

  // Neutral start
  leftServo.write(0);
  rightServo.write(180);

  Serial.println("🪂 Paraglider Dual Servo Manual Control (ESP32)");
  Serial.println("Format: L<angle> or R<angle> (e.g. L90, R45)");
  Serial.println("Note: Servos are mirrored. L0 == R180 (neutral).");
}

void loop() {
  // Read serial input
  while (Serial.available() > 0) {
    char inChar = Serial.read();

    if (inChar == '\n' || inChar == '\r') {
      processCommand(inputString);
      inputString = "";
    } else {
      inputString += inChar;
    }
  }
}

void processCommand(String cmd) {
  cmd.trim();
  if (cmd.length() < 2) return;  // too short

  char servoID = toupper(cmd.charAt(0));
  int angle = cmd.substring(1).toInt();

  angle = constrain(angle, 0, 180); // safety range

  if (servoID == 'L') {
    leftPos = angle;
    leftServo.write(leftPos);
    Serial.printf("Left Servo → %d°\n", leftPos);
  } 
  else if (servoID == 'R') {
    // Mirrored servo: 0° for L == 180° for R
    rightPos = 180 - angle;
    rightServo.write(rightPos);
    Serial.printf("Right Servo → %d° (mirrored from %d°)\n", rightPos, angle);
  } 
  else {
    Serial.println("⚠️ Invalid command. Use L<angle> or R<angle>.");
  }
}
