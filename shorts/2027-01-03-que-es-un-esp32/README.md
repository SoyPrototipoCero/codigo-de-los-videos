# ¿Qué es un ESP32 y para qué sirve?

📅 3 de enero de 2027

Prende tu primer LED desde el celular, con la página que sirve la propia placa.

## Piezas

- Placa ESP32 clásica (ESP32-WROOM-32, DevKit)
- LED rojo
- Resistencia de 220 Ω (rojo, rojo, café)
- Cables, protoboard y un cable USB de datos (algunos solo cargan)

## Conexiones

![Conexión: GPIO4 a la resistencia de 220 Ω y a la pata larga del LED; pata corta a GND](conexion.png)

- GPIO4 (D4) → resistencia de 220 Ω → pata larga del LED
- Pata corta del LED → GND

## Código

[primer_led_wifi.ino](primer_led_wifi/primer_led_wifi.ino)

1. En Arduino IDE, instala el paquete **esp32 de Espressif** y elige «ESP32 Dev Module».
2. Cambia `RED` y `CLAVE` por el nombre y la clave de tu wifi. Tiene que ser una red de 2,4 GHz.
3. Conecta el cable USB, carga el código y abre el monitor serie a **115200**.
4. Con el celular en el mismo wifi, abre la dirección que sale ahí. La del video (192.168.1.50) es un ejemplo: la tuya será otra. Va con `http`, no con `https`.

## Ten en cuenta

- ¿No te conecta? Revisa que la red sea de 2,4 GHz, que el celular esté en el mismo wifi y que tu cable USB sea de datos.
- Casi todas las placas ESP32 traen wifi, pero la ESP32-H2 y la ESP32-P4 no.
- El aviso de la puerta te llega lejos de casa si tu wifi tiene internet y usas un servicio que lo reenvíe al celular.
- Un motor o una tira LED nunca van directo al pin: usa un transistor o un módulo de relé, y su propia fuente.
- No compartas el archivo con tu clave escrita.

<!-- hay: Código y diagrama; temas: Para empezar, ESP32 -->
