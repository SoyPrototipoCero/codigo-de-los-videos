// 6. El perro guardian, mirando hacia tu loop (ESP32 original, S3 y C3)
// Sin conexiones: solo la placa y el monitor serie a 115200. A los 10 segundos se cuelga a proposito.
#include "esp_system.h"
void setup() {
  Serial.begin(115200);
  delay(200);
  if (esp_reset_reason() == ESP_RST_TASK_WDT) Serial.println("Volvi: me reinicio el perro guardian");
  enableLoopWDT();                       // <- la linea que falta de fabrica
}
void loop() {
  Serial.printf("Sigo vivo: %lu s\n", millis() / 1000);
  delay(1000);                           // cada vuelta de loop le avisa sola al perro
  if (millis() > 10000) { Serial.println("Me cuelgo"); while (true) {} }
}
