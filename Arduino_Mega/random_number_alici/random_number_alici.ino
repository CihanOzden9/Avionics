// Mega'da donanımsal Serial1 (18, 19) kullanıyoruz.
#define loraSerial Serial1 

const int M0 = 7; 
const int M1 = 8;

void setup() {
  pinMode(M0, OUTPUT); 
  pinMode(M1, OUTPUT);
  
  // Parametre Ayar Modu (M0=1, M1=1)
  digitalWrite(M0, HIGH); 
  digitalWrite(M1, HIGH);
  delay(100);

  Serial.begin(9600);      // Bilgisayar Seri Monitörü
  loraSerial.begin(9600);  // LoRa Modülü (RX1, TX1)

  // Alıcı için Konfigürasyon (Verici ile aynı olmalı)
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);

  // Normal Çalışma Modu (M0=0, M1=0)
  digitalWrite(M0, LOW); 
  digitalWrite(M1, LOW);
  delay(100);
  
  Serial.println("Mega Alici Hazir! Veri bekleniyor...");
}

void loop() {
  // LoRa üzerinden veri geldi mi kontrol et
  if (loraSerial.available()) {
    // Gelen veriyi satır sonuna kadar oku
    String gelenVeri = loraSerial.readStringUntil('\n');
    
    Serial.print("--- YENI VERI ALINDI ---  => ");
    Serial.println(gelenVeri);
  }
}