#include <SPI.h>
#include <LoRa.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>

// ---------------------------
// PINES LORA (los recomendados)
// ---------------------------
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS     5
#define LORA_RST   14
#define LORA_DIO0   2

// ---------------------------
// PINES OLED (los recomendados)
// ---------------------------
#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_RST U8X8_PIN_NONE

// OLED con U8G2
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, OLED_RST, OLED_SCL, OLED_SDA);

// ---------------------------
// CONFIG WIFI
// ---------------------------
const char* ssid     = "NOMBRE_WIFI";
const char* password = "password";

// Server en tu notebook (Python o Node)
String serverURL = "http://172.16.237.231:5000/datos";

void conectarWiFi() {
  u8g2.clearBuffer();
  u8g2.drawStr(0, 15, " Conectando WiFi");
  u8g2.sendBuffer();

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  u8g2.clearBuffer();
  u8g2.drawStr(0, 15, " WiFi OK");
  u8g2.sendBuffer();
  delay(500);
}

void enviarAserver(String texto) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonBody = "{\"consumo\":\"" + texto + "\"}";
    http.POST(jsonBody);
    http.end();
  }
}

void setup() {
  Serial.begin(115200);

  // -------- OLED --------
  Wire.begin(OLED_SDA, OLED_SCL);
  u8g2.begin();
  u8g2.setFont(u8g2_font_unifont_t_symbols);

  u8g2.clearBuffer();
  u8g2.drawStr(0, 15, " INICIANDO...");
  u8g2.sendBuffer();

  // -------- WiFi --------
  conectarWiFi();

  // -------- LoRa --------
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setSPI(SPI);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {   // Cambiar a 433E6 si tu módulo es 433 MHz
    u8g2.clearBuffer();
    u8g2.drawStr(0, 15, " ERROR LORA");
    u8g2.drawStr(0, 35, " Revisar Pines");
    u8g2.sendBuffer();
    while (1);
  }

  u8g2.clearBuffer();
  u8g2.drawStr(0, 15, " LORA OK");
  u8g2.drawStr(0, 35, " Esperando...");
  u8g2.sendBuffer();
}

void loop() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    // Mostrar en la pantalla
    u8g2.clearBuffer();
    u8g2.drawStr(0, 15, " RECIBIDO:");
    u8g2.drawStr(0, 35, incoming.c_str());
    u8g2.sendBuffer();

    // Enviar a tu notebook
    enviarAserver(incoming);

    Serial.println("Enviado a server: " + incoming);
  }
}
