
#include <WiFi.h>
#include <HTTPClient.h>
#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// WiFi Credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ThingSpeak Configuration
String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";
String server = "https://api.thingspeak.com/update";

// DFPlayer Mini
HardwareSerial mySerial(2);
DFRobotDFPlayerMini player;

// Pin Configuration
#define SOUND_PIN 35
#define LED_PIN   25

// dB Conversion Settings
float slope = 0.46;
float offset = 33.5;
float threshold_dB = 55.0;

// State Machine
enum State {
  IDLE,
  ALERT_ON,
  ALERT_OFF_WAIT
};

State currentState = IDLE;

// Timing Control
unsigned long lastEventTime = 0;
unsigned long lastThingSpeakUpdate = 0;

int ledOnTime = 3000;
int gapTime = 3000;

// DFPlayer Status
bool dfplayerReady = false;

// Sound Peak Detection Function
int getSoundLevel() {
  int minVal = 4095;
  int maxVal = 0;

  for (int i = 0; i < 200; i++) {
    int val = analogRead(SOUND_PIN);

    if (val < minVal) {
      minVal = val;
    }

    if (val > maxVal) {
      maxVal = val;
    }
  }

  return (maxVal - minVal);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  // Connect to WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi");

  // Initialize DFPlayer Mini
  mySerial.begin(9600, SERIAL_8N1, 16, 17);

  if (player.begin(mySerial)) {
    dfplayerReady = true;
    player.volume(25);

    Serial.println("DFPlayer Ready");
  } else {
    Serial.println("DFPlayer NOT detected");
  }
}

void loop() {

  // Measure Sound Level
  int soundValue = getSoundLevel();

  // Convert Sound Level to Approximate dB
  float dB = (slope * soundValue) + offset;

  // Serial Plotter Output
  Serial.print(dB);
  Serial.print(" ");
  Serial.println(threshold_dB);

  // ThingSpeak Data Upload (Every 15 Seconds)
  if (millis() - lastThingSpeakUpdate > 15000) {

    if (WiFi.status() == WL_CONNECTED) {

      HTTPClient http;

      String url = server + "?api_key=" + apiKey +
                   "&field1=" + String(dB);

      http.begin(url);

      int httpResponseCode = http.GET();

      Serial.print("ThingSpeak Response: ");
      Serial.println(httpResponseCode);

      http.end();
    }

    lastThingSpeakUpdate = millis();
  }

  // Noise Detection and Alert Logic
  switch (currentState) {

    case IDLE:

      if (dB > threshold_dB) {

        digitalWrite(LED_PIN, HIGH);

        if (dfplayerReady) {
          player.play(1);
        }

        lastEventTime = millis();
        currentState = ALERT_ON;
      }

      break;

    case ALERT_ON:

      if (millis() - lastEventTime >= ledOnTime) {

        digitalWrite(LED_PIN, LOW);

        lastEventTime = millis();
        currentState = ALERT_OFF_WAIT;
      }

      break;

    case ALERT_OFF_WAIT:

      if (millis() - lastEventTime >= gapTime) {
        currentState = IDLE;
      }

      break;
  }

  delay(100);
}
