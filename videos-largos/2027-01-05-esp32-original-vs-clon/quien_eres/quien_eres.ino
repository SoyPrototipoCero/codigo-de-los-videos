/*
  ¿Quién eres? - Soy Prototipo Cero
  Le pregunta al chip de tu ESP32 su modelo, su revisión y su dirección MAC,
  y mide la señal del wifi para comparar dos placas en el mismo sitio.

  1. Sube el programa y abre el Monitor serie a 115200.
  2. Copia los primeros seis dígitos de la MAC y búscalos en la lista pública de la IEEE:
     https://standards-oui.ieee.org/
     Si el chip es de Espressif, ahí sale «Espressif Inc.».
  3. Para la prueba de la antena, escribe tu red y tu clave abajo. Deja las dos placas en el
     mismo sitio, una a la vez, y compara: la que marque más cerca de cero escucha mejor.

  Placa: cualquier ESP32 (Arduino-ESP32 de Espressif, versión 3.x).
*/
#include <WiFi.h>

const char* RED   = "";   // el nombre de tu wifi (2,4 GHz). Vacío: se salta la prueba 3
const char* CLAVE = "";   // su clave

// getEfuseMac() entrega los seis bytes al revés: el primero de la MAC es el más bajo.
void imprimeMac(uint64_t mac) {
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", (unsigned)((mac >> (8 * i)) & 0xFF));
    if (i < 5) Serial.print(":");
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  int rev = ESP.getChipRevision();          // 301 quiere decir 3.1
  Serial.println();
  Serial.printf("Modelo:   %s\n", ESP.getChipModel());
  Serial.printf("Revision: %d.%d\n", rev / 100, rev % 100);
  Serial.printf("Nucleos:  %d\n", ESP.getChipCores());
  Serial.printf("Memoria:  %u MB\n", (unsigned)(ESP.getFlashChipSize() / (1024 * 1024)));
  Serial.print("MAC:      ");
  imprimeMac(ESP.getEfuseMac());

  if (strlen(RED) == 0) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(RED, CLAVE);
  Serial.print("Conectando");
  for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " listo" : " no se pudo conectar");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) { delay(1000); return; }

  long suma = 0;                            // el promedio de 20 lecturas: una sola engaña
  for (int i = 0; i < 20; i++) { suma += WiFi.RSSI(); delay(100); }
  Serial.printf("Senal: %ld dBm (mas cerca de cero, mejor)\n", suma / 20);
}
