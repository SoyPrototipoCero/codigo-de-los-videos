// 1. Musica sin modulo de audio (solo ESP32 original: el S3 no tiene DAC)
// GPIO25 -> capacitor de 10 uF (+ hacia el ESP32) -> entrada de un parlante de computadora con amplificador. GND con GND.
// La musica del video va en musica.h: 16 000 numeros por segundo, cada uno un escalon de 0 a 255.
#include "musica.h"
const int PATA = 25;

void setup() {}

void loop() {
  uint32_t t = micros();
  for (uint32_t i = 0; i < MUESTRAS; i++) {
    dacWrite(PATA, MUSICA[i]);        // el escalon que toca
    t += (i & 1) ? 62 : 63;           // 62,5 us de promedio: 16 000 por segundo
    while ((int32_t)(t - micros()) > 0) {}
  }
  dacWrite(PATA, 128);                // silencio: a la mitad
  delay(1500);
}
