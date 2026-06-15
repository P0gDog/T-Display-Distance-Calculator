#include <TFT_eSPI.h>
#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// config
#define WIFI_SSID       "SSID"
#define WIFI_PASS       "PASSWORD"
#define GOOGLE_API_KEY  "Directions Matrix API Key"

#define ORIGIN          "123+S+Spring+Ave,Town,State"
#define DESTINATION     "123+S+Willow+Springs+Rd,Town,State"

#define REFRESH_MS      (5 * 60 * 1000UL)   // 5 minutes, change if needed. Increased refreshes use more API tokens. With 5, you will not hit the free trial limit.
// ─────────────────────────────────────────────────────────────────────────────

TFT_eSPI tft = TFT_eSPI();

void showMessage(const char* line1, const char* line2 = "") {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  if (strlen(line2) == 0) {
    tft.drawString(line1, 120, 67);        // center 
  } else {
    tft.drawString(line1, 120, 50);
    tft.drawString(line2, 120, 85);
  }
}

void showDriveTime(int minutes) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(6);
  tft.drawString(String(minutes), 120, 45);  // large number, upper center

  tft.setTextSize(2);
  tft.drawString("min", 120, 90);

  tft.setTextSize(1);
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.drawString("with traffic", 120, 112);
}

// api fetch
int fetchDriveMinutes() {
  String url = "https://maps.googleapis.com/maps/api/distancematrix/json"
               "?origins=" ORIGIN
               "&destinations=" DESTINATION
               "&mode=driving"
               "&departure_time=now"
               "&traffic_model=best_guess"
               "&key=" GOOGLE_API_KEY;

  HTTPClient http;
  http.begin(url);
  int httpCode = http.GET();

  if (httpCode != 200) {
    Serial.printf("HTTP error: %d\n", httpCode);
    http.end();
    return -1;
  }

  String payload = http.getString();
  http.end();

  DynamicJsonDocument doc(2048);
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.println("JSON parse error");
    return -1;
  }

  JsonVariant status = doc["rows"][0]["elements"][0]["status"];
  if (status.as<String>() != "OK") {
    Serial.println("API status not OK");
    return -1;
  }

  int seconds = doc["rows"][0]["elements"][0]["duration_in_traffic"]["value"];
  return (seconds + 30) / 60;   // round to nearest minute, change if needed
}

// WiFi
void connectWiFi() {
  showMessage("Connecting", "to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    attempts++;
  }
  if (WiFi.status() != WL_CONNECTED) {
    showMessage("WiFi failed", "Check credentials");
    while (true) delay(1000);
  }
  Serial.println("WiFi connected");
}

void setup() {
  Serial.begin(115200);

  pinMode(4, OUTPUT);
  digitalWrite(4, HIGH);

  pinMode(TFT_RST, OUTPUT);
  digitalWrite(TFT_RST, LOW);
  delay(100);
  digitalWrite(TFT_RST, HIGH);
  delay(100);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  delay(50);
  tft.fillScreen(TFT_BLACK);

  connectWiFi();
}

unsigned long lastFetch = 0;

void loop() {
  if (millis() - lastFetch >= REFRESH_MS || lastFetch == 0) {
    showMessage("Fetching...");
    int minutes = fetchDriveMinutes();
    if (minutes > 0) {
      showDriveTime(minutes);
    } else {
      showMessage("API Error", "Retrying soon...");
    }
    lastFetch = millis();
  }
}
