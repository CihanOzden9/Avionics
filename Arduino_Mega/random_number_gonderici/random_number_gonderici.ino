// Mega'da donanımsal Serial1 kullanıyoruz, SoftwareSerial kütüphanesine gerek yok.
#define loraSerial Serial1 

const int M0 = 7; // Digital 7
const int M1 = 8; // Digital 8

void setup() {
  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);
  
  // Parametre ayar modu
  digitalWrite(M0, HIGH);
  digitalWrite(M1, HIGH);
  delay(100);

  Serial.begin(9600);      // Bilgisayar ekranı için
  loraSerial.begin(9600);  // LoRa modülü için (RX1, TX1 pinleri)

  // LoRa Konfigürasyon Ayarları
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);

  // Normal iletim modu
  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);
  delay(100);
  
  randomSeed(analogRead(0)); 
  Serial.println("Mega Verici Hazir! Rastgele sayilar gonderiliyor...");
}

void loop() {
  int sayi = random(1, 11); 
  loraSerial.println(sayi); // Sayıyı gönder ve satır sonu ekle (\n)
  
  Serial.print("Gonderilen Sayi: ");
  Serial.println(sayi);
  
  delay(5000); 
}