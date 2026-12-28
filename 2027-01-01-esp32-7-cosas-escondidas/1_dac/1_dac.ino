// 1. Melodia sin modulo de audio (solo ESP32 original: el S3 no tiene DAC)
// GPIO25 -> capacitor de 10 uF (+ hacia el ESP32) -> entrada de un parlante de computadora con amplificador. GND con GND.
#include <math.h>
const int PATA = 25;
const float NOTAS[] = {523.25, 659.25, 783.99, 1046.5};  // do, mi, sol, do

void nota(float hz, int ms) {
  const int PASOS = 32;
  static uint8_t onda[PASOS];
  for (int i = 0; i < PASOS; i++) onda[i] = 128 + 60 * sin(2 * PI * i / PASOS);  // de 0 a 255: 256 escalones
  uint32_t paso_us = 1000000.0 / (hz * PASOS);
  uint32_t fin = millis() + ms;
  uint32_t t = micros();
  int i = 0;
  while ((int32_t)(fin - millis()) > 0) {
    dacWrite(PATA, onda[i++ % PASOS]);
    t += paso_us;
    while ((int32_t)(t - micros()) > 0) {}
  }
}

void setup() {}
void loop() {
  for (float hz : NOTAS) nota(hz, 250);
  dacWrite(PATA, 128);
  delay(1500);
}
