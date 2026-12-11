#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_Fingerprint.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <HTTPClient.h>

// ---------------- WiFi & Google Sheets ----------------
const char* ssid = "ytjt2";
const char* password = "jeejee29";
// The ID from your Google Script URL: https://script.google.com/macros/s/AKfycbzqKKkqZWIklrYlR0DVY847a3JIr6tsMQd-1pdcmycLMIHsLoGYumoYzSVeCwF2wq3B/exec
String GOOGLE_SCRIPT_ID = "AKfycbzqKKkqZWIklrYlR0DVY847a3JIr6tsMQd-1pdcmycLMIHsLoGYumoYzSVeCwF2wq3B"; 

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ---------------- RFID ----------------
#define SS_PIN 5
#define RST_PIN 4
MFRC522 rfid(SS_PIN, RST_PIN);

// ---------------- Fingerprint ----------------
HardwareSerial mySerial(2); 
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

// ---------------- Servo ----------------
#define SERVO_PIN 25
Servo doorServo;

// ---------------- Variables ----------------
bool doorOpen = false;
String lecturerUID = "c6557aa"; 

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.print("Connecting WiFi");

  // WiFi Connection
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1000);

  // Servo & RFID & Fingerprint (Pins unchanged)
  doorServo.attach(SERVO_PIN);
  doorServo.write(90); 
  SPI.begin();
  rfid.PCD_Init();
  mySerial.begin(57600, SERIAL_8N1, 16, 17);
  finger.begin(57600);

  if (finger.verifyPassword()) Serial.println("Fingerprint Ready");
  
  lcd.clear();
  lcd.print("System Ready");
  delay(1500);
}

// ---------------- Loop ----------------
void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Scan RFID/FP    ");

  // -------- RFID --------
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      uid += String(rfid.uid.uidByte[i], HEX);
    }
    uid.toLowerCase();

    if (uid == lecturerUID) {
      toggleDoor();
    } else {
      lcd.clear();
      lcd.print("Attendance OK");
      sendDataToGoogleSheets("RFID", uid);
      delay(1500);
    }
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  // -------- Fingerprint --------
  int fingerID = getFingerprintID();
  if (fingerID >= 0) {
    lcd.clear();
    lcd.print("Attendance OK");
    sendDataToGoogleSheets("Fingerprint", String(fingerID));
    delay(1500);
  }
  delay(100);
}

// ---------------- Send Data to Sheets ----------------
void sendDataToGoogleSheets(String type, String id) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    // URL for Google Apps Script
    String url = "https://script.google.com/macros/s/" + GOOGLE_SCRIPT_ID + "/exec?type=" + type + "&id=" + id;
    
    Serial.println("Sending data...");
    http.begin(url.c_str());
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println("Data sent successfully!");
    } else {
      Serial.println("Error on HTTP request");
    }
    http.end();
  }
}

// ---------------- Door & Fingerprint Functions (Unchanged) ----------------
void toggleDoor() {
  if (!doorOpen) {
    lcd.clear(); lcd.print("Lecturer open");
    doorServo.write(0); delay(80); doorServo.write(90);
    doorOpen = true;
  } else {
    lcd.clear(); lcd.print("Lecturer close");
    doorServo.write(180); delay(100); doorServo.write(90);
    doorOpen = false;
  }
  delay(2000);
  lcd.clear();
}

int getFingerprintID() {
  if (finger.getImage() != FINGERPRINT_OK) return -1;
  if (finger.image2Tz() != FINGERPRINT_OK) return -1;
  if (finger.fingerSearch() == FINGERPRINT_OK) return finger.fingerID;
  return -1;
}
