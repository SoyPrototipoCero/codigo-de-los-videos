// Sube código a tu ESP32 sin cable (OTA) · Soy Prototipo Cero
// La primera vez se carga con el cable USB. Después, por wifi.

#include <WiFi.h>
#include <ArduinoOTA.h>

const char* red = "TU_WIFI";
const char* clave = "TU_CLAVE";

void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(red, clave);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  ArduinoOTA.setHostname("techo");               // el nombre que sale en la lista de puertos
  ArduinoOTA.setPassword("PON_UNA_CONTRASEÑA");  // te la pide al subir
  ArduinoOTA.begin();
}

void loop() {
  ArduinoOTA.handle();  // nunca la quites, en ningún programa que mandes
  // aquí va lo tuyo, sin delay largos
}
