// Web server: the readings as a page (/) and as JSON data (/data).
#include <WebServer.h>

WebServer server(80);                    // HTTP listens on port 80
bool webStarted = false;

void sendPage() {                        // the page reloads itself every 10 s
  String html = "<html><head><meta http-equiv=\"refresh\" content=\"10\">";
  html += "<title>Weather station</title></head><body><h1>Weather station</h1>";
  html += "<p>Temperature: " + String(celsius, 1) + " &deg;C</p>";
  html += "<p>Light: " + String(lux, 0) + " lux</p>";
  html += "<p>Pressure: " + String(hpa, 2) + " hPa</p>";
  html += "<p>Up for " + String(millis() / 1000) + " s</p></body></html>";
  server.send(200, "text/html", html);
}

void sendData() {                        // the same readings, for programs
  String json = "{\"temperature\":" + String(celsius, 1) + ",\"light\":" +
                String(lux, 0) + ",\"pressure\":" + String(hpa, 2) + "}";
  server.send(200, "application/json", json);
}

void webCheck() {                        // every RETRY_MS: start it once
  if (webStarted || WiFi.status() != WL_CONNECTED) return;
  server.on("/", sendPage);
  server.on("/data", sendData);
  server.begin();
  webStarted = true;
  Serial.printf("Web page: http://%s/\n", WiFi.localIP().toString().c_str());
}

void webHandle() {                       // every pass of loop()
  if (webStarted) server.handleClient();
}
