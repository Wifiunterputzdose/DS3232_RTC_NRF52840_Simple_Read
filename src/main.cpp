#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_TinyUSB.h>

#define DS3231_ADDRESS 0x68

#ifndef LED_GREEN
#define LED_GREEN LED_BUILTIN
#endif

uint8_t bcdToDec(uint8_t val) {
    return (val >> 4) * 10 + (val & 0x0F);
}

void scanI2C() {
    Serial.println("Starte I2C Scan...");

    Wire.setPins(D6, D7);
    Wire.begin();

    for (byte addr = 1; addr < 127; ++addr) {
        Serial.print("Adr 0x");
        if (addr < 16) Serial.print("0");
        Serial.print(addr, HEX);
        Serial.print(": ");

        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();

        if (err == 0) {
            Serial.println("OK");
        } else if (err == 4) {
            Serial.println("Fehler");
        } else {
            Serial.println("---");
        }

        delay(10); // ein bisschen Pause für stabilen Scan
    }
    Serial.println("Scan fertig");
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

    scanI2C();
}

void loop() {
    Serial.println("Loop läuft...");

    Wire.beginTransmission(DS3231_ADDRESS);
    Wire.write(0x00);

    if (Wire.endTransmission() != 0) {
        Serial.println("Fehler beim DS3231 (kein ACK!)");
    } else {
        Wire.requestFrom(DS3231_ADDRESS, 7);

        if (Wire.available() >= 7) {
            uint8_t sec = bcdToDec(Wire.read() & 0x7F);
            uint8_t min = bcdToDec(Wire.read());
            uint8_t hour = bcdToDec(Wire.read());
            Wire.read();
            uint8_t day = bcdToDec(Wire.read());
            uint8_t month = bcdToDec(Wire.read());
            uint8_t year = bcdToDec(Wire.read());

            Serial.print("Zeit: ");
            Serial.print(hour);
            Serial.print(":");
            Serial.print(min);
            Serial.print(":");
            Serial.print(sec);

            Serial.print("  Datum: ");
            Serial.print(day);
            Serial.print(".");
            Serial.print(month);
            Serial.print(".20");
            Serial.println(year);
        } else {
            Serial.println("Fehler beim Lesen vom DS3231!");
        }
    }

    digitalWrite(LED_GREEN, !digitalRead(LED_GREEN));
    delay(2000);
}