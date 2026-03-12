#include <WiFi.h>
#include <WebServer.h>

// SSID & Password
const char* ssid = "-.-";
const char* password = "Eduard03";

WebServer server(80);

// HTML como raw string (multilínea sin problemas)
String HTML = R"rawliteral(
<!DOCTYPE html>
<html>
<body>
<h1>My First JavaScript</h1>

<button type="button" onclick="document.getElementById('demo').innerHTML = Date()">
Click me to display Date and Time.</button>

<p id="demo"></p>

</body>
</html>
)rawliteral";

// ✅ Función para manejar la página principal
void handle_root() {
  server.send(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected successfully");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());

  // Registrar la función antes de iniciar el servidor
  server.on("/", handle_root);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}