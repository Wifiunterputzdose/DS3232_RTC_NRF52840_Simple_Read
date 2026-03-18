#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_TinyUSB.h>

#define DS3231_ADDRESS 0x68

#ifndef LED_GREEN
#define LED_GREEN LED_BUILTIN
#endif

// BCD <-> Dezimal Funktionen
uint8_t bcdToDec(uint8_t val) { return (val >> 4) * 10 + (val & 0x0F); }
uint8_t decToBcd(uint8_t val) { return ((val / 10) << 4) | (val % 10); }

// Einmaliges Setzen der RTC-Zeit
void setDS3231() {
    Wire.beginTransmission(DS3231_ADDRESS);
    Wire.write(0x00); // Start bei Sekunden
    Wire.write(decToBcd(0));   // Sekunden
    Wire.write(decToBcd(30));  // Minuten
    Wire.write(decToBcd(14));  // Stunden (24h)
    Wire.write(decToBcd(4));   // Wochentag (1=Mo)
    Wire.write(decToBcd(18));  // Tag
    Wire.write(decToBcd(3));   // Monat
    Wire.write(decToBcd(26));  // Jahr = 2026 → 0x26
    Wire.endTransmission();
}

void setup() {
     Serial.begin(115200);

    // Warte, bis USB Serial bereit ist
    uint32_t start = millis();
    while (!Serial && (millis() - start < 5000)) {
        // optional LED blinken oder warten
    }

    Serial.println("System On");
    pinMode(LED_GREEN, OUTPUT);

    Wire.setPins(D6, D7);
    Wire.begin();

    setDS3231(); // einmal Datum/Uhrzeit setzen
    Serial.println("DS3231 Zeit gesetzt!");
}

void loop() {
    // RTC auslesen
    Wire.beginTransmission(DS3231_ADDRESS);
    Wire.write(0x00); // Start bei Sekunden
    if (Wire.endTransmission() != 0) {
        Serial.println("Fehler beim DS3231 (kein ACK!)");
    } else {
        Wire.requestFrom(DS3231_ADDRESS, 7);
        if (Wire.available() >= 7) {
            uint8_t sec = bcdToDec(Wire.read() & 0x7F);
            uint8_t min = bcdToDec(Wire.read());
            uint8_t hour = bcdToDec(Wire.read());
            Wire.read(); // Wochentag ignorieren
            uint8_t day = bcdToDec(Wire.read());
            uint8_t month = bcdToDec(Wire.read());
            uint8_t year = bcdToDec(Wire.read());

            Serial.print("Zeit: ");
            Serial.print(hour); Serial.print(":");
            Serial.print(min);  Serial.print(":");
            Serial.print(sec);

            Serial.print("  Datum: ");
            Serial.print(day); Serial.print(".");
            Serial.print(month); Serial.print(".20");
            Serial.println(year);
        } else {
            Serial.println("Fehler beim Lesen vom DS3231!");
        }
    }

    // LED blinkt
    digitalWrite(LED_GREEN, !digitalRead(LED_GREEN));
    delay(2000);
}