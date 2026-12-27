#ifndef PINCONFIG_H
#define PINCONFIG_H

#include <Arduino.h>
#include <array>
#include <map>
#include <vector>
#include <string>

// Enum für Pin-Gruppen
enum class PinGroup : uint8_t {
    OPERATING_MODE,  // Betriebsmodus-Kontrollen (BASE, OP, D1-D4)
    MAIN_CONTROL,    // Hauptrelais (RL1, RL2)
    SWITCHES,        // Schaltrelais (W1-W7)
    STOP_POINTS,     // Haltepunkte (T1-T11)
    STATUS_LEDS,     // Status-LEDs
    COUNT
};

// Enum für Gerätetypen
enum class DeviceType : uint8_t {
    RP2040 = 0,
    EXTENDER = 1
};

// Struktur für Geräte-Konfiguration
struct Device {
    DeviceType type;
    uint8_t id;
    uint8_t address;  // I2C-Adresse (0 für RP2040)
    uint8_t maxPins;

    constexpr Device(DeviceType t, uint8_t i, uint8_t addr, uint8_t max)
        : type(t), id(i), address(addr), maxPins(max) {}
};

// Struktur für Pin-Konfiguration
struct Pin {
    uint8_t number;       // Pin-Nummer auf dem Gerät
    uint8_t deviceId;     // Geräte-ID
    PinGroup group;       // Pin-Gruppe
    bool isOutput;        // Ist der Pin ein Ausgang
    const char* name;     // Name des Pins
    const char* description; // Beschreibung des Pins

    constexpr Pin(uint8_t num, uint8_t dev, PinGroup grp, bool out,
                  const char* n, const char* desc = nullptr)
        : number(num), deviceId(dev), group(grp), isOutput(out),
          name(n), description(desc) {}
};

// Namespace für vordefinierte Geräte
namespace Devices {
    constexpr Device RP2040{DeviceType::RP2040, 0, 0x00, 30};  // RP2040 hat maximal 30 GPIO Pins
    constexpr Device EXT1{DeviceType::EXTENDER, 1, 0x20, 16};  // PCF8575 0x20
    constexpr Device EXT2{DeviceType::EXTENDER, 2, 0x21, 16};  // PCF8575 0x21
    constexpr Device EXT3{DeviceType::EXTENDER, 3, 0x22, 16};  // PCF8575 0x22
}

// Konstante für die maximale Anzahl von Haltepunkten
constexpr uint8_t MAX_HALTEPUNKTE = 11;

// Makro zur Definition von Pins mit Beschreibung
#define DEFINE_PIN(num, dev, group, out, name, desc) \
    Pin(num, dev.id, group, out, name, desc)

// PinConfig-Klasse zur Verwaltung der Pin-Konfiguration
class PinConfig {
public:
    // Konstanten
    static constexpr uint8_t I2C_SDA_PIN = 4;
    static constexpr uint8_t I2C_SCL_PIN = 5;
    static constexpr uint8_t MAX_EXTENDERS = 3;

    // Initialisierung und Validierung
    static bool validateConfiguration();
    static void generatePinMaps();
    static std::vector<std::string> validatePinMappings();

    // Gruppierung
    static std::vector<const Pin*> getPinsInGroup(PinGroup group);
    static bool isValidPin(const Pin& pin);

    // Dokumentationsgenerierung
    static void printPinConfiguration();

    // Pin nach Namen abrufen
    static const Pin* getPinByName(const char* name);

    // Definiere DEFAULT_PINS als statisches Mitglied mit C++17 Inline-Initialisierung
    static inline constexpr std::array<Pin, 61> DEFAULT_PINS = {
        // Betriebsmodus-Taster (RP2040 direkt)
        DEFINE_PIN(0, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_BASE",
                   "Taster Grundzustand"),
        DEFINE_PIN(1, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_OP",
                   "Taster Betriebszustand"),
        DEFINE_PIN(2, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D1",
                   "Taster Fahrstrasse D1"),
        DEFINE_PIN(3, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D2",
                   "Taster Fahrstrasse D2"),
        DEFINE_PIN(6, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D3",
                   "Taster Fahrstrasse D3"), 
        DEFINE_PIN(7, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D4",
                   "Taster Fahrstrasse D4"),

        // Hauptrelais (RP2040 direkt)
        DEFINE_PIN(8, Devices::RP2040, PinGroup::MAIN_CONTROL, true, "RL1",
                   "Relais Fahrspannungsumschaltung"),
        DEFINE_PIN(9, Devices::RP2040, PinGroup::MAIN_CONTROL, true, "RL2",
                   "Relais Richtungsumschaltung"),

        // Weichenrelais (RP2040 direkt)
        DEFINE_PIN(10, Devices::RP2040, PinGroup::SWITCHES, true, "R_W1↑",
                   "Relais Weiche 1 Abzweig"),
        DEFINE_PIN(11, Devices::RP2040, PinGroup::SWITCHES, true, "R_W1→",
                   "Relais Weiche 1 Geradeaus"),
        DEFINE_PIN(12, Devices::RP2040, PinGroup::SWITCHES, true, "R_W2↑",
                   "Relais Weiche 2 Abzweig"),
        DEFINE_PIN(13, Devices::RP2040, PinGroup::SWITCHES, true, "R_W2→",
                   "Relais Weiche 2 Geradeaus"),
        DEFINE_PIN(14, Devices::RP2040, PinGroup::SWITCHES, true, "R_W3↑",
                   "Relais Weiche 3 Abzweig"),
        DEFINE_PIN(15, Devices::RP2040, PinGroup::SWITCHES, true, "R_W3→",
                   "Relais Weiche 3 Geradeaus"),
        DEFINE_PIN(16, Devices::RP2040, PinGroup::SWITCHES, true, "R_W4↑",
                   "Relais Weiche 4 Abzweig"),
        DEFINE_PIN(17, Devices::RP2040, PinGroup::SWITCHES, true, "R_W4→",
                   "Relais Weiche 4 Geradeaus"),
        DEFINE_PIN(18, Devices::RP2040, PinGroup::SWITCHES, true, "R_W5↑",
                   "Relais Weiche 5 Abzweig"),
        DEFINE_PIN(19, Devices::RP2040, PinGroup::SWITCHES, true, "R_W5→",
                   "Relais Weiche 5 Geradeaus"),
        DEFINE_PIN(20, Devices::RP2040, PinGroup::SWITCHES, true, "R_W6↑",
                   "Relais Weiche 6 Abzweig"),
        DEFINE_PIN(21, Devices::RP2040, PinGroup::SWITCHES, true, "R_W6→",
                   "Relais Weiche 6 Geradeaus"),
        DEFINE_PIN(22, Devices::RP2040, PinGroup::SWITCHES, true, "R_W7↑",
                   "Relais Weiche 7 Abzweig"),
        DEFINE_PIN(23, Devices::RP2040, PinGroup::SWITCHES, true, "R_W7→",
                   "Relais Weiche 7 Geradeaus"),

        // Status LEDs auf RP2040
        DEFINE_PIN(24, Devices::RP2040, PinGroup::STATUS_LEDS, true, "L_C",
                   "LED Grundzustand"),
        DEFINE_PIN(25, Devices::RP2040, PinGroup::STATUS_LEDS, true, "L_D",
                   "LED Betriebszustand"),

        // Extender 1 (0x20) - Haltepunkt-Taster A
        DEFINE_PIN(1, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_1A",
                   "Taster Haltepunkt 1A"),
        DEFINE_PIN(2, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_2A",
                   "Taster Haltepunkt 2A"),
        DEFINE_PIN(3, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_3A",
                   "Taster Haltepunkt 3A"),
        DEFINE_PIN(4, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_4A",
                   "Taster Haltepunkt 4A"),
        DEFINE_PIN(5, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_5A",
                   "Taster Haltepunkt 5A"),
        DEFINE_PIN(6, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_6A",
                   "Taster Haltepunkt 6A"),
        DEFINE_PIN(7, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_7A",
                   "Taster Haltepunkt 7A"),
        DEFINE_PIN(8, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_8A",
                   "Taster Haltepunkt 8A"),
        DEFINE_PIN(9, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_9A",
                   "Taster Haltepunkt 9A"),
        DEFINE_PIN(10, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_10A",
                   "Taster Haltepunkt 10A"),
        DEFINE_PIN(11, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_11A",
                   "Taster Haltepunkt 11A"),

        // Extender 2 (0x21) - Haltepunkt-Taster B
        DEFINE_PIN(1, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_1B",
                   "Taster Haltepunkt 1B"),
        DEFINE_PIN(2, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_2B",
                   "Taster Haltepunkt 2B"),
        DEFINE_PIN(3, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_3B",
                   "Taster Haltepunkt 3B"),
        DEFINE_PIN(4, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_4B",
                   "Taster Haltepunkt 4B"),
        DEFINE_PIN(5, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_5B",
                   "Taster Haltepunkt 5B"),
        DEFINE_PIN(6, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_6B",
                   "Taster Haltepunkt 6B"),
        DEFINE_PIN(7, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_7B",
                   "Taster Haltepunkt 7B"),
        DEFINE_PIN(8, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_8B",
                   "Taster Haltepunkt 8B"),
        DEFINE_PIN(9, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_9B",
                   "Taster Haltepunkt 9B"),
        DEFINE_PIN(10, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_10B",
                   "Taster Haltepunkt 10B"),
        DEFINE_PIN(11, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_11B",
                   "Taster Haltepunkt 11B"),

        // Extender 3 (0x22) - LEDs
        DEFINE_PIN(1, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_1A",
                   "LED Haltepunkt 1A"),
        DEFINE_PIN(2, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_2A",
                   "LED Haltepunkt 2A"),
        DEFINE_PIN(3, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_3A",
                   "LED Haltepunkt 3A"),
        DEFINE_PIN(4, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_4A",
                   "LED Haltepunkt 4A"),
        DEFINE_PIN(5, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_5A",
                   "LED Haltepunkt 5A"),
        DEFINE_PIN(6, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_6A",
                   "LED Haltepunkt 6A"),
        DEFINE_PIN(7, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_7A",
                   "LED Haltepunkt 7A"),
        DEFINE_PIN(8, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_8A",
                   "LED Haltepunkt 8A"),
        DEFINE_PIN(9, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_9A",
                   "LED Haltepunkt 9A"),
        DEFINE_PIN(10, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_10A",
                   "LED Haltepunkt 10A"),
        DEFINE_PIN(11, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_11A",
                   "LED Haltepunkt 11A"),
        DEFINE_PIN(12, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D1",
                   "LED Fahrstraße D1"),
        DEFINE_PIN(13, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D2",
                   "LED Fahrstraße D2"),
        DEFINE_PIN(14, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D3",
                   "LED Fahrstraße D3"),
        DEFINE_PIN(15, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D4",
                   "LED Fahrstraße D4")
    };

private:
    static std::map<PinGroup, std::vector<const Pin*>> groupPinMap;
    static std::map<std::string, const Pin*> pinNameMap;

    friend class PinManager;
};

#endif // PINCONFIG_H