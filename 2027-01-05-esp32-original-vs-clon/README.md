# ¿Por qué un ESP32 original cuesta $10 y el clon, $4?

📅 5 de enero de 2027

> Los archivos de este video están en [videos-largos/2027-01-05-esp32-original-vs-clon](../videos-largos/2027-01-05-esp32-original-vs-clon).

Un programa corto que le pregunta a tu ESP32 quién es: modelo, revisión, núcleos, memoria y dirección MAC. También mide la señal del wifi, para comparar dos placas.

## Cómo usarlo

1. En Arduino IDE, instala el paquete **esp32 de Espressif**, versión 3 o más nueva.
2. Abre [quien_eres.ino](../videos-largos/2027-01-05-esp32-original-vs-clon/quien_eres/quien_eres.ino), elige tu placa y súbelo.
3. Abre el monitor serie a **115200**.
4. Copia los primeros seis dígitos de la MAC y búscalos en la [lista pública de la IEEE](https://standards-oui.ieee.org/). Si el chip es de Espressif, ahí sale «Espressif Inc.».

Un clon también puede traer un chip de Espressif: esto revisa el chip, no la placa.

## Comparar la antena de dos placas

1. En el programa, escribe el nombre de tu wifi (2,4 GHz) en `RED` y su clave en `CLAVE`.
2. Pon las dos placas en el mismo sitio, una a la vez.
3. Compara los dBm: la que marque más cerca de cero recibe mejor la señal.

No compartas el archivo con tu clave escrita.

<!-- hay: Código; temas: ESP32; video: ESP32 original de $10 vs clon de $4: ¿dónde están los $6? -->
