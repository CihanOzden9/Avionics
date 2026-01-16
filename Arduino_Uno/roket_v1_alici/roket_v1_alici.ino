#include <SoftwareSerial.h>
SoftwareSerial loraSerial(10, 11);
int M0 = 7; int M1 = 8;

void setup() {
  pinMode(M0, OUTPUT); pinMode(M1, OUTPUT);
  digitalWrite(M0, HIGH); digitalWrite(M1, HIGH);
  delay(100);
  Serial.begin(9600);
  loraSerial.begin(9600);
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);
  digitalWrite(M0, LOW); digitalWrite(M1, LOW);
  Serial.println("Alici Hazir. Veri bekleniyor...");
}

void loop() {
  if (loraSerial.available()) {
    String data = loraSerial.readStringUntil('\n');
    
    // Verileri virgüllere göre ayırma (Basit Parse)
    int ind1 = data.indexOf(',');
    int ind2 = data.indexOf(',', ind1+1);
    int ind3 = data.indexOf(',', ind2+1);
    int ind4 = data.indexOf(',', ind3+1);
    int ind5 = data.indexOf(',', ind4+1);
    int ind6 = data.indexOf(',', ind5+1);
    int ind7 = data.indexOf(',', ind6+1);

    Serial.println("\n======= YENI VERI ALINDI =======");
    Serial.println("Hava Sicakligi : " + data.substring(0, ind1) + " Derece");
    Serial.println("Nem Orani      : %" + data.substring(ind1+1, ind2));
    Serial.println("Hava Basinci   : " + data.substring(ind2+1, ind3) + " hPa");
    Serial.println("Hareket X Ekseni: " + data.substring(ind3+1, ind4));
    Serial.println("Hareket Y Ekseni: " + data.substring(ind4+1, ind5));
    Serial.println("Hareket Z Ekseni: " + data.substring(ind5+1, ind6));
    Serial.println("GPS Enlem      : " + data.substring(ind6+1, ind7));
    Serial.println("GPS Boylam     : " + data.substring(ind7+1));
    Serial.println("================================");
  }
}