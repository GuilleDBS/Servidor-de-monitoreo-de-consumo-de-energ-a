// ---------------------------
// MEDIDOR DE EJEMPLO
// ---------------------------
#include <SPI.h>
#include <LoRa.h>

#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS     5
#define LORA_RST   14
#define LORA_DIO0   2

unsigned long ultimoEnvio = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Iniciando LoRa...");

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setSPI(SPI);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("Error al iniciar LoRa. Revisar conexiones!");
    while (1);
  }

  Serial.println("LoRa OK. Enviando datos cada 2 segundos...");
}

String obtenerHora() {
  unsigned long ms = millis() / 1000;  // segundos desde inicio
  int h = (ms / 3600) % 24;
  int m = (ms % 3600) / 60;
  int s = ms % 60;

  char buffer[20];
  sprintf(buffer, "%02d:%02d:%02d", h, m, s);
  return String(buffer);
}

void loop() {
  if (millis() - ultimoEnvio >= 2000) {
    ultimoEnvio = millis();

    float consumo = random(1, 11);  
    String horaActual = obtenerHora();

    // MENSAJE FINAL CON SALTO DE LÍNEA
    String mensaje = "  " + String(consumo) + " kWh";

    // Enviar por LoRa
    LoRa.beginPacket();
    LoRa.print(mensaje);
    LoRa.endPacket();

    Serial.println("Enviado por LoRa:");
    Serial.println(mensaje);
  }
}
