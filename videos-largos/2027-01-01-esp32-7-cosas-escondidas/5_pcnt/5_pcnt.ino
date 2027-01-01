// 5. Cuenta los pulsos de un encoder sin ocupar el programa (ESP32 original y S3)
// Salida A del encoder -> GPIO4, salida B -> GPIO5 (a 3,3 V, nunca 5 V). GND comun.
// PRUEBA = 1: sin encoder. Une GPIO18 con GPIO4: el propio ESP32 genera 30.000 pulsos por segundo.
#define PRUEBA 1
#include "driver/pulse_cnt.h"
pcnt_unit_handle_t unidad;

void setup() {
  Serial.begin(115200);
  pcnt_unit_config_t u = {};
  u.low_limit = -30000; u.high_limit = 30000; u.flags.accum_count = 1;   // acumula al llegar al tope
  ESP_ERROR_CHECK(pcnt_new_unit(&u, &unidad));
  pcnt_chan_config_t c = {};
  c.edge_gpio_num = 4; c.level_gpio_num = PRUEBA ? -1 : 5;
  pcnt_channel_handle_t canal;
  ESP_ERROR_CHECK(pcnt_new_channel(unidad, &c, &canal));
  ESP_ERROR_CHECK(pcnt_channel_set_edge_action(canal, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD));
  if (!PRUEBA) ESP_ERROR_CHECK(pcnt_channel_set_level_action(canal, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));
  ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unidad, 30000));             // sin estos avisos no acumula
  ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unidad, -30000));
  ESP_ERROR_CHECK(pcnt_unit_enable(unidad));
  ESP_ERROR_CHECK(pcnt_unit_clear_count(unidad));
  ESP_ERROR_CHECK(pcnt_unit_start(unidad));
#if PRUEBA
  ledcAttach(18, 30000, 8); ledcWrite(18, 128);
#endif
}
void loop() {
  int antes, ahora;
  pcnt_unit_get_count(unidad, &antes);
  uint32_t t = micros();
  delay(500);                                                           // el programa "se duerme"...
  pcnt_unit_get_count(unidad, &ahora);
  t = micros() - t;
  Serial.printf("Contados en medio segundo: %d (%.0f por segundo). Total: %d\n", ahora - antes, (ahora - antes) * 1e6 / t, ahora);
}
