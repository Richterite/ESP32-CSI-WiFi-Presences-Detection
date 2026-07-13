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

  // WiFi.disconnect(true); // Disconnect from any previous WiFi connections to clear the WiFi state
  // WiFi.mode(WIFI_OFF);
  // delay(100);

  // // Wifi Access point
  // // AP mode used to make constant frame Beacon transmission, which is used for CSI extraction at the receiver side 
  // WiFi.mode(WIFI_AP); 

  // // Parameter: SSID: "ESP32_RADAR_TX"
  // //          Password: "secret123"
  // //          Channel: 1
  // //          Hidden SSID: No (0)
  // WiFi.softAP("ESP32_RADAR_TX", "secret123", CHANNEL, 0);
  // Serial.printf("Access Point \"%s\" started on channel %d\n", WiFi.softAPSSID().c_str(), CHANNEL);
}

void loop() {
  if (WiFi.softAPgetStationNum() > 0) {
    // Jika ada yang terkoneksi, bombardir dengan paket OFDM Unicast!
    udp.beginPacket(IPAddress(192, 168, 4, 2), 5555);
    udp.write((const uint8_t *)"PING", 4);
    udp.endPacket();
  }

  static unsigned long last_print = 0;
  if (millis() - last_print >= 1000) {
    if (WiFi.softAPgetStationNum() > 0) {
      Serial.println("Menembakkan gelombang OFDM Unicast...");
    } else {
      Serial.println("Menunggu Receiver terhubung..."); // Status santai saat tidak ada receiver
    }
    last_print = millis();
  }

  delay(20);
}