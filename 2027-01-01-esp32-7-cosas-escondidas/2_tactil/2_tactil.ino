// 2. Boton escondido detras de un plastico delgado (ESP32 original y S3)
// Papel de aluminio -> cable -> GPIO4. Lampara de prueba: LED con resistencia de 220 ohmios en GPIO16 y GND.
// No toques el aluminio durante el primer segundo: ahi mide el valor en reposo.
const int PATA = 4, LED = 16;
float reposo = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  for (int i = 0; i < 20; i++) { reposo += touchRead(PATA) / 20.0; delay(50); }
}
void loop() {
  float v = touchRead(PATA);
#if CONFIG_IDF_TARGET_ESP32
  bool tocando = v < reposo * 0.8;   // ESP32 original: al tocar, BAJA
#else
  bool tocando = v > reposo * 1.2;   // ESP32-S3: al tocar, SUBE
#endif
  digitalWrite(LED, tocando);
  Serial.printf("reposo %.0f  ahora %.0f  %s\n", reposo, v, tocando ? "TOCANDO" : "-");
  delay(50);
}
