#include <Arduino.h>

#define BLYNK_TEMPLATE_ID "TMPL6a7CzmDva"
#define BLYNK_TEMPLATE_NAME "SmartHomeTelematika"
#define BLYNK_AUTH_TOKEN "JkDGAKXYyMu0UQpsVQVZ4Tr1dpNAHid6"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "Wokwi-GUEST"; 
char pass[] = "";            

#define DHTPIN 15       
#define DHTTYPE DHT22   
#define LED_PIN 26      
#define PIR_PIN 27      
#define AC_PIN 25

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void sendSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal baca DHT!");
    return;
  }

  
  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);
  
  Serial.print("Suhu: "); Serial.print(t);
  Serial.print(" | Lembab: "); Serial.println(h);
  if(t >= 28){
    Serial.println("AC menyala");
    digitalWrite(AC_PIN, HIGH);
    Blynk.virtualWrite(V4, 1);
  }else{
    Serial.println("AC mati");
    digitalWrite(AC_PIN, LOW);
    Blynk.virtualWrite(V4, 0);
  }
}

void checkMotion() {
  int gerak = digitalRead(PIR_PIN);
  if (gerak == HIGH) {
    Blynk.virtualWrite(V3, 1); 
    Serial.println("AWAS! ADA GERAKAN!");
  } else {
    Blynk.virtualWrite(V3, 0);
  }
}

BLYNK_WRITE(V2) {
  int pinValue = param.asInt();
  if(pinValue){
    Serial.println("Lampu Dinyalakan lewat aplikasi");
  }else{
    Serial.println("Lampu Dimatikan lewat aplikasi");
  }
  digitalWrite(LED_PIN, pinValue);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(AC_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, sendSensor);
  timer.setInterval(500L, checkMotion);
}

void loop() {
  Blynk.run();
  timer.run();
}