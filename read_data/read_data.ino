#include <SPI.h>
#include <MFRC522.h>
#include <RTClib.h>   // For real time clock (if you have DS3231/DS1307)

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);  // RFID reader
RTC_DS3231 rtc;                    // Real-time clock

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC, using default time!");
  }
  if (rtc.lostPower()) {
    // set to compile time if RTC lost power
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  Serial.println("RFID Logger Ready. Tap your card...");
}

void loop() {
  // Look for a new card
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Build UID string
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  // Get date and time
  DateTime now = rtc.now();
  char dateStr[11]; // YYYY-MM-DD
  sprintf(dateStr, "%04d-%02d-%02d", now.year(), now.month(), now.day());

  char timeStr[6];  // HH:MM
  sprintf(timeStr, "%02d:%02d", now.hour(), now.minute());

  // Send in format Python expects: DATA,Label,Date,Time,UID
  Serial.print("DATA,");
  Serial.print("Unknown,");   // default label (Python will map names later)
  Serial.print(dateStr);
  Serial.print(",");
  Serial.print(timeStr);
  Serial.print(",");
  Serial.println(uid);

  delay(1000); // small delay to prevent flooding
}
