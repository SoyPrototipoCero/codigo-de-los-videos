# Riega todas tus plantas con un solo MOSFET

📅 3 de enero de 2027

Riego automático para varias plantas con un solo MOSFET y una sola bomba, sin Arduino y sin código. Los dos clavos van en la maceta que se seca primero, y un gotero de rosca en cada maceta reparte el agua.

## Piezas

- MOSFET IRLZ44N
- Resistencia de 100 K
- Diodo 1N4007
- Bomba sumergible de 5 V con su cargador de 5 V
- 2 clavos de acero inoxidable
- Manguera, uniones en T y un gotero de rosca por maceta

## Conexiones

![Conexión: clavos a la puerta y al negativo, resistencia de 100 K, bomba, diodo y fuente de 5 V](conexion.png)

- Clavo 1 → puerta (G)
- Clavo 2 → negativo
- Resistencia de 100 K → de +5 V a la puerta
- Bomba → entre +5 V y el drenador (D)
- Diodo → en paralelo con la bomba, con la raya hacia +5 V
- Surtidor (S) → negativo

## Antes de confiarle tus plantas

- El tanque, abajo y cerca: más bajo que todos los goteros. Si queda arriba, el agua sigue saliendo con la bomba apagada.
- Llénalo antes de irte: la bomba se puede dañar si trabaja en seco.
- Macetas con desagüe y plato, y a una altura parecida.
- Tapa el final de la manguera y usa agua limpia: los goteros se tapan.
- Si se apaga muy pronto, aleja un poco los clavos de su gotero.
- Los cactus, aparte.
- Para la prueba del vaso, saca los clavos de la tierra: así la bomba prende.
- Pruébalo una semana entera antes de viajar.

## Fuentes

- [Colorado State University, plantas en maceta](https://extension.colostate.edu/resource/container-gardens)
- [Oklahoma State University, las macetas chicas se secan antes](https://extension.okstate.edu/fact-sheets/container-gardening)
- [University of Saskatchewan, riego por goteo](https://gardening.usask.ca/documents/grow-with-us-pdfs/dripirrigation_website2025.pdf)
- [Aspen Pumps, el sifón](https://dam.aspenpumps.com/docs/en-GB/fp3326-1-anti-siphon-leaflet)

<!-- hay: Diagrama y piezas; temas: MOSFET y transistores, Sin código -->
