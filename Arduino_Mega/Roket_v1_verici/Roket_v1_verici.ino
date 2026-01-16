/*

Modül	Modül Pini	Arduino Mega Pini	Açıklama
LoRa	RX	18 (TX1)	LoRa Veri Girişi
LoRa	TX	19 (RX1)	LoRa Veri Çıkışı
LoRa	M0 / M1	7 / 8	Mod Kontrolü
GPS	TX	17 (RX2)	GPS'ten Veri Okuma
GPS	RX	16 (TX2)	GPS Komut Gönderimi (Opsiyonel)
BME280	SDA	20 (SDA)	I2C Veri
BME280	SCL	21 (SCL)	I2C Saat
MPU9250	SDA	20 (SDA)	I2C Veri (Paralel)
MPU9250	SCL	21 (SCL)	I2C Saat (Paralel)

*/

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <MPU9250_WE.h>
#include <TinyGPS++.h>

// Mega Donanımsal Seri Port Tanımlamaları
#define loraSerial Serial1  // Pin 18 (TX1), 19 (RX1)
#define gpsSerial Serial2   // Pin 16 (TX2), 17 (RX2)

Adafruit_BME280 bme; 
MPU9250_WE mpu = MPU9250_WE(0x68);
TinyGPSPlus gps;

const int M0 = 7; 
const int M1 = 8;

void setup() {
  Serial.begin(9600);    // Bilgisayar (USB) takibi için
  loraSerial.begin(9600); // LoRa modülü için
  gpsSerial.begin(9600);  // GPS modülü için
  Wire.begin(); 

  pinMode(M0, OUTPUT); 
  pinMode(M1, OUTPUT);
  
  // Konfigürasyon Modu
  digitalWrite(M0, HIGH); 
  digitalWrite(M1, HIGH); 
  delay(100);
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);
  
  // Normal Çalışma Modu
  digitalWrite(M0, LOW); 
  digitalWrite(M1, LOW); 

  bme.begin(0x76);
  mpu.init();
  Serial.println("Sistem Baslatildi. Mega Verici Hazir...");
}

void loop() {
  // GPS verilerini oku (Artık gpsSerial üzerinden)
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  xyzFloat acc = mpu.getGValues();
  float temp = bme.readTemperature();
  float hum = bme.readHumidity();
  float pres = bme.readPressure() / 100.0F;

  // Paketleme
  String paket = String(temp) + "," + String(hum) + "," + String(pres) + "," + 
                 String(acc.x) + "," + String(acc.y) + "," + String(acc.z) + "," +
                 String(gps.location.lat(), 6) + "," + String(gps.location.lng(), 6);

  loraSerial.println(paket);

  // USB Üzerinden İzleme
  Serial.println("\n--- GONDERILEN VERILER ---");
  Serial.print("Sicaklik: "); Serial.print(temp); Serial.println(" C");
  Serial.print("Eksenler (X,Y,Z): "); Serial.print(acc.x); Serial.print(" / "); Serial.print(acc.y); Serial.print(" / "); Serial.println(acc.z);
  Serial.print("Konum: "); 
  if(gps.location.isValid()) { 
    Serial.print(gps.location.lat(),6); Serial.print(","); Serial.println(gps.location.lng(),6); 
  } else { 
    Serial.println("GPS Sinyali Bekleniyor..."); 
  }
  
  delay(5000);
}