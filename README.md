# 🚂 RP2040 PCF8575 Eisenbahnsteuerung

## Übersicht

Moderne Mikrocontroller-basierte Steuerung für Modelleisenbahnanlagen mit dem RP2040 (Raspberry Pi Pico) und PCF8575 I²C I/O-Expandern. Das System ermöglicht präzise Weichen- und Haltepunktsteuerung über physische Taster mit konfigurierbaren Zuständen und Fahrstraßen.

## 🎯 Features

- **Weichensteuerung**: Präzise Ansteuerung von bis zu 11 Weichen mit Impulsdauer-Kontrolle
- **Haltepunktsteuerung**: Verwaltung von 11 Haltepunkten in zwei unabhängigen Gruppen (A/B)
- **Zustandsmaschine**: Definierte Systemzustände (C, D, D1-D4) für verschiedene Fahrstraßen
- **I²C-Erweiterung**: Verwendung von PCF8575 16-Bit I/O-Expandern für zusätzliche Ein-/Ausgänge
- **Echtzeit-Kontrolle**: Kollisionsvermeidung und sichere Fahrstraßenschaltung
- **Debug-Ausgabe**: Detaillierte Statusmeldungen über Serial Monitor

## 🛠️ Hardware

### Komponenten
- **2x RP2040** (Raspberry Pi Pico)
- **PCF8575** I²C I/O-Expander (Adressen: 0x20, 0x21, 0x22)
- **Physische Taster** für Zustandsauswahl und Haltepunkte
- **LED-Anzeigen** für Statusrückmeldung
- **Relais** für Weichenantriebe

### Pin-Konfiguration
- **GPIO 0-9**: Haupttaster (T_C, T_D, T_D1-T_D4)
- **GPIO 10-20**: Haltepunkte Gruppe A
- **GPIO 21-24**: Haltepunkte Gruppe B
- **GPIO 25**: Interne Status-LED
- **I²C**: SDA/SCL für PCF8575-Kommunikation

## 📁 Projektstruktur

```
├── include/
│   ├── ButtonHandler.h        # Taster-Eingabeverarbeitung
│   ├── Haltepunktsteuerung.h  # Haltepunkt-Logik
│   ├── PinConfig.h             # Hardware-Konfiguration
│   ├── StartupManager.h        # Boot-Sequenz
│   ├── StateManager.h          # Zustandsverwaltung
│   ├── SystemState.h           # Systemzustände
│   ├── Utilities.h             # Hilfsfunktionen
│   └── Weichensteuerung.h      # Weichen-Logik
├── src/
│   └── [Implementierungen]
├── .doc/
│   └── Technische Dokumentation.md
└── platformio.ini              # Build-Konfiguration
```

## 🚀 Installation & Build

### Voraussetzungen
- [PlatformIO](https://platformio.org/) IDE oder CLI
- USB-Kabel für RP2040-Programmierung

### Build-Prozess
```bash
# Repository klonen
git clone https://github.com/Simplycissmus/RP2040_PCF8575_Eisenbahn_Steuerung.git
cd RP2040_PCF8575_Eisenbahn_Steuerung

# Mit PlatformIO kompilieren
pio run

# Auf RP2040 hochladen
pio run -t upload

# Serial Monitor öffnen
pio device monitor
```

## 💻 Verwendung

### Systemzustände

| Zustand | Beschreibung | Aktivierung |
|---------|--------------|-------------|
| **C** | Grundzustand | T_C Taster |
| **D** | Betriebszustand | T_D Taster |
| **D1-D4** | Fahrstraßen 1-4 | T_D1-T_D4 Taster |

### Haltepunkte
- **Gruppe A**: 11 Haltepunkte (T_1A bis T_11A)
- **Gruppe B**: 11 Haltepunkte (T_1B bis T_11B)
- Toggle-Funktion: Taster schaltet Haltepunkt ein/aus

### Debug-Ausgabe
Der Serial Monitor zeigt im Sekundentakt:
- Letzte gedrückte Taste
- Aktive Weichenpositionen
- Haltepunkt-Status
- I²C-Kommunikationsstatus

## 📚 Dokumentation

Ausführliche technische Dokumentation siehe [.doc/Technische Dokumentation.md](.doc/Technische%20Dokumentation.md)

## 🤝 Beitragen

Contributions sind willkommen! Bitte erstellen Sie einen Fork und öffnen Sie einen Pull Request mit Ihren Änderungen.

## 📝 Lizenz

Dieses Projekt ist Open Source. Details zur Lizenz folgen.

## 👥 Autoren

**R. & P. Aeberhard**  
Ein Generationen-übergreifendes Projekt: Vaters elektromechanische Expertise trifft auf moderne Mikrocontroller-Lösungen.

---

*"Wo klassische Relais auf moderne Mikrocontroller treffen"* 🚂✨