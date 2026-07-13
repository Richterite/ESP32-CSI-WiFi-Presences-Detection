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
  // Serial.println("Initializing WIFI Sensing...");

  // connect to STA Wifi
  WiFi.mode(WIFI_STA);
  WiFi.begin("ESP32_RADAR_TX", "secret123");

  Serial.print("Connecting to Transmitter");
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[SUCCESS] Connected to Transmitter!");

  

  // esp_err_t ret = nvs_flash_init();
  // if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
  //   ESP_ERROR_CHECK(nvs_flash_erase());
  //   ret = nvs_flash_init();
  // }
  // ESP_ERROR_CHECK(ret);

  // delay(2000); // wait for serial to iniitalize
  // Serial.println("Iniitalizing WIFI Sensing...");


  // Iniitalize TCP/IP Stack and event loop ESP32
  // ESP_ERROR_CHECK(esp_netif_init());
  // ESP_ERROR_CHECK(esp_event_loop_create_default());

  // Initialize WIFI with standard configuration
  // wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  // ESP_ERROR_CHECK(esp_wifi_init(&cfg));

  // set wifi to use RAM
  // ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));

  // set WIFI Mode to NULL/Monitor mode
  // ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_NULL));
  // ESP_ERROR_CHECK(esp_wifi_start());


  wifi_csi_config_t csi_config = {};
    csi_config.lltf_en = true;
    csi_config.htltf_en = true;
    csi_config.channel_filter_en = true;


  
  ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi_config));
  ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(csi_rx_callback, NULL));
  ESP_ERROR_CHECK(esp_wifi_set_csi(true));

  // ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi_config));
  // ESP_ERROR_CHECK(esp_wifi_set_csi(true));

  // ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(csi_rx_callback, NULL));

  // ESP_ERROR_CHECK(esp_wifi_set_promiscuous(true));
  // // Set to another channel (exp: 6) if theres no CSI data received in first channel
  // ESP_ERROR_CHECK(esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE));
  Serial.println("Sytem initialized, waiting for CSI data...");
}


void loop() {
  // static int current_channel = 1;

  // esp_wifi_set_channel(current_channel, WIFI_SECOND_CHAN_NONE);
  // Serial.printf("Scanning Channel %d...\n", current_channel);

  // current_channel++;
  // if (current_channel > 11) { 
  //   current_channel = 1;
  // }

  delay(1000);
}
