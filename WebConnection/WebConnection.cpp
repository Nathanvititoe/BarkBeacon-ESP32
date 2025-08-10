#include "server.h"
#include <WiFi.h>
#include <WebServer.h>
#include "env_private.h"
// create webserver instance
static WebServer server(80);

// If you want to expose mic stats later, declare externs here and fill them in your mic code
// extern volatile float g_audio_rms;

// post http 
static void handle_root() {
  server.send(200, "text/plain", "ESP32 web server is up.");
}

/*
* sends the status of the webserver as json
*/
static void handle_status() {
  String json = "{";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"uptime_ms\":" + String(millis());
  json += "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

/*
* Send audio data as json 
*/
static void handle_audio() {
  // float rms = g_audio_rms; // when you wire it
  float rms = -1.0f; // placeholder
  String json = "{\"rms\":" + String(rms, 3) + "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

/*
* init webserver as a client (connect to external wifi)
*/
bool start_wifi(unsigned long connect_timeout_ms) {
  WiFi.mode(WIFI_STA); // "client mode"
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // pass ssid and pw

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < connect_timeout_ms) {
    delay(200);
  }
  return WiFi.status() == WL_CONNECTED;
}

/*
* start web server, create routes to access
*/
void http_start_server() {
  server.on("/", HTTP_GET, handle_root);
  server.on("/status", HTTP_GET, handle_status);
  server.on("/audio", HTTP_GET, handle_audio);
  server.begin();
}