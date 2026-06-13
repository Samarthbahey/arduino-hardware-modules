#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

const int localPort = 12345;  // Local port to listen on

WiFiUDP udp;

void setup() {
  Serial.begin(115200);
  WiFi.begin("Redmi Note 9 Pro Max", "patanahin");  // Connect to WiFi

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  udp.begin(localPort);  // Start listening on local port
}

void loop() {
  int packetSize = udp.parsePacket();
  
  if (packetSize) {
    char packet[255];
    int len = udp.read(packet, 255);
    
    if (len > 0) {
      packet[len] = 0;  // Null-terminate the packet
    }
    
    // Print the received message
    Serial.println("Received: " + String(packet));
  }
  
  delay(1000);  // Check for data every second
}
