// include/PinConfig.h
#ifndef PINCONFIG_H
#define PINCONFIG_H

#include <Arduino.h>
#include <Wire.h>

// Enum für Pin-Gruppen
enum class PinGroup : uint8_t {
    OPERATING_MODE,  // Betriebsmodus-Kontrollen (T_C, T_OP, T_D1-D4)
    MAIN_CONTROL,    // Hauptrelais (RL1, RL2)
    SWITCHES,        // Schaltrelais (W1-W7)
    STOP_POINTS,     // Haltepunkte (T_1A-T_11A, T_1B-T_11B)
    STATUS_LEDS      // Status-LEDs
};

// Enum für Gerätetypen
enum class DeviceType : uint8_t {
    RP2040 = 0,
    EXTENDER = 1
};

// Struktur für Pin-Konfiguration
struct Pin {
    uint8_t number;              // Pin-Nummer auf dem Gerät (RP2040 GPIO oder Extender-Pin)
    DeviceType deviceType;       // Gerätetyp
    uint8_t extenderAddress;     // I2C-Adresse des Extenders (0 für RP2040)
    PinGroup group;              // Pin-Gruppe
    bool isOutput;               // Ist der Pin ein Ausgang
    const char* name;            // Name des Pins
    const char* description;     // Beschreibung des Pins

    Pin(uint8_t num, DeviceType type, uint8_t addr, PinGroup grp, bool out, const char* n, const char* desc = nullptr)
        : number(num), deviceType(type), extenderAddress(addr), group(grp), isOutput(out), name(n), description(desc) {}
};

// Klasse zur Verwaltung der Pin-Konfiguration
class PinConfig {
public:
    // Initialisierung der Pins und Expanders
    static void initializePins();
    static void initializeExpanders();

    // Funktion zur Überprüfung, ob ein Button gedrückt ist
    static bool isButtonPressed(const char* name);

    // Funktion zum Setzen einer LED
    static void setLED(const char* name, bool state);

    // Methode zum Abrufen der Pin-Instanz anhand der Pin-Nummer (nur RP2040)
    static const Pin* getPinByNumber(uint8_t devicePinNumber);

    // Methode zum Abrufen der Pin-Instanz anhand des Namens
    static const Pin* getPinByName(const char* name);

    // Neue Methode zur Überprüfung des I2C-Status
    static String getI2CStatus();

private:
    // Anzahl der Pins
    static const uint8_t TOTAL_PINS = 61; // RP2040 + Extender1 + Extender2 + Extender3

    // Array der Pins
    static Pin pins[TOTAL_PINS];

    // Hilfsfunktionen
    static void setupPinModes();
    static void setupExpandersInternal();
};

#endif // PINCONFIG_H
