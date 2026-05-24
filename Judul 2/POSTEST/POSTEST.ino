#include <SPI.h>

const uint8_t MOSI_PIN = 11;
const uint8_t MISO_PIN = 12;
const uint8_t SCK_PIN = 13;
const uint8_t SS_PIN = 10;
const int trigPin = 8;
const int echoPin = 9;

long duration;
int distance;


void setup() {
  Serial.begin(9600);
  while (!Serial);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(MOSI_PIN, OUTPUT);
  pinMode(MISO_PIN, INPUT);
  pinMode(SCK_PIN, OUTPUT);
  pinMode(SS_PIN, OUTPUT);

  SPI.begin();
  digitalWrite(SS_PIN, HIGH);
}


void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);  

  duration = pulseIn(echoPin, HIGH);
  distance= 0.0343 * duration/2 ;

  Serial.print("Distance terkirim: ");  
  Serial.println(distance);

  digitalWrite(SS_PIN, LOW);

  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  SPI.transfer(distance);
  SPI.endTransaction();
  digitalWrite(SS_PIN, HIGH);

  delay(500);
}