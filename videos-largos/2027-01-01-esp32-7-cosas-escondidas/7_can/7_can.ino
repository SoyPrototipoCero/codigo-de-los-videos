// 7. Dos ESP32 hablando por CAN (ESP32 original, S3 y C3). Carga el mismo programa en los dos.
// En cada placa: GPIO5 -> D del SN65HVD230, GPIO4 -> R, Rs -> GND, 3V3 y GND. CANH con CANH, CANL con CANL.
// Una resistencia de 120 ohmios entre CANH y CANL en cada punta del cable.
// En un carro: SOLO ESCUCHAR = 1, la velocidad de ese carro y sin resistencia de 120 ohmios.
#define SOLO_ESCUCHAR 0
#include "driver/twai.h"
void setup() {
  Serial.begin(115200);
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_5, GPIO_NUM_4, SOLO_ESCUCHAR ? TWAI_MODE_LISTEN_ONLY : TWAI_MODE_NORMAL);
  twai_timing_config_t t = TWAI_TIMING_CONFIG_100KBITS();
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  ESP_ERROR_CHECK(twai_driver_install(&g, &t, &f));
  ESP_ERROR_CHECK(twai_start());
}
void loop() {
  static uint32_t ultimo = 0, n = 0;
  if (!SOLO_ESCUCHAR && millis() - ultimo > 1000) {
    ultimo = millis();
    twai_message_t m = {};
    m.identifier = 0x123; m.data_length_code = 4;
    memcpy(m.data, &n, 4); n++;
    Serial.println(twai_transmit(&m, pdMS_TO_TICKS(100)) == ESP_OK ? "Enviado" : "Nadie contesta: revisa el traductor");
  }
  twai_message_t r;
  if (twai_receive(&r, pdMS_TO_TICKS(20)) == ESP_OK) {
    Serial.printf("Llego id 0x%lx:", (unsigned long)r.identifier);
    for (int i = 0; i < r.data_length_code; i++) Serial.printf(" %02x", r.data[i]);
    Serial.println();
  }
}
