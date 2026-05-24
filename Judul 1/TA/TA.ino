#include <LiquidCrystal_I2C.h>
#include <Wire.h>

const int trigPin = 11;
const int echoPin = 12;
const int buzzer = 5;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  lcd.backlight();
  lcd.init();
}

void loop() {
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = (duration/2) / 29.1;


  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Jarak:");
  lcd.print(distance);
  

  if (distance < 150) {
    lcd.setCursor(0, 1);
    lcd.print("Keterangan:Dekat");
    tone(buzzer, 1000);
    delay(distance * 10);
    noTone(buzzer);
    delay(distance * 10);
  } else{
    lcd.setCursor(0, 1);
    lcd.print("Keterangan:Jauh");
    noTone(buzzer);
  }
  
  Serial.print(distance);
  Serial.println(" cm");
  delay(500);
}
