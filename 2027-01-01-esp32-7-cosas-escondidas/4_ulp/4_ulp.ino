// 4. El ULP mide un termistor mientras el ESP32 original duerme, y lo despierta si se calienta
// 3V3 -> termistor NTC 10k -> GPIO36 (VP) -> resistencia 10k -> GND. Mas calor = numero mas alto.
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "esp32/ulp.h"
#include "ulp_adc.h"
const int LIMITE = 1500;                 // ajustalo con el valor que imprime al despertar (0 a 4095)
enum { DATO = 0, PROGRAMA = 16 };        // posiciones en la memoria RTC lenta

void setup() {
  Serial.begin(115200);
  delay(200);
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_ULP)
    Serial.printf("El ULP toco la campana. Medida: %u\n", (unsigned)(RTC_SLOW_MEM[DATO] & 0xFFFF));

  ulp_adc_cfg_t cfg = {};
  cfg.adc_n = ADC_UNIT_1; cfg.channel = ADC_CHANNEL_0;
  cfg.width = ADC_BITWIDTH_12; cfg.atten = ADC_ATTEN_DB_12; cfg.ulp_mode = ADC_ULP_MODE_FSM;
  ESP_ERROR_CHECK(ulp_adc_init(&cfg));

  const ulp_insn_t programa[] = {
    I_MOVI(R1, DATO),
    I_ADC(R0, 0, 0),                     // mide el canal 0 del ADC1
    I_ST(R0, R1, 0),                     // guarda la medida
    M_BL(1, LIMITE),                     // si es menor que el limite, a seguir durmiendo
    I_WAKE(),                            // si no, despierta a los grandes
    M_LABEL(1),
    I_HALT(),
  };
  size_t n = sizeof(programa) / sizeof(ulp_insn_t);
  ESP_ERROR_CHECK(ulp_process_macros_and_load(PROGRAMA, programa, &n));
  ulp_set_wakeup_period(0, 1000000);     // una mirada por segundo
  ESP_ERROR_CHECK(esp_sleep_enable_ulp_wakeup());
  ESP_ERROR_CHECK(ulp_run(PROGRAMA));
  Serial.println("A dormir");
  Serial.flush();
  esp_deep_sleep_start();
}
void loop() {}
