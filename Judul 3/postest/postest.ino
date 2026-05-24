#define BLYNK_TEMPLATE_ID "TMPL6xgmWVLhM"
#define BLYNK_TEMPLATE_NAME "TA J3"
#define BLYNK_AUTH_TOKEN "fIhjJOwGK8As7Ne14x9ZVkQwflZFyPkh"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

const int TRIG_PIN = D1;
const int ECHO_PIN = D2;
const int BUZZER_PIN = D0;

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "requiem";
char pass[] = "leonskennedy";

long duration;
int distance;
int safetyThreshold = 20;

BlynkTimer timer;

BLYNK_WRITE(V1) {
  safetyThreshold = param.asInt();
}

void sendSensorData() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  Blynk.virtualWrite(V0, distance);
}

void setup() {
  Serial.begin(115200);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Blynk.begin(auth, ssid, pass);

  timer.setInterval(1000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
  if (distance > 0 && distance <= safetyThreshold) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }
}