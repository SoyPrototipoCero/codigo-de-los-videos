# Cómo conectar un transistor sin quemarlo

📅 6 de enero de 2027

Cómo conectar un transistor a tu Arduino sin quemarlo: le falta una resistencia en la base. Aquí está cómo escogerla y cómo mover un motor pequeño con un PN2222A.

## Piezas

- Arduino UNO R3
- Transistor PN2222A
- Resistencia de 220 Ω (rojo, rojo, café)
- Motor pequeño de 3 a 6 V (unos 200 mA en marcha)
- Diodo 1N4007
- Portapilas con 3 pilas AA

## Conexiones

![Conexión: Arduino, resistencia de 220 Ω, PN2222A, motor, diodo y 3 pilas AA](conexion.png)

- Pin 9 del Arduino → 220 Ω → base (B) del PN2222A.
- Emisor (E) del PN2222A → GND del Arduino.
- Colector (C) del PN2222A → un cable del motor.
- El otro cable del motor → positivo de las 3 pilas AA.
- Negativo de las 3 pilas AA → GND del Arduino. Sin ese cable, el motor no gira.
- Diodo 1N4007 en paralelo con el motor, con la raya hacia el positivo de las pilas.

## Qué resistencia ponerle a la base

- Corriente de la base = lo que gasta tu aparato ÷ 10.
- Resistencia = (5 V − 0,7 V) ÷ corriente de la base.
- Motor de 200 mA: 4,3 V ÷ 0,020 A = 215, se usa 220 Ω.
- Luz de 40 mA: 4,3 V ÷ 0,004 A = 1.075, se usa 1.000 Ω.

## Ten en cuenta

- Las patas cambian según la marca. Viendo la cara plana, el PN2222A trae emisor, base, colector; el P2N2222A trae colector, base, emisor. Mira siempre su hoja de datos.
- Los 40 mA por pin son el máximo del Arduino UNO R3. En un UNO R4 el límite es de 8 mA: este circuito le pide demasiado.
- Al arrancar o trabarse, un motor gasta bastante más que en marcha. Si el tuyo es más grande, usa un MOSFET de nivel lógico.

## Fuentes

- [Cómo calcular la resistencia de base (ROHM)](https://techweb.rohm.com/product/transistors-diodes/transistors/23727/)
- [Hoja de datos del PN2222A (onsemi)](https://www.onsemi.com/pdf/datasheet/pn2222a-d.pdf)
- [Hoja de datos del P2N2222A (onsemi)](https://www.onsemi.com/pdf/datasheet/p2n2222a-d.pdf)
- [Límite por pin, UNO R4 (Arduino)](https://docs.arduino.cc/resources/datasheets/ABX00080-datasheet.pdf)
- [Diodo 1N4007 (Vishay)](https://www.vishay.com/docs/88503/1n4001.pdf)

<!-- hay: Diagrama y la cuenta de la resistencia; temas: Arduino, MOSFET y transistores, Componentes -->
