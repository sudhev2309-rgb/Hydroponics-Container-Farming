// Hydroponics Container Farming - ESP32 Code (Part 1)
// Extracted from the supplied DOCX document.
// IMPORTANT: This is only Part 1 of the source document and is NOT a complete,
// upload-ready firmware. The document says Part 2 adds automatic control logic,
// TFT screen, web page, Blynk integration, setup(), and loop().

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>
#include <TFT_eSPI.h>

#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Hydroponics Container"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_TOKEN"
#include <BlynkSimpleEsp32.h>

// ---------- WiFi ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ---------- Pins ----------
#define PIN_DS18B20      4
#define PIN_DHT          15
#define PIN_PH           34
#define PIN_LED_R        25
#define PIN_LED_G        26
#define PIN_LED_B        27
#define PIN_PELTIER_EN   32
#define PIN_PELTIER_MODE 33
#define PIN_PUMP         13
#define PIN_FAN_INNER    14
#define PIN_FAN_PELTIER  16
#define PIN_FAN_EXH1     17
#define PIN_FAN_EXH2     5
#define PIN_SW_PUMP      12
#define PIN_SW_LIGHT     19
#define PIN_SW_PELTIER   21
#define PIN_SW_FANS      22

// Relay boards are often active LOW. Change if yours is active HIGH.
#define RELAY_ON   LOW
#define RELAY_OFF  HIGH

// ---------- PWM ----------
#define CH_R 0
#define CH_G 1
#define CH_B 2
#define PWM_FREQ 5000
#define PWM_RES  8

// ---------- Objects ----------
OneWire oneWire(PIN_DS18B20);
DallasTemperature waterSensor(&oneWire);
DHT dht(PIN_DHT, DHT11);
TFT_eSPI tft = TFT_eSPI();
WebServer server(80);
Preferences prefs;

// ---------- Settings (saved in flash) ----------
struct Settings {
  float waterTarget = 22.0;   // target water temp in C
  float waterHyst   = 1.0;    // hysteresis in C
  float phMin       = 5.5;
  float phMax       = 6.5;
  float phOffset    = 0.0;    // calibration offset
  float phSlope     = -5.70;  // volts to pH slope, calibrate with buffers
  float phNeutralV  = 2.50;   // voltage at pH 7
  uint8_t ledR = 255, ledG = 40, ledB = 255; // typical grow light mix
  uint8_t ledBrightness = 200;
  uint8_t lightOnHour = 6, lightOffHour = 22;
  uint16_t pumpOnSec = 900, pumpOffSec = 900; // 15 min on, 15 min off
} cfg;

// ---------- State ----------
struct State {
  float waterTemp = NAN, airTemp = NAN, humidity = NAN, ph = NAN;
  bool pump = false, light = false, peltier = false, peltierCooling = true;
  bool fanInner = false, fanPeltier = false, fanExh = false;
  bool autoMode = true;      // true = automatic, false = manual from app/web
  bool manualPump = false, manualLight = false, manualPeltier = false, manualFans = false;
} st;

unsigned long lastSensor = 0, lastDisplay = 0, lastPump = 0, lastBlynk = 0;
bool pumpPhaseOn = true;

// ---------- Helpers ----------
void setRelay(uint8_t pin, bool on) { digitalWrite(pin, on ? RELAY_ON : RELAY_OFF); }

void loadSettings() {
  prefs.begin("hydro", true);
  cfg.waterTarget = prefs.getFloat("wTarget", cfg.waterTarget);
  cfg.waterHyst   = prefs.getFloat("wHyst", cfg.waterHyst);
  cfg.phMin       = prefs.getFloat("phMin", cfg.phMin);
  cfg.phMax       = prefs.getFloat("phMax", cfg.phMax);
  cfg.phOffset    = prefs.getFloat("phOff", cfg.phOffset);
  cfg.ledR        = prefs.getUChar("ledR", cfg.ledR);
  cfg.ledG        = prefs.getUChar("ledG", cfg.ledG);
  cfg.ledB        = prefs.getUChar("ledB", cfg.ledB);
  cfg.ledBrightness = prefs.getUChar("ledBr", cfg.ledBrightness);
  prefs.end();
}

void saveSettings() {
  prefs.begin("hydro", false);
  prefs.putFloat("wTarget", cfg.waterTarget);
  prefs.putFloat("wHyst", cfg.waterHyst);
  prefs.putFloat("phMin", cfg.phMin);
  prefs.putFloat("phMax", cfg.phMax);
  prefs.putFloat("phOff", cfg.phOffset);
  prefs.putUChar("ledR", cfg.ledR);
  prefs.putUChar("ledG", cfg.ledG);
  prefs.putUChar("ledB", cfg.ledB);
  prefs.putUChar("ledBr", cfg.ledBrightness);
  prefs.end();
}

// ---------- Sensors ----------
float readPH() {
  long sum = 0;
  for (int i = 0; i < 20; i++) { sum += analogRead(PIN_PH); delay(5); }
  float voltage = (sum / 20.0) * 3.3 / 4095.0;
  return 7.0 + ((voltage - cfg.phNeutralV) * cfg.phSlope) + cfg.phOffset;
}

void readSensors() {
  waterSensor.requestTemperatures();
  float w = waterSensor.getTempCByIndex(0);
  if (w != DEVICE_DISCONNECTED_C) st.waterTemp = w;

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) st.airTemp = t;
  if (!isnan(h)) st.humidity = h;

  st.ph = readPH();
}

// ---------- Actuators ----------
void applyLight(bool on) {
  st.light = on;
  float k = on ? cfg.ledBrightness / 255.0 : 0;
  ledcWrite(CH_R, (int)(cfg.ledR * k));
  ledcWrite(CH_G, (int)(cfg.ledG * k));
  ledcWrite(CH_B, (int)(cfg.ledB * k));
}

void applyPump(bool on)  { st.pump = on; setRelay(PIN_PUMP, on); }

void applyFans(bool inner, bool peltierFan, bool exhaust) {
  st.fanInner = inner; st.fanPeltier = peltierFan; st.fanExh = exhaust;
  setRelay(PIN_FAN_INNER, inner);
  setRelay(PIN_FAN_PELTIER, peltierFan);
  setRelay(PIN_FAN_EXH1, exhaust);
  setRelay(PIN_FAN_EXH2, exhaust);
}

void applyPeltier(bool on, bool cooling) {
  st.peltier = on; st.peltierCooling = cooling;
  setRelay(PIN_PELTIER_MODE, cooling);
  setRelay(PIN_PELTIER_EN, on);
}
