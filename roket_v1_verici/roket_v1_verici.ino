#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <MPU9250_WE.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

Adafruit_BME280 bme; 
MPU9250_WE mpu = MPU9250_WE(0x68);
SoftwareSerial loraSerial(10, 11);
TinyGPSPlus gps;

int M0 = 7; int M1 = 8;

void setup() {
  Serial.begin(9600); // GPS için
  loraSerial.begin(9600);
  Wire.begin(); 

  pinMode(M0, OUTPUT); pinMode(M1, OUTPUT);
  digitalWrite(M0, HIGH); digitalWrite(M1, HIGH); 
  delay(100);
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);
  digitalWrite(M0, LOW); digitalWrite(M1, LOW); 

  bme.begin(0x76);
  mpu.init();
  Serial.println("Sistem Baslatildi. Veriler Hazirlaniyor...");
}

void loop() {
  while (Serial.available() > 0) gps.encode(Serial.read());

  xyzFloat acc = mpu.getGValues();
  float temp = bme.readTemperature();
  float hum = bme.readHumidity();
  float pres = bme.readPressure() / 100.0F;

  // Paketleme (Alıcının kolay parçalaması için)
  String paket = String(temp) + "," + String(hum) + "," + String(pres) + "," + 
                 String(acc.x) + "," + String(acc.y) + "," + String(acc.z) + "," +
                 String(gps.location.lat(), 6) + "," + String(gps.location.lng(), 6);

  loraSerial.println(paket);

  // Verici Ekranı Bilgilendirme
  Serial.println("\n--- GONDERILEN VERILER ---");
  Serial.print("Sicaklik: "); Serial.print(temp); Serial.println(" C");
  Serial.print("Nem: %"); Serial.println(hum);
  Serial.print("Basinc: "); Serial.print(pres); Serial.println(" hPa");
  Serial.print("Eksenler (X,Y,Z): "); Serial.print(acc.x); Serial.print(" / "); Serial.print(acc.y); Serial.print(" / "); Serial.println(acc.z);
  Serial.print("Konum (Enlem,Boylam): "); 
  if(gps.location.isValid()) { Serial.print(gps.location.lat(),6); Serial.print(","); Serial.println(gps.location.lng(),6); }
  else { Serial.println("GPS Bekleniyor..."); }
  
  delay(5000);
}