# Optoacoplador: protege tu ESP32 o Arduino con luz

📅 4 de enero de 2027

Un optoacoplador pasa la señal con luz: de un lado tiene un LED infrarrojo y del otro un transistor que la siente. Con un PC817, el golpe de voltaje de un motor no llega a tu ESP32 o Arduino.

## Piezas

- ESP32
- Optoacoplador PC817
- MOSFET IRLZ44N
- Resistencia de 330 Ω
- Resistencia de 10 kΩ
- Diodo 1N4007
- Motor de 12 V (hasta 1 A)
- Fuente de 12 V para el motor
- Un cargador USB aparte para la placa

## Conexiones, lado de la placa

![Conexión: ESP32, PC817, MOSFET y motor de 12 V, con los dos GND separados](conexion.png)

- Pin 18 del ESP32 → 330 Ω → pata 1 del PC817 (la del puntito).
- Pata 2 del PC817 → GND del ESP32.

## Conexiones, lado del motor

- Pata 4 del PC817 → positivo de la fuente de 12 V.
- Pata 3 del PC817 → compuerta (G) del IRLZ44N.
- 10 kΩ entre la compuerta y el GND del motor.
- Surtidor (S) del IRLZ44N → GND del motor (negativo de la fuente de 12 V).
- Drenador (D) del IRLZ44N → un cable del motor. El otro cable del motor → positivo de 12 V.
- Diodo 1N4007 en paralelo con el motor, con la raya hacia el positivo.

## Ten en cuenta

- No unas el GND del ESP32 con el GND del motor, ni saques los 5 V de la placa de la misma fuente de 12 V con un convertidor común: los dos lados volverían a quedar unidos.
- El circuito es para un motor de 12 V y para prender y apagar, no para controlar la velocidad con PWM rápido.
- Con un Arduino de 5 V sirve igual, con la misma resistencia de 330 Ω.
- Módulo de relé: aunque traiga optoacoplador, solo aísla si quitas el puente JD-VCC, le das su propia fuente a la bobina y no unes los GND. No todos los módulos traen ese puente.
- Señal de un sensor de 5 V: divisor con 1 kΩ y 2 kΩ, que baja a unos 3,3 V. Ese sensor sí comparte GND con el ESP32.

## Fuentes

- [Hoja de datos del PC817 (Sharp)](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8886/PC817X.pdf)
- [MOSFET IRLZ44N (Infineon)](https://www.infineon.com/part/IRLZ44N)
- [Pines del ESP32 (Espressif)](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html)
- [El golpe de un motor al apagarse (Analog Devices)](https://www.analog.com/en/resources/glossary/inductive_kickback.html)
- [Módulo de relé con optoacoplador (Handson)](https://www.handsontec.com/dataspecs/module/4Ch-relay.pdf)

<!-- hay: Diagrama y piezas; temas: ESP32, MOSFET y transistores, Componentes -->
