# Sube código a tu ESP32 sin cable (OTA)

📅 6 de enero de 2027

La primera carga va con el cable USB; las demás, por wifi, con la librería ArduinoOTA.

## Código

[esp32_ota.ino](esp32_ota/esp32_ota.ino). La librería ya viene con el paquete **esp32 de Espressif** en Arduino IDE.

1. Cambia `red`, `clave` y la contraseña, y carga el programa con el cable USB, una sola vez.
2. Deja la placa con corriente y en el mismo wifi que la computadora.
3. En la lista de puertos escoge la que sale por red, dale subir y escribe la contraseña.
4. Todo programa nuevo lleva las mismas líneas de wifi y de ArduinoOTA. Si mandas uno sin ellas, toca volver al cable.

## Ten en cuenta

- ¿No sale en los puertos? Suele ser el firewall, la red de invitados o que la computadora está en otra red.
- Con la partición normal de una placa de 4 MB, cada programa puede pesar hasta 1.310.720 bytes (1,25 MB). La partición «Huge APP» no deja actualizar por wifi.
- Un `delay` de unos 10 segundos o más puede hacer fallar la subida. Para esperar, usa `millis()`.
- Si se corta la subida, sigue el programa de siempre. Pero si llega completo y tiene un error tuyo, la placa no regresa sola al anterior: pruébalo antes en otra.
- El ESP32 clásico usa wifi de 2,4 GHz.
- No compartas el archivo con tus claves escritas.

<!-- hay: Código y pasos; temas: ESP32 -->
