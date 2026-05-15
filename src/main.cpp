#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

// Pines SPI
#define SS_PIN   5
#define RST_PIN  22
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando RC522...");

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  rfid.PCD_Init();

  Serial.println("Acerca una tarjeta para ESCRIBIR...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.println("\n--- TARJETA DETECTADA ---");

  // Mostrar UID
  Serial.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  // Clave por defecto
  MFRC522::MIFARE_Key key;
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;

  byte block = 4; // bloque donde escribir (seguro)

  // Mensaje a escribir (máx 16 bytes)
  byte dataBlock[16] = {
    'H','U','G','O',' ','E','D','G','A','R',' ',' ',' ',' ',' ',' '
  };

  // Autenticación
  MFRC522::StatusCode status = rfid.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    block,
    &key,
    &(rfid.uid)
  );

  if (status != MFRC522::STATUS_OK) {
    Serial.println("Error autenticando");
    return;
  }

  // Escribir bloque
  status = rfid.MIFARE_Write(block, dataBlock, 16);

  if (status != MFRC522::STATUS_OK) {
    Serial.println("Error escribiendo");
    return;
  }

  Serial.println("✅ Datos escritos correctamente");

  // Leer para verificar
  byte buffer[18];
  byte size = sizeof(buffer);

  status = rfid.MIFARE_Read(block, buffer, &size);

  if (status == MFRC522::STATUS_OK) {
    Serial.print("Contenido leido: ");
    for (byte i = 0; i < 16; i++) {
      Serial.print((char)buffer[i]);
    }
    Serial.println();
  }

  Serial.println("-------------------------");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(3000);
}