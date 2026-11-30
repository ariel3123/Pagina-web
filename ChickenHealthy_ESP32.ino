#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "NOMBRE_DE_TU_WIFI";
const char* clave = "CLAVE_DE_TU_WIFI";

const int PIN_COMIDA = 26; // Cambia según tu circuito
const int PIN_AGUA = 27;   // Cambia según tu circuito
WebServer web(80);
unsigned long apagarComida = 0, apagarAgua = 0;

void responder(const char* texto) {
  web.sendHeader("Access-Control-Allow-Origin", "*");
  web.send(200, "text/plain", texto);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_COMIDA, OUTPUT);
  pinMode(PIN_AGUA, OUTPUT);
  digitalWrite(PIN_COMIDA, LOW);
  digitalWrite(PIN_AGUA, LOW);

  WiFi.begin(ssid, clave);
  Serial.print("Conectando al Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nAbre en el navegador: http://");
  Serial.println(WiFi.localIP());

  web.on("/", []() { responder("Chicken Healthy ESP32 listo"); });
  web.on("/comida", []() {
    digitalWrite(PIN_COMIDA, HIGH);
    apagarComida = millis() + 1000;
    responder("Comida activada por 1 segundo");
  });
  web.on("/agua", []() {
    digitalWrite(PIN_AGUA, HIGH);
    apagarAgua = millis() + 3000;
    responder("Agua activada por 3 segundos");
  });
  web.on("/detener", []() {
    digitalWrite(PIN_COMIDA, LOW);
    digitalWrite(PIN_AGUA, LOW);
    apagarComida = apagarAgua = 0;
    responder("Salidas apagadas");
  });
  web.begin();
}

void loop() {
  web.handleClient();
  if (apagarComida && (long)(millis() - apagarComida) >= 0) {
    digitalWrite(PIN_COMIDA, LOW);
    apagarComida = 0;
  }
  if (apagarAgua && (long)(millis() - apagarAgua) >= 0) {
    digitalWrite(PIN_AGUA, LOW);
    apagarAgua = 0;
  }
}
