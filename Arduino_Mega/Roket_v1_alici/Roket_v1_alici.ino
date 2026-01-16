// Mega'da SoftwareSerial yerine donanımsal Serial1 (Pin 18, 19) kullanıyoruz.

/*
LoRa Modülü Pin	Arduino Mega Pini	Açıklama
VCC	3.3V veya 5V	Modül voltajına göre
GND	GND	Toprak
RX	18 (TX1)	Mega TX1'den LoRa RX'e
TX	19 (RX1)	LoRa TX'den Mega RX1'e
M0	7	Mod seçim pini
M1	8	Mod seçim pini
AUX	Boşta (veya istenirse bir pine)	Durum pini
*/
#define loraSerial Serial1 

const int M0 = 7; 
const int M1 = 8;

void setup() {
  pinMode(M0, OUTPUT); 
  pinMode(M1, OUTPUT);
  
  // Mod ayarı için M0 ve M1 HIGH yapılır (Parametre Modu)
  digitalWrite(M0, HIGH); 
  digitalWrite(M1, HIGH);
  delay(100);

  Serial.begin(9600);      // Bilgisayar bağlantısı
  loraSerial.begin(9600);  // LoRa bağlantısı (RX1-TX1)

  // Konfigürasyon komutu
  uint8_t config[] = {0xC0, 0x00, 0x01, 0x1A, 0x17, 0x44};
  loraSerial.write(config, sizeof(config));
  delay(500);

  // Normal çalışma modu için M0 ve M1 LOW yapılır
  digitalWrite(M0, LOW); 
  digitalWrite(digitalWrite(M1, LOW);
  
  Serial.println("Alici Hazir (Mega). Veri bekleniyor...");
}

void loop() {
  if (loraSerial.available()) {
    String data = loraSerial.readStringUntil('\n');
    
    // Verileri virgüllere göre ayırma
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