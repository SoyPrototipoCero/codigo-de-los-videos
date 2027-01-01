// ¿Qué es un ESP32 y para qué sirve? · Soy Prototipo Cero
// Prende y apaga un LED desde el celular. LED en el pin 4 (D4), con su resistencia de 220 ohmios.

#include <WiFi.h>
#include <WebServer.h>

const char* RED = "NOMBRE_DE_TU_WIFI";
const char* CLAVE = "CLAVE_DE_TU_WIFI";
const int LED = 4;

WebServer web(80);
bool prendido = false;

void pagina() {
  String ir = prendido ? "/apagar" : "/prender";
  String texto = prendido ? "APAGAR" : "PRENDER";
  String color = prendido ? "#D9261E" : "#15803D";
  String h = "<meta name=viewport content='width=device-width'>";
  h += "<body style='background:#132043;color:white;text-align:center'>";
  h += "<h1>Mi primer LED</h1>";
  h += "<a style='display:block;padding:40px;font-size:50px;color:white;background:";
  h += color + "' href='" + ir + "'>";
  h += texto + "</a>";
  web.send(200, "text/html", h);
}

void prender() {
  prendido = true;
  digitalWrite(LED, HIGH);
  pagina();
}

void apagar() {
  prendido = false;
  digitalWrite(LED, LOW);
  pagina();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Abre en tu celular: http://");
  Serial.println(WiFi.localIP());
  web.on("/", pagina);
  web.on("/prender", prender);
  web.on("/apagar", apagar);
  web.begin();
}

void loop() {
  web.handleClient();
}
