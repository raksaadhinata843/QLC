#ifdef MODE_TX_ESP32
 #include <WiFi.h>
#include <ArtnetWifi.h>

// Konfigurasi WiFi
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

// Artnet Setup
ArtnetWifi artnet;
const int universe = 0; // Pastikan sama dengan di QLC+

void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data, IPAddress remoteIP) {
  // Data DMX diterima di sini
  // data[0] adalah channel 1, data[1] adalah channel 2, dst.
  
  if (universe == ::universe) {
    // CONTOH: Mengontrol LED/Output berdasarkan Channel 1, 2, 3
    int redValue = data[0];
    int greenValue = data[1];
    int blueValue = data[2];

    // Lakukan sesuatu dengan nilai tersebut (misal: analogWrite ke pin LED)
    analogWrite(D1, redValue);
    analogWrite(D2, greenValue);
    analogWrite(D3, blueValue);
  }
}

void setup() {
  Serial.begin(115200);
  
  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  // Setup Artnet
  artnet.begin();
  artnet.setArtDmxCallback(onDmxFrame);
}

void loop() {
  // Fungsi ini wajib dipanggil terus menerus untuk menangkap paket
  artnet.read();
}
#endif

#ifdef MODE_RX_ESP8266
#include <ESP8266WiFi.h>
#include <ArtnetWifi.h>

// Konfigurasi WiFi
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

// Artnet Setup
ArtnetWifi artnet;
const int universe = 0; // Pastikan sama dengan di QLC+

void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data, IPAddress remoteIP) {
  // Data DMX diterima di sini
  // data[0] adalah channel 1, data[1] adalah channel 2, dst.
  
  if (universe == ::universe) {
    // CONTOH: Mengontrol LED/Output berdasarkan Channel 1, 2, 3
    int redValue = data[0];
    int greenValue = data[1];
    int blueValue = data[2];

    // Lakukan sesuatu dengan nilai tersebut (misal: analogWrite ke pin LED)
    analogWrite(D1, redValue);
    analogWrite(D2, greenValue);
    analogWrite(D3, blueValue);
  }
}

void setup() {
  Serial.begin(115200);
  
  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  // Setup Artnet
  artnet.begin();
  artnet.setArtDmxCallback(onDmxFrame);
}

void loop() {
  // Fungsi ini wajib dipanggil terus menerus untuk menangkap paket
  artnet.read();
}
#endif