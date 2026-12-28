// 3. Tira WS2812B con el RMT, sin librerias (ESP32 original, S3 y C3)
// GPIO4 -> 74AHCT125 (alimentado a 5 V) -> DIN de la tira. La tira, con su propia fuente de 5 V. GND comun.
const int PATA = 4, LEDS = 300;
static rmt_data_t pulsos[LEDS * 24];

void color(int n, uint8_t r, uint8_t g, uint8_t b) {
  uint32_t grb = ((uint32_t)g << 16) | (r << 8) | b;
  for (int i = 0; i < 24; i++) {
    bool uno = grb & (1UL << (23 - i));
    rmt_data_t &p = pulsos[n * 24 + i];   // reloj de 10 MHz: 1 = 0,1 us
    p.level0 = 1; p.duration0 = uno ? 8 : 4;
    p.level1 = 0; p.duration1 = uno ? 4 : 8;
  }
}
void setup() {
  Serial.begin(115200);
  if (!rmtInit(PATA, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_2, 10000000)) Serial.println("No arranco el RMT");
}
void loop() {
  static int pos = 0;
  for (int i = 0; i < LEDS; i++) color(i, 0, 0, (i + pos) % 10 == 0 ? 60 : 4);
  rmtWrite(PATA, pulsos, LEDS * 24, RMT_WAIT_FOR_EVER);
  pos++;
  delay(30);
}
