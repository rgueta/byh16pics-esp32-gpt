#include "esp_camera.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <exception>

const char* ssid = "FamGuEst_2.4";
const char* password = "l0l1t@..:)";

String uploadUrl = "http://192.168.1.185:5000/upload";  // Flask/Node/etc

void startCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_sccb_sda = 26;
  config.pin_sccb_scl = 27;
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  config.frame_size = FRAMESIZE_SVGA;  // 800x600 ideal para placas
  // config.frame_size = FRAMESIZE_VGA;     // 640x480
  // config.frame_size = FRAMESIZE_QVGA;    // 320x240

  config.jpeg_quality = 12;
  config.fb_count = 2;


  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
      Serial.printf("Camera init failed: 0x%x\n", err);
  }
}

void setup() {
  Serial.begin(115200);

  // ---- con calidad de 320x240  ---------------------


  // ------ varias pruebas ------------------------
  // WiFi.setSleep(false); //esta opcion se habilita para las 3 opciones
  // WiFi.setTxPower(WIFI_POWER_19_5dBm);  // máxima potencia, solo 2 pics
  // WiFi.setTxPower(WIFI_POWER_15dBm);  // media potencia 4 pics
  // WiFi.setTxPower(WIFI_POWER_17dBm);  // mayor alcance, 10 pics en 1hr, 8s delay

  // ----Máxima estabilidad (mi recomendación para ESP32-CAM) ------
  // Esta combinacion es la mejor 200 pics en 1hr, 8s delay
  //   ===== Ningun fallo  =========
  //
  // WiFi.setSleep(WIFI_PS_MIN_MODEM);  // Balanced
  // WiFi.setTxPower(WIFI_POWER_15dBm);

  // ----fin pruebas a 320x240  ------------------------------

  // -------- Con calidad 640x480   ---------
  // 50 pics en 15 minutos 8s delay, solo 1 fallo
  // WiFi.setSleep(WIFI_PS_MIN_MODEM);  // Balanced
  // WiFi.setTxPower(WIFI_POWER_15dBm);

 // -------- fin calidad 640x480   ---------

 // -------- Con calidad 800x600   ---------
 // 4 pics en 10 minutos 8s delay, solo 6 fallos
 // 16 pics en 10 minutos 10s delay, solo 8 fallos
 // 26 pics en 10 minutos 12s delay, 3 fallos
 // 9 pics en 10 minutos 14s delay,  6 fallos
 // 35 pics en 15 minutos 15s delay,  1 fallos, 2 pruebas
 //
 WiFi.setSleep(WIFI_PS_MIN_MODEM);  // Balanced
 WiFi.setTxPower(WIFI_POWER_15dBm);

// -------- fin calidad 800x600   ---------

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED){
      // WiFi.reconnect();
      delay(100);
      Serial.print(".");
  }
Serial.printf("Wifi conectado, RSSI: %d dBm\n", WiFi.RSSI());
startCamera();
}

void loop() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb){
      Serial.printf("return !fb");
      return;
  }

  try{
    Serial.printf("RSSI: %d dBm\n", WiFi.RSSI());
    HTTPClient http;
    http.begin(uploadUrl);
    http.addHeader("Content-Type", "image/jpeg");

    int code = http.POST(fb->buf, fb->len);
    Serial.println(code);

    http.end();
    esp_camera_fb_return(fb);

  }catch(const std::exception& e){
      Serial.printf("Error: ", e);
  }

  delay(15000);  // evita saturación
}
