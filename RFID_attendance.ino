#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9
#define SS_PIN 10

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("RFID Attendance");
  delay(2000);
  lcd.clear();
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  lcd.setCursor(0,0);
  lcd.print("Card ID:");
  lcd.setCursor(0,1);
  lcd.print(uid);
  lcd.print("  ");
  Serial.println("Attendance Recorded: " + uid);
  
  delay(2000); // Wait before next read
  lcd.clear();
}

