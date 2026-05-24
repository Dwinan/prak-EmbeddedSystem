#define BLYNK_TEMPLATE_ID "TMPL66aRARtqp"
#define BLYNK_TEMPLATE_NAME "PES J3"
#define BLYNK_AUTH_TOKEN "xYfNtPLHDNBQhjyT2pKsRrJCqdbhzUML"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

char auth[] = BLYNK_AUTH_TOKEN;

// Your WiFi credentials
char ssid[] = "OPPO A5s";
char pass[] = "251203DDT";

// --- KONFIGURASI SENSOR ---
#define DHTPIN D4        
#define DHTTYPE DHT11    
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// --- KONFIGURASI BUZZER PASIF ---
#define BUZZER_PIN D1
float batasSuhu = 26;  
int buzzerFreq = 1000; // frekuensi buzzer
// --------------------------------

void sendSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  Serial.print("Suhu: "); Serial.print(t);
  Serial.print(" °C, Kelembapan: "); Serial.print(h); Serial.println(" %");

  Blynk.virtualWrite(V2, t);  
  Blynk.virtualWrite(V3, h);  

  // --- LOGIKA BUZZER ---
  if (t >= batasSuhu) {
    tone(BUZZER_PIN, buzzerFreq); // buzzer bunyi
    Serial.println("Suhu Panas: Buzzer ON!");
  } else {
    noTone(BUZZER_PIN); // buzzer mati
  }
  // ---------------------
}

BLYNK_CONNECTED() {
  Blynk.setProperty(V3, "offImageUrl", "https://static-image.nyc3.cdn.digitaloceanspaces.com/general/fte/congratulations.png");
  Blynk.setProperty(V3, "onImageUrl",  "https://static-image.nyc3.cdn.digitaloceanspaces.com/general/fte/congratulations_pressed.png");
  Blynk.setProperty(V3, "url", "https://docs.blynk.io/en/getting-started/what-do-i-need-to-blynk/how-quickstart-device-was-made");
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);
  dht.begin();
  
  // --- INISIALISASI BUZZER ---
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN); // kondisi awal mati
  // ---------------------------
  
  timer.setInterval(2000L, sendSensor);  
}

void loop() {
  Blynk.run();
  timer.run();
}