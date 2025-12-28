#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <MPU9250_WE.h>
#include <SoftwareSerial.h>

Adafruit_BME280 bme; 
MPU9250_WE mpu = MPU9250_WE(0x68);
SoftwareSerial loraSerial(10, 11);

int M0 = 7; int M1 = 8;

void setup() {
  Serial.begin(9600);
  loraSerial.begin(9600);
  Wire.begin(); 

  pinMode(M0, OUTPUT); pinMode(M1, OUTPUT);
  digitalWrite(M0, HIGH); digitalWrite(M1, HIGH); // Ayar Modu
  delay(100);
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);
  digitalWrite(M0, LOW); digitalWrite(M1, LOW); // Normal Mod

  if(!bme.begin(0x76)) Serial.println("BME280 hatasi!");
  if(!mpu.init()) Serial.println("MPU9250 hatasi!");
}

void loop() {
  xyzFloat acc = mpu.getGValues();
  float temp = bme.readTemperature();
  float hum = bme.readHumidity();
  float pres = bme.readPressure() / 100.0F; // Basınç ölçümü (hPa birimi için 100'e bölündü)

  // Paket: Sıcaklık, Nem, Basınç, AccX, AccY, AccZ
  String paket = String(temp) + "," + String(hum) + "," + String(pres) + "," + String(acc.x) + "," + String(acc.y) + "," + String(acc.z);
  
  loraSerial.println(paket);
  Serial.println("Gonderildi: " + paket);
  delay(5000);
}