// Ticker clock: ESP32-S3 SuperMini + MAX7219 4-in-1 (32x8) showing the time.
// Libraries (Arduino Library Manager): MD_Parola, MD_MAX72XX, ArduinoJson (v7), WiFiManager (by tzapu)

#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include "page.h"

// ================= SETTINGS =================
// Wi-Fi is set from your phone. The clock opens its own network "Ticker-Setup" when the saved
// Wi-Fi is not found within 20 s (new place, new router), or after "Change Wi-Fi" on the web panel.
// Join it and pick the new network.
const char* SETUP_AP = "Ticker-Setup";
const char* TZ = "UTC0";  // set your own time zone, for example "CET-1CEST,M3.5.0,M10.5.0/3" for Central Europe

int brightness = 0;  // 0..15; change it live at http://ticker.local (saved in flash)

// Wiring (MAX7219 -> ESP32-S3): VCC->5V, GND->GND, DIN->GPIO6, CLK->GPIO4, CS->GPIO7
// If the text is mirrored/garbled, change FC16_HW to GENERIC_HW.
MD_Parola display(MD_MAX72XX::FC16_HW, /*DIN*/ 6, /*CLK*/ 4, /*CS*/ 7, /*modules*/ 4);
// ============================================

char text[64];          // what the display shows now (also served to the web preview)
bool displayOff = false;
WebServer server(80);
Preferences prefs;

void show(const char* s) {
  if (!strcmp(s, text)) return;
  strlcpy(text, s, sizeof text);
  display.displayText(text, PA_CENTER, 0, 0, PA_PRINT, PA_NO_EFFECT);
}

void tick() {
  char s[8];
  struct tm t;
  if (!getLocalTime(&t, 0)) strlcpy(s, "--:--", sizeof s);  // NTP not synced yet
  else strftime(s, sizeof s, "%H:%M", &t);
  show(s);
}

void setOff(bool off) {
  displayOff = off;
  display.displayShutdown(off);
}

// ---------- web panel (the page itself is static and lives in page.h) ----------
void handleRoot() { server.send_P(200, "text/html", PAGE); }

// The display font as hex columns, so the page preview looks like the real thing
void handleFont() {
  String j = "[";
  for (int c = 0; c < 127; c++) {
    uint8_t buf[16];
    int w = c >= 32 ? display.getGraphicObject()->getChar(c, sizeof buf, buf) : 0;
    j += c ? ",\"" : "\"";
    char h[3];
    for (int i = 0; i < w; i++) { snprintf(h, sizeof h, "%02x", buf[i]); j += h; }
    j += "\"";
  }
  server.send(200, "application/json", j + "]");
}

void handleLive() {
  JsonDocument d;
  d["text"] = text;
  d["b"] = brightness;
  d["off"] = displayOff;
  d["ip"] = WiFi.localIP().toString();
  d["ssid"] = WiFi.SSID();
  String j;
  serializeJson(d, j);
  server.send(200, "application/json", j);
}

void handleSave() {
  if (server.hasArg("b")) {
    brightness = constrain(server.arg("b").toInt(), 0, 15);
    prefs.putInt("b", brightness);
    display.setIntensity(brightness);
  }
  if (server.hasArg("off")) setOff(server.arg("off") == "1");
  server.send(204);
}

// Forget the saved Wi-Fi and restart: the clock comes back up as "Ticker-Setup"
void handleWifiReset() {
  server.send(204);
  delay(200);
  WiFi.disconnect(true, true);
  ESP.restart();
}

void setup() {
  Serial.begin(115200);
  prefs.begin("ticker");
  brightness = prefs.getInt("b", brightness);

  display.begin();
  display.setIntensity(brightness);
  display.print("WiFi..");

  WiFiManager wm;
  wm.setConnectTimeout(20);
  wm.setConfigPortalTimeout(300);  // nobody set it up in 5 min (router just slow after a power cut): restart and retry
  wm.setAPCallback([](WiFiManager*) { display.displayClear(); display.print("SETUP"); });
  if (!wm.autoConnect(SETUP_AP)) ESP.restart();

  configTzTime(TZ, "pool.ntp.org", "time.google.com");
  MDNS.begin("ticker");  // http://ticker.local
  server.on("/", HTTP_GET, handleRoot);
  server.on("/live", HTTP_GET, handleLive);
  server.on("/font", HTTP_GET, handleFont);
  server.on("/save", HTTP_POST, handleSave);
  server.on("/wifi-reset", HTTP_POST, handleWifiReset);
  server.begin();

  // Scroll the IP once so you can find the panel, then the clock takes over
  snprintf(text, sizeof text, "http://%s   ticker.local", WiFi.localIP().toString().c_str());
  Serial.println(text);
  display.displayText(text, PA_LEFT, 40, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  while (!display.displayAnimate()) { server.handleClient(); delay(1); }
}

void loop() {
  server.handleClient();
  if (!displayOff) { tick(); display.displayAnimate(); }
  delay(1);
}
