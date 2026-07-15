//#include <SPI.h>
//#include <MFRC522.h>
//
//#define RST_PIN 22  // Configurable
//#define SS_PIN  5   // SDA pin connected to GPIO5
//
//MFRC522 rfid(SS_PIN, RST_PIN);
//
//void setup() {
//  Serial.begin(115200);
//  SPI.begin();         // Init SPI bus
//  rfid.PCD_Init();     // Init MFRC522 module
//  Serial.println("Scan your RFID tag...");
//}
//
//void loop() {
//  // Look for new cards
//  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
//    return;
//  }
//
//  Serial.print("RFID UID: ");
//  for (byte i = 0; i < rfid.uid.size; i++) {
//    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
//    Serial.print(rfid.uid.uidByte[i], HEX);
//  }
//  Serial.println();
//
//  // Halt PICC (RFID card)
//  rfid.PICC_HaltA();
//}

const int buzzer = 9; //buzzer to arduino pin 9
}
