# Tu ESP32 de $5 trae 7 cosas escondidas

📅 1 de enero de 2027

> Los archivos de este video están en [videos-largos/2027-01-01-esp32-7-cosas-escondidas](../videos-largos/2027-01-01-esp32-7-cosas-escondidas).

Siete programas cortos, uno por cada función que ya viene dentro del ESP32.

## Cómo cargarlos

1. En Arduino IDE, instala el paquete **esp32 de Espressif**, versión **4.0.0**.
2. Abre el archivo `.ino` de la carpeta que quieras y elige tu placa.
3. Abre el monitor serie a **115200**.

## Cuál trae tu placa

| | ESP32 original | ESP32-S3 | ESP32-C3 |
|---|:---:|:---:|:---:|
| [1. DAC](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/1_dac/1_dac.ino): sonido | ✔ | – | – |
| [2. Táctil](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/2_tactil/2_tactil.ino): botón escondido | ✔ | ✔ | – |
| [3. RMT](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/3_rmt/3_rmt.ino): tira de luces | ✔ | ✔ | ✔ |
| [4. ULP](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/4_ulp/4_ulp.ino): vigila dormido | ✔ | ✔ (otro código) | – |
| [5. PCNT](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/5_pcnt/5_pcnt.ino): cuenta pulsos | ✔ | ✔ | – |
| [6. Watchdog](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/6_watchdog/6_watchdog.ino): perro guardián | ✔ | ✔ | ✔ |
| [7. CAN](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/7_can/7_can.ino): dos placas por cable | ✔ | ✔ | ✔ |

El programa 4 es para el ESP32 original.

## Conexiones

Une siempre el GND de todo. Las patas del ESP32 trabajan a 3,3 V: nunca les metas 5 V.

Los dibujos son de una placa ESP32 de 30 patas. Si la tuya es otra (S3, C3 o de 38 patas), busca el mismo número de GPIO: cambia de lugar.

### 1. DAC

![Conexión 1: del GPIO25 al capacitor y al plug del parlante; GND al cuerpo del plug](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/1_dac.png)

- GPIO25 → capacitor de 10 µF (el + hacia el ESP32) → entrada de un parlante de computadora con amplificador.
- En el plug: la punta y el anillo van juntos a la señal; el cuerpo, a GND.
- No conectes un parlante suelto a la pata: pide demasiada corriente.
- El programa toca 6 segundos de música: descarga también [musica.h](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/1_dac/musica.h) y déjalo en la misma carpeta que `1_dac.ino`.

### 2. Táctil

![Conexión 2: GPIO4 al papel de aluminio; GPIO16 a la resistencia, al LED y a GND](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/2_tactil.png)

- GPIO4 → cable → papel de aluminio, pegado detrás de un plástico delgado (3 mm o menos).
- GPIO16 → resistencia de 220 Ω → LED → GND.
- No toques el aluminio durante el primer segundo: ahí mide el valor en reposo.
- En el ESP32 original el número baja al tocar; en el S3, sube. El programa ya lo tiene en cuenta.

### 3. RMT

![Conexión 3: GPIO4 al 74AHCT125, del 74AHCT125 a la tira, y la tira a su fuente de 5 V](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/3_rmt.png)

- GPIO4 → pata 2 del 74AHCT125; de su pata 3 → DIN de la tira WS2812B.
- 74AHCT125: pata 14 a 5 V; patas 1 y 7 a GND. Las entradas que no se usan (4, 5, 9, 10, 12 y 13), también a GND.
- La tira va con su propia fuente de 5 V, no desde el ESP32.
- Cambia `LEDS` por la cantidad de tu tira.

### 4. ULP

![Conexión 4: 3V3, termistor, GPIO36, resistencia de 10 kΩ y GND](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/4_ulp.png)

- 3V3 → termistor NTC de 10 kΩ → GPIO36 (VP) → resistencia de 10 kΩ → GND.
- Más calor es un número más alto. Ajusta `LIMITE` con el valor que imprime al despertar.

### 5. PCNT

![Conexión 5: prueba con un cable entre GPIO18 y GPIO4, y conexión con encoder](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/5_pcnt.png)

- Sin encoder (`PRUEBA 1`): une GPIO18 con GPIO4. El propio ESP32 genera 30.000 pulsos por segundo.
- Con encoder (`PRUEBA 0`): salida A → GPIO4, salida B → GPIO5, a 3,3 V.
- Si tu encoder usa más voltaje, aliméntalo aparte y baja A y B a 3,3 V.

### 6. Watchdog

- Sin conexiones. A los 10 segundos se cuelga a propósito y se reinicia.
- La línea importante es `enableLoopWDT();`. Sin ella, en Arduino IDE un `loop()` trabado se queda así.

### 7. CAN

![Conexión 7: dos ESP32, cada uno con su SN65HVD230, unidos por CANH y CANL](../videos-largos/2027-01-01-esp32-7-cosas-escondidas/diagramas/7_can.png)

- En cada placa: GPIO5 → D del SN65HVD230, GPIO4 → R, Rs → GND, más 3V3 y GND.
- CANH con CANH y CANL con CANL, y una resistencia de 120 Ω entre los dos en cada punta del cable.
- Carga el mismo programa en las dos placas.
- En un carro, solo escucha: `SOLO_ESCUCHAR 1`, la velocidad de ese carro y sin la resistencia de 120 Ω.

## Piezas

- Placa ESP32 (ESP32-WROOM-32); para el CAN, dos.
- Parlante de computadora con amplificador y capacitor de 10 µF.
- Papel de aluminio, un LED y una resistencia de 220 Ω.
- Tira WS2812B, fuente de 5 V y 74AHCT125.
- Termistor NTC de 10 kΩ y resistencia de 10 kΩ.
- Encoder incremental con salida de 3,3 V (opcional).
- Dos SN65HVD230 y dos resistencias de 120 Ω.

## El carrito del video

Precios de Adafruit, vistos el 28 de diciembre de 2026. Los genéricos cuestan menos.

| Módulo | Precio | Lo reemplaza |
|---|---:|---|
| [MCP4725](https://www.adafruit.com/product/935) | $4,95 | DAC |
| [MPR121](https://www.adafruit.com/product/1982) | $7,95 | Táctil |
| [NeoDriver](https://www.adafruit.com/product/5766) | $7,50 | RMT |
| [TPL5110](https://www.adafruit.com/product/3435) | $4,95 | ULP |
| [Lector I2C de encoder](https://www.adafruit.com/product/4991) | $5,95 | PCNT |
| [CAN Bus FeatherWing, MCP2515](https://www.adafruit.com/product/5709) | $12,50 | CAN, con un traductor como el [CAN Pal](https://www.adafruit.com/product/5708) ($3,95) |

## Fuentes

- [Hoja de datos del ESP32](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf) y del [ESP32-S3](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [Periféricos del ESP32-C3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/index.html)
- [Watchdogs](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/wdts.html), y por qué `loop()` arranca sin vigilancia: [main.cpp de Arduino-ESP32 4.0.0](https://github.com/espressif/arduino-esp32/blob/4.0.0/cores/esp32/main.cpp)
- [Táctil en Arduino-ESP32](https://github.com/espressif/arduino-esp32/blob/4.0.0/docs/en/api/touch.rst)
- [ULP en el ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/ulp.html) y [ULP RISC-V en el S3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/ulp-risc-v.html)
- [PCNT](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/pcnt.html) y [TWAI (CAN)](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/twai.html)
- Texas Instruments: [SN65HVD230](https://www.ti.com/product/SN65HVD230), [distancia y velocidad en CAN (SLLA270)](https://www.ti.com/lit/pdf/slla270), [SN74AHCT125](https://www.ti.com/product/SN74AHCT125), [TPL5110](https://www.ti.com/product/TPL5110)

<!-- hay: 7 códigos y diagramas; temas: ESP32; video: Tu ESP32 de $5 trae 7 cosas escondidas (y las compras aparte) -->
