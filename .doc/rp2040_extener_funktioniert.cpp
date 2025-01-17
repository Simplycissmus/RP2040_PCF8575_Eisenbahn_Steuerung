#include <Arduino.h>
#include <Wire.h>

// I2C-Adressen der PCF8575 Expandern
#define PCF8575_ADDR_0x20 0x20
#define PCF8575_ADDR_0x21 0x21
#define PCF8575_ADDR_0x22 0x22

// GPIO-Pins am RP2040
#define BUTTON_GPIO 16
#define LED_GPIO 17

// Variablen zur Speicherung des LED-Zustands
bool ledsState = false;

// Variablen zur Entprellung des Tasters
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // 50 ms Entprellzeit
bool lastButtonState = HIGH;
bool buttonState = HIGH;

// Aktueller Zustand der PCF8575 0x20 und 0x21
uint16_t pcf8575_0x20_state = 0xFFFF; // Alle Bits auf HIGH (LEDs aus)
uint16_t pcf8575_0x21_state = 0xFFFF; // Alle Bits auf HIGH (LEDs aus)

// Funktion zum Schreiben an PCF8575
void writePCF8575(uint8_t addr, uint16_t data) {
  Wire.beginTransmission(addr);
  Wire.write(lowByte(data));
  Wire.write(highByte(data));
  Wire.endTransmission();
}

// Funktion zum Lesen von PCF8575 (nur für Inputs, Adresse 0x22)
uint16_t readPCF8575(uint8_t addr) {
  Wire.requestFrom(addr, (uint8_t)2);
  uint16_t data = 0;
  if (Wire.available()) {
    uint8_t low = Wire.read();
    uint8_t high = Wire.read();
    data = (high << 8) | low;
  }
  return data;
}

void setup() {
  // Serielle Kommunikation starten
  Serial.begin(115200);
  while (!Serial) { ; } // Warten bis die serielle Verbindung hergestellt ist

  Serial.println("RP2040 mit PCF8575 Test gestartet");

  // I2C initialisieren
  Wire.begin();

  // GPIO16 als Input mit Pull-Up Widerstand
  pinMode(BUTTON_GPIO, INPUT_PULLUP);

  // GPIO17 als Output, initial HIGH (LED aus)
  pinMode(LED_GPIO, OUTPUT);
  digitalWrite(LED_GPIO, HIGH);

  // PCF8575 0x20 und 0x21 als Output, initial alle HIGH (LEDs aus)
  writePCF8575(PCF8575_ADDR_0x20, pcf8575_0x20_state);
  writePCF8575(PCF8575_ADDR_0x21, pcf8575_0x21_state);

  // PCF8575 0x22 als Input, keine Initialisierung notwendig (Pull-ups extern oder intern)
  // Optional: Initialisierung oder Konfiguration, falls nötig

  Serial.println("Initialisierung abgeschlossen");
}

void toggleLEDs() {
  ledsState = !ledsState;

  if (ledsState) {
    // LEDs einschalten: Setze alle Bits auf LOW
    pcf8575_0x20_state = 0x0000;
    pcf8575_0x21_state = 0x0000;
    digitalWrite(LED_GPIO, LOW);
    Serial.println("LEDs eingeschaltet");
  } else {
    // LEDs ausschalten: Setze alle Bits auf HIGH
    pcf8575_0x20_state = 0xFFFF;
    pcf8575_0x21_state = 0xFFFF;
    digitalWrite(LED_GPIO, HIGH);
    Serial.println("LEDs ausgeschaltet");
  }

  // Schreiben der neuen Zustände an die PCF8575
  writePCF8575(PCF8575_ADDR_0x20, pcf8575_0x20_state);
  writePCF8575(PCF8575_ADDR_0x21, pcf8575_0x21_state);
}

void loop() {
  // Taster über GPIO16 lesen
  int reading = digitalRead(BUTTON_GPIO);

  // Entprellung
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      // Wenn der Taster gedrückt ist (LOW)
      if (buttonState == LOW) {
        toggleLEDs();
      }
    }
  }

  lastButtonState = reading;

  // Zusätzlich: Taster über PCF8575 0x22 lesen
  uint16_t pcf8575_0x22_state = readPCF8575(PCF8575_ADDR_0x22);
  
  // Angenommen, ein Taster ist an P0 bis P15 von PCF8575 0x22 angeschlossen
  // Prüfen, ob irgendein Bit LOW ist (Taster gedrückt)
  for (int i = 0; i < 16; i++) {
    if (!(pcf8575_0x22_state & (1 << i))) {
      toggleLEDs();
      // Warten bis der Taster losgelassen wird, um Mehrfachauslösungen zu vermeiden
      while (!(readPCF8575(PCF8575_ADDR_0x22) & (1 << i))) {
        delay(10);
      }
      break;
    }
  }

  // Optional: Ausgabe des aktuellen Zustands der PCF8575 0x22
  Serial.print("PCF8575 0x22 Zustand: 0x");
  Serial.println(pcf8575_0x22_state, HEX);

  delay(50); // Kurze Pause, um die Schleife nicht zu schnell laufen zu lassen
}
