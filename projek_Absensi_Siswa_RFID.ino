#include <SPI.h>
#include <LiquidCrystal_I2C.h>
#include <MFRC522.h>
#include <Preferences.h>

#define sda 5
#define reset 4
#define led 27

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(sda, reset);
Preferences memori;

String uidToString(MFRC522::Uid uid) {
  String kartu = "";
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) kartu += "0";
    kartu += String(uid.uidByte[i], HEX);
  }
  kartu.toUpperCase();
  return kartu;
}

int cariUID(String uid) {
  int jumlah = memori.getInt("jumlah", 0);
  for (int i = 0; i < jumlah; i++) {
    String key = "id" + String(i);
    String nilai = memori.getString(key.c_str(), "");

    if (nilai == uid) return i;
  }

  return -1; 
}

void simpanUID(String uid) {
  int jumlah = memori.getInt("jumlah", 0);

  String key = "id" + String(jumlah);
  memori.putString(key.c_str(), uid);
  memori.putInt("jumlah", jumlah + 1);
}

void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(led, OUTPUT);

  SPI.begin();
  mfrc522.PCD_Init();
  memori.begin("rfiddata", false);

  memori.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("SELAMAT DATANG");
  lcd.setCursor(0, 1);
  lcd.print("TEMPELKAN KARTU");

  digitalWrite(led, HIGH);
  delay(500);
  digitalWrite(led, LOW);
  delay(200);
  digitalWrite(led, HIGH);
  delay(200);
  digitalWrite(led, LOW);
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  String uid = uidToString(mfrc522.uid);
  int idx = cariUID(uid);

   if (idx == -1) {
    simpanUID(uid);
    int nomor = memori.getInt("jumlah", 0);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("KARTU TERDETEKSI");
    lcd.setCursor(0, 1);
    lcd.print("NOMOR  -> " + String(nomor));

    digitalWrite(led, HIGH);
    delay(800);
    digitalWrite(led, LOW);
    delay(200);
    digitalWrite(led, HIGH);
    delay(80);
    digitalWrite(led, LOW);

  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("NOMOR  -> " + String(idx + 1));
    lcd.setCursor(0, 1);
    lcd.print("STATUS -> HADIR");

    digitalWrite(led, HIGH);
    delay(500);
    for (int i = 0; i < 3; i++){
    digitalWrite(led, LOW);
    delay(200);
    digitalWrite(led, HIGH);
    delay(200);
    digitalWrite(led, LOW);
    }
  }
    while (mfrc522.PICC_IsNewCardPresent() || mfrc522.PICC_ReadCardSerial()) {
    delay(50);  
  }

  delay(3000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SELAMAT DATANG   ");
  lcd.setCursor(0, 1);
  lcd.print("TEMPELKAN KARTU");
}
