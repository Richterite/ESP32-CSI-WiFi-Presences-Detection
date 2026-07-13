#include <Arduino.h>
#include <WiFi.h>
#include "esp_wifi.h"



const int CHANNEL = 1;

void csi_rx_callback(void *ctx, wifi_csi_info_t *data){
  if (data == NULL || data->buf == NULL){
    return;
  }

  // Get Macro signal RSSI as a reference
  // int8_t rssi = data->rx_ctrl.rssi; 
  int8_t *csi_buf = (int8_t *)data->buf;

  Serial.printf("CSI,%d", data->len);
  for (int i = 0; i < data->len; i++){
    Serial.printf(",%d", csi_buf[i]);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  

  // connect to STA Wifi
  WiFi.mode(WIFI_STA);
  WiFi.begin("ESP32_RADAR_TX", "secret123");

  Serial.print("Connecting to Transmitter");
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[SUCCESS] Connected to Transmitter!");


  wifi_csi_config_t csi_config = {};
    csi_config.lltf_en = true;
    csi_config.htltf_en = true;
    csi_config.channel_filter_en = true;


  
  ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi_config));
  ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(csi_rx_callback, NULL));
  ESP_ERROR_CHECK(esp_wifi_set_csi(true));

  Serial.println("Sytem initialized, waiting for CSI data...");
}


void loop() {
  delay(1000);
}
