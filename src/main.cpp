#include <ArtnetWiFi.h>

// ====================================================================
// --- TX CONFIGURATION ESP32---
// ====================================================================

#ifdef MODE_TX_ESP32
 #include <WiFi.h>
 #include <esp_now.h>

// Konfigurasi WiFi
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

// Artnet Setup
ArtnetWiFiSender artnet;
const String target_ip = "192.168.1.200";
uint16_t universe = 1;

const uint16_t size = 512;
uint8_t data[size];
uint8_t value = 0;

void setup() {
  Serial.begin(115200);
  
  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  // Setup Artnet
  artnet.begin();
}

void loop() {
    value = (millis() / 4) % 256;
    memset(data, value, size);

    artnet.setArtDmxData(data, size);
    artnet.streamArtDmxTo(target_ip, universe);
}
#endif

// ====================================================================
// --- RX CONFIGURATION ESP8266---
// ====================================================================

#ifdef MODE_RX_ESP8266
#include <ESP8266WiFi.h>
#include <espnow.h>

// Konfigurasi WiFi
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";
const IPAddress ip(192, 168, 1, 201);
const IPAddress gateway(192, 168, 1, 1);
const IPAddress subnet_mask(255, 255, 255, 0);

const int pinRed = 25;
const int pinGreen = 26;
const int pinBlue = 27;

// Artnet Setup
ArtnetWiFiReceiver artnet;
const int universe = 0; // Pastikan sama dengan di QLC+

void setup() {
  Serial.begin(115200);
  
  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  
  pinMode(pinRed, OUTPUT);
  pinMode(pinGreen, OUTPUT);
  pinMode(pinBlue, OUTPUT);

  // Setup Artnet
  artnet.begin();
  artnet.subscribeArtDmxUniverse(1, [&](const uint8_t *data, uint16_t size, const ArtDmxMetadata &metadata, const ArtNetRemoteInfo &remote) {
    analogWrite(pinRed, data[0] * 4);
    analogWrite(pinGreen, data[1] * 4);
    analogWrite(pinBlue, data[2] * 4);
  });
}

void loop() {
  artnet.parse();
}
#endif