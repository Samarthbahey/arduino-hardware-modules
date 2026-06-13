#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();
  
  // Calibrate the MPU6050
  calibrateMPU6050();
  
  // Set Digital Low-Pass Filter to 5Hz
  mpu.setDLPFMode(6);
  
  // Set Gyro sensitivity to +/-250 degrees/s
  mpu.setFullScaleGyroRange(MPU6050_GYRO_FS_250);
  
  // Set Accelerometer sensitivity to +/-2g
  mpu.setFullScaleAccelRange(MPU6050_ACCEL_FS_2);
}

void loop() {
  // Read raw accelerometer and gyroscope data
  int16_t ax, ay, az;
  int16_t gx, gy, gz;
  mpu.getAcceleration(&ax, &ay, &az);
  mpu.getRotation(&gx, &gy, &gz);
  
  // Convert raw data to actual values (in m/s^2 and degrees/s)
  float accelX = ax / 16384.0;
  float accelY = ay / 16384.0;
  float accelZ = az / 16384.0;
  float gyroX = gx / 131.0;
  float gyroY = gy / 131.0;
  float gyroZ = gz / 131.0;
  
  // Print the values
  Serial.print("Accelerometer: ");
  Serial.print(accelX);
  Serial.print(", ");
  Serial.print(accelY);
  Serial.print(", ");
  Serial.println(accelZ);
  
  Serial.print("Gyroscope: ");
  Serial.print(gyroX);
  Serial.print(", ");
  Serial.print(gyroY);
  Serial.print(", ");
  Serial.println(gyroZ);
  
  delay(100);
}

void calibrateMPU6050() {
  // Display message to put the sensor in a stable position
  Serial.println("Calibrating MPU6050. Please put the sensor in a stable position...");
  delay(3000); // Delay to allow time for user to stabilize the sensor
  
  // Variables to hold accelerometer and gyro offsets
  int16_t ax_offset = 0, ay_offset = 0, az_offset = 0;
  int16_t gx_offset = 0, gy_offset = 0, gz_offset = 0;
  
  // Read accelerometer and gyro data and calculate offsets
  for (int i = 0; i < 1000; i++) {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    mpu.getAcceleration(&ax, &ay, &az);
    mpu.getRotation(&gx, &gy, &gz);
    
    ax_offset += ax;
    ay_offset += ay;
    az_offset += (az - 16384); // 16384 is the default value when sensor is at rest
    gx_offset += gx;
    gy_offset += gy;
    gz_offset += gz;
    
    delay(3); // Wait a short while before next reading
  }
  
  // Calculate average offsets
  ax_offset /= 1000;
  ay_offset /= 1000;
  az_offset /= 1000;
  gx_offset /= 1000;
  gy_offset /= 1000;
  gz_offset /= 1000;
  
  // Set the offsets to the MPU6050
  mpu.setXAccelOffset(ax_offset);
  mpu.setYAccelOffset(ay_offset);
  mpu.setZAccelOffset(az_offset);
  mpu.setXGyroOffset(gx_offset);
  mpu.setYGyroOffset(gy_offset);
  mpu.setZGyroOffset(gz_offset);
  
  Serial.println("Calibration complete.");
}
