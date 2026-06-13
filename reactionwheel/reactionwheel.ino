#include <Wire.h>
#include <MPU9250.h>
#include <ESP32Servo.h>

MPU9250 mpu;
Servo esc1, esc2;

const int esc1Pin = 5;   // ESC 1 on GPIO 5
const int esc2Pin = 18;  // ESC 2 on GPIO 18

// PID Control Parameters
float setpoint = 0;  // Target angular velocity (stabilization)
float Kp = 1.2, Ki = 0.4, Kd = 0.05;  
float prevError = 0, integral = 0;

// Throttle control
int manualThrottle = 1500;  // Default throttle (manual control)
const int minThrottle = 1400;  // Prevents low speed issues
const int maxThrottle = 1650;  // Limits max speed

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!mpu.setup(0x68)) {
        Serial.println("MPU9250 not found!");
        while (1);
    }

    esc1.attach(esc1Pin, 1000, 2000);  // ESC 1 PWM Range
    esc2.attach(esc2Pin, 1000, 2000);  // ESC 2 PWM Range

    delay(2000);  // ESC Initialization delay

    Serial.println("Use '+' to increase speed, '-' to decrease speed.");
}

void loop() {
    mpu.update();
    float angularVelocity = mpu.getGyroZ();  // Read Gyro Z-axis (Yaw Rotation)

    // PID Calculation
    float error = setpoint - angularVelocity;
    integral += error;
    float derivative = error - prevError;
    float output = (Kp * error) + (Ki * integral) + (Kd * derivative);
    prevError = error;

    // Adjust Motor Throttle (User-Controlled + PID Stabilization)
    int throttle1 = constrain(manualThrottle + output, minThrottle, maxThrottle);
    int throttle2 = constrain(manualThrottle - output, minThrottle, maxThrottle);

    esc1.writeMicroseconds(throttle1);
    esc2.writeMicroseconds(throttle2);

    // Read Serial Input for Manual Control
    if (Serial.available()) {
        char command = Serial.read();
        if (command == '+') {
            manualThrottle = constrain(manualThrottle + 10, minThrottle, maxThrottle);
        } else if (command == '-') {
            manualThrottle = constrain(manualThrottle - 10, minThrottle, maxThrottle);
        }
    }

    // Debugging Output
    Serial.print("GyroZ: "); Serial.print(angularVelocity);
    Serial.print(" | Motor1: "); Serial.print(throttle1);
    Serial.print(" | Motor2: "); Serial.print(throttle2);
    Serial.print(" | Manual Throttle: "); Serial.println(manualThrottle);

    delay(10);
}
