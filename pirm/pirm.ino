#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// Constants for the OLED display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Ultrasonic sensor pins
const int trigPin = 9;  // Trigger pin for ultrasonic sensor
const int echoPin = 10;  // Echo pin for ultrasonic sensor

// PIR sensor pin
const int pirPin = 8;  // PIR sensor pin

// GPS module pins
const int gpsRxPin = 4; // RX pin of GPS
const int gpsTxPin = 5; // TX pin of GPS

// Create SoftwareSerial for GPS
SoftwareSerial gpsSerial(gpsRxPin, gpsTxPin);
TinyGPSPlus gps;

void setup() {
  Serial.begin(9600);
  
  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Loop forever if display initialization fails
  }
  
  display.display();
  delay(2000);
  display.clearDisplay();
  
  // Initialize the ultrasonic sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize the PIR sensor
  pinMode(pirPin, INPUT);

  // Initialize GPS serial
  gpsSerial.begin(9600);
}

void loop() {
  // Read ultrasonic sensor
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.034) / 2;  // Distance in cm

  // Read PIR sensor
  int pirState = digitalRead(pirPin);

  // Read GPS data
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Display readings on OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  
  display.print("Distance: ");
  display.print(distance);
  display.println(" cm");
  
  display.print("PIR State: ");
  display.println(pirState == HIGH ? "Motion detected" : "No motion");

  // Check for GPS location, altitude, satellites, and HDOP
  if (gps.location.isUpdated()) {
    display.print("Lat: ");
    display.print(gps.location.lat(), 6);
    display.print(" Lon: ");
    display.print(gps.location.lng(), 6);
    
    if (gps.altitude.isUpdated()) {
      display.print(" Alt: ");
      display.print(gps.altitude.meters()); // Altitude in meters
      display.println(" m");
    } else {
      display.println(" Alt: No data");
    }

    // Display number of satellites
    if (gps.satellites.isUpdated()) {
      display.print("Satellites: ");
      display.println(gps.satellites.value());
    } else {
      display.println("Satellites: No data");
    }

    // Display HDOP
    if (gps.hdop.isUpdated()) {
      display.print("HDOP: ");
      display.print(gps.hdop.hdop(), 2); // HDOP value with two decimal points
    } else {
      display.println("HDOP: No data");
    }
  } else {
    display.println("GPS: No fix");
  }

  display.display();
  
  // Serial print for debugging
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("PIR State: ");
  Serial.println(pirState == HIGH ? "Motion detected" : "No motion");

  if (gps.location.isUpdated()) {
    Serial.print("Latitude: ");
    Serial.print(gps.location.lat(), 6);
    Serial.print(" Longitude: ");
    Serial.print(gps.location.lng(), 6);
    
    if (gps.altitude.isUpdated()) {
      Serial.print(" Altitude: ");
      Serial.print(gps.altitude.meters()); // Altitude in meters
      Serial.println(" m");
    } else {
      Serial.println(" Altitude: No data");
    }

    // Serial print number of satellites
    if (gps.satellites.isUpdated()) {
      Serial.print("Satellites: ");
      Serial.println(gps.satellites.value());
    } else {
      Serial.println("Satellites: No data");
    }

    // Serial print HDOP
    if (gps.hdop.isUpdated()) {
      Serial.print("HDOP: ");
      Serial.println(gps.hdop.hdop(), 2); // HDOP value with two decimal points
    } else {
      Serial.println("HDOP: No data");
    }
  } else {
    Serial.println("GPS: No fix");
  }

  delay(1000); // Update every second
}
