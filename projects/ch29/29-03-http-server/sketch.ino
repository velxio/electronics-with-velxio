// A web server that switches an LED (from the gallery's "ESP32 HTTP Server").
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Velxio-GUEST";   // Velxio's open network
const char* password = "";           // an open network has no password
const int LED = 4;                   // GPIO 4 -> R1 -> D1 -> GND
bool ledOn = false;                  // the state the page reports
WebServer server(80);                // HTTP listens on port 80

void sendPage() {                    // the answer to every route: 200 OK
  String html = "<html><body><h1>The LED is ";
  html += ledOn ? "ON" : "OFF";
  html += "</h1><p><a href=\"on\">Turn on</a> | ";
  html += "<a href=\"off\">Turn off</a></p></body></html>";
  server.send(200, "text/html", html);
  Serial.printf("%s from %s: 200, %d bytes\n", server.uri().c_str(),
                server.client().remoteIP().toString().c_str(), (int)html.length());
}

void turnOn()   { ledOn = true;  digitalWrite(LED, HIGH); sendPage(); }
void turnOff()  { ledOn = false; digitalWrite(LED, LOW);  sendPage(); }
void notFound() { server.send(404, "text/plain", "Not found"); }

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  server.on("/", sendPage);          // a route: a path and its handler
  server.on("/on", turnOn);
  server.on("/off", turnOff);
  server.onNotFound(notFound);       // any other path: 404 Not Found
  server.begin();
  Serial.printf("Server ready: http://%s/\n", WiFi.localIP().toString().c_str());
}

void loop() {
  server.handleClient();             // answer a request if one is waiting
}
