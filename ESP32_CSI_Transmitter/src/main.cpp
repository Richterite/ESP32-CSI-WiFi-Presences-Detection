#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

const int CHANNEL = 1;

WiFiUDP udp;

// uint8_t csi_frame[] = {
//   0x08, 0x01,                         // Frame Control: Data frame
//   0x00, 0x00,                         // Duration
//   0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x6F, // Address 1 (Destination: Dummy Unicast MAC)
//   0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, // Address 2 (Source: Transmitter MAC)
//   0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, // Address 3 (BSSID)
//   0x00, 0x00,                         // Sequence Control
//   'P', 'I', 'N', 'G'                  // Payload
// };

void setup() {
  Serial.begin(115200);
  Serial.println("Starting WiFi CSI Transmitter...");

  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP32_RADAR_TX", "secret123", 1, 0);
  
  udp.begin(5555); 

  Serial.println("Transmitter AP Activated, Waiting Receiver . . .");

}

void loop() {
  if (WiFi.softAPgetStationNum() > 0) {
    udp.beginPacket(IPAddress(192, 168, 4, 2), 5555);
    udp.write((const uint8_t *)"PING", 4);
    udp.endPacket();
  }

  static unsigned long last_print = 0;
  if (millis() - last_print >= 1000) {
    if (WiFi.softAPgetStationNum() > 0) {
      Serial.println("Transmitting an OFDM unicast signal....");
    } else {
      Serial.println("Waiting for Receiver to connect...");
    }
    last_print = millis();
  }

  delay(20);
}