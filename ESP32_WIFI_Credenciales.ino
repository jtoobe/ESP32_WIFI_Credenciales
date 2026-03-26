/*
Programa que pide las credenciales WIFI y las almacena para su uso posterior
Cada vez que arranca el ESP espera el ingreso de las nuevas credenciales
El led interno indica el estado de la conexion: parpadea en progreso, fijo conectado
*/



#include <WiFi.h>
#include <Preferences.h>

Preferences prefs;

WiFiClient wifiClient;


const char* defaultSSID     = "UA-Alumnos";
const char* defaultPassword = "41umn05WLC";

String ssid;
String password;

const int LED_PIN = 2; // LED interno del ESP32

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  prefs.begin("wifi", false); // namespace "wifi"

  Serial.println("====================================");
  Serial.println("   ESP32 - Configuración WiFi JSON  ");
  Serial.println("====================================");
  Serial.println("Puedes ingresar credenciales en formato JSON:");
  Serial.println("Ejemplo: {\"ssid\":\"MiRed\",\"password\":\"12345678\"}");
  Serial.println("Tienes 5 segundos para enviarlas por USB...");
  Serial.println("Si no se ingresan, se usarán las credenciales guardadas o las por defecto.");
  Serial.println("------------------------------------");

  unsigned long start = millis();
  bool newCreds = false;
  String input;

  while (millis() - start < 5000) {
    if (Serial.available()) {
      input = Serial.readStringUntil('\n');
      input.trim();
      if (input.length() > 0) {
        int ssidStart = input.indexOf("\"ssid\":\"");
        int passStart = input.indexOf("\"password\":\"");
        if (ssidStart >= 0 && passStart >= 0) {
          ssidStart += 8;
          passStart += 12;
          int ssidEnd = input.indexOf("\"", ssidStart);
          int passEnd = input.indexOf("\"", passStart);
          ssid = input.substring(ssidStart, ssidEnd);
          password = input.substring(passStart, passEnd);
          newCreds = true;
          break;
        } else {
          Serial.println("⚠️ Formato inválido. Usa {\"ssid\":\"...\",\"password\":\"...\"}");
        }
      }
    }
  }

  if (newCreds) {
    prefs.putString("ssid", ssid);
    prefs.putString("password", password);
    Serial.println("✅ Credenciales nuevas recibidas y guardadas.");
  } else {
    ssid = prefs.getString("ssid", defaultSSID);
    password = prefs.getString("password", defaultPassword);
    Serial.println("⏳ No se recibieron credenciales nuevas.");
    Serial.println("➡ Usando credenciales almacenadas/por defecto:");
    Serial.print("SSID: "); Serial.println(ssid);
  }

  conectarWiFi();
}

void conectarWiFi() {
  Serial.print("Conectando a WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid.c_str(), password.c_str());

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_PIN, LOW);
    delay(250);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi conectado!");
  Serial.print("IP asignada: ");
  Serial.println(WiFi.localIP());
  digitalWrite(LED_PIN, HIGH); // LED fijo encendido
}

void loop() {
  // Si se pierde la conexión, vuelve a intentar
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ Conexión WiFi perdida. Reintentando...");
    digitalWrite(LED_PIN, LOW); // LED apagado
    conectarWiFi();
  }

  // Acciones del programa
}
