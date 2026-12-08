#include <Arduino.h>

#if __has_include("secrets.h")
#include "secrets.h"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#define REMOTE_CONTROL_ENABLED 1
#endif

constexpr uint8_t kRainPin = D7;
constexpr uint8_t kRetractPin = D5;
constexpr uint8_t kDeployPin = D6;
constexpr int kWetLevel = LOW;
constexpr unsigned long kDebounceMs = 250;
constexpr unsigned long kPulseMs = 500;

enum class Motion { Idle, Deploy, Retract };
Motion pendingMotion = Motion::Idle;
bool motorMoving = false;
bool lastSampleWet = false;
bool stableWet = false;
unsigned long lastSensorChange = 0;
unsigned long motorStarted = 0;

void startMotion(Motion motion, unsigned long now);

void stopMotor() {
  digitalWrite(kRetractPin, LOW);
  digitalWrite(kDeployPin, LOW);
  motorMoving = false;
}

void startMotion(Motion motion, unsigned long now) {
  const uint8_t drivePin = motion == Motion::Deploy ? kDeployPin : kRetractPin;
  Serial.println(motion == Motion::Deploy ? F("Deploy pulse") : F("Retract pulse"));
  digitalWrite(drivePin, HIGH);
  motorStarted = now;
  motorMoving = true;
}

void readRainSensor(unsigned long now) {
  const bool sampleWet = digitalRead(kRainPin) == kWetLevel;
  if (sampleWet != lastSampleWet) {
    lastSampleWet = sampleWet;
    lastSensorChange = now;
  }
  if (sampleWet != stableWet && now - lastSensorChange >= kDebounceMs) {
    stableWet = sampleWet;
    pendingMotion = sampleWet ? Motion::Deploy : Motion::Retract;
    Serial.println(sampleWet ? F("Rain detected") : F("Sensor dry"));
  }
}

#ifdef REMOTE_CONTROL_ENABLED
unsigned long lastCloudAttempt = 0;

BLYNK_WRITE(V5) {
  if (param.asInt() == 1) pendingMotion = Motion::Deploy;
}

BLYNK_WRITE(V6) {
  if (param.asInt() == 1) pendingMotion = Motion::Retract;
}

void serviceRemoteControl(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (Blynk.connected()) {
    Blynk.run();
  } else if (now - lastCloudAttempt >= 5000UL) {
    lastCloudAttempt = now;
    Blynk.connect(100);
  }
}
#endif

void setup() {
  digitalWrite(kRetractPin, LOW);
  digitalWrite(kDeployPin, LOW);
  pinMode(kRetractPin, OUTPUT);
  pinMode(kDeployPin, OUTPUT);
  stopMotor();
  pinMode(kRainPin, INPUT);
  Serial.begin(9600);

  // Treat the initial sensor reading as a baseline to avoid motion on boot.
  stableWet = lastSampleWet = digitalRead(kRainPin) == kWetLevel;
  lastSensorChange = millis();

#ifdef REMOTE_CONTROL_ENABLED
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Blynk.config(BLYNK_AUTH_TOKEN);
#endif
}

void loop() {
  const unsigned long now = millis();
  if (motorMoving && now - motorStarted >= kPulseMs) stopMotor();
  readRainSensor(now);

  // Process cloud requests only while the motor is stopped.
  if (!motorMoving) {
#ifdef REMOTE_CONTROL_ENABLED
    if (pendingMotion == Motion::Idle) serviceRemoteControl(now);
#endif
    if (pendingMotion != Motion::Idle) {
      const Motion command = pendingMotion;
      pendingMotion = Motion::Idle;
      startMotion(command, millis());
    }
  }
  delay(1);
}
