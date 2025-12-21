# Eisenbahnsteuerung 
## Technische Dokumentation

### Dokumentinformation

| Information  | Details                                   |
|-------------|-------------------------------------------|
| Projekt     | Eisenbahnsteuerung                        |
| Version     | 6.3                                       |
| Status      | Software-Dokumentation in Bearbeitung     |
| Datum       | 21. Dezember 2025                         |
| Autoren     | R. & P. Aeberhard                         |

---

## Inhaltsverzeichnis

- [Eisenbahnsteuerung](#eisenbahnsteuerung)
  - [Technische Dokumentation](#technische-dokumentation)
    - [Dokumentinformation](#dokumentinformation)
  - [Inhaltsverzeichnis](#inhaltsverzeichnis)
  - [1. Einführung](#1-einführung)
    - [1.1 Projektübersicht](#11-projektübersicht)
    - [1.2 Systemarchitektur](#12-systemarchitektur)
  - [2. Funktionelle Beschreibung](#2-funktionelle-beschreibung)
    - [2.1 Grundzustände](#21-grundzustände)
    - [2.2 Betriebsmodi](#22-betriebsmodi)
  - [3. Zustandsmatrizen](#3-zustandsmatrizen)
    - [3.1 Fahrstrassen-Logik (Betriebsmodus)](#31-fahrstrassen-logik-betriebsmodus)
    - [3.2 Fahrstromverteilung](#32-fahrstromverteilung)
    - [3.3 Weichenzustand](#33-weichenzustand)
    - [3.4 Haltepunkt-Steuerung](#34-haltepunkt-steuerung)
  - [4. Hardware](#4-hardware)
  - [4.1 Ein- und Ausgänge](#41-ein--und-ausgänge)
    - [4.1.1 Systemübersicht](#411-systemübersicht)
    - [4.1.2 Eingänge (Taster) – RP2040 gesteuert](#412-eingänge-taster--rp2040-gesteuert)
    - [4.1.3 Ausgänge (Relais und LEDs) – RP2040 und I/O-Extender gesteuert](#413-ausgänge-relais-und-leds--rp2040-und-io-extender-gesteuert)
      - [4.1.3.1 Relais – RP2040 gesteuert](#4131-relais--rp2040-gesteuert)
      - [4.1.3.2 LEDs – I/O-Extender gesteuert](#4132-leds--io-extender-gesteuert)
    - [4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert](#414-ein--und-ausgänge-taster-leds--konsolen-gesteuert)
    - [4.2 Hardware-Umsetzung](#42-hardware-umsetzung)
      - [4.2.1 RP2040 Mikrocontroller](#421-rp2040-mikrocontroller)
      - [Pin-Belegung RP2040](#pin-belegung-rp2040)
      - [4.2.2 PCF8575 I2C Port-Extender](#422-pcf8575-i2c-port-extender)
    - [4.2.4 Pin-Belegung I/O-Extender](#424-pin-belegung-io-extender)
      - [Extender 1 (Adresse 0x20) - Input Haltepunkte "grün"](#extender-1-adresse-0x20---input-haltepunkte-grün)
      - [Extender 2 (Adresse 0x21) - Input Haltepunkte "rot"](#extender-2-adresse-0x21---input-haltepunkte-rot)
      - [Extender 3 (Adresse 0x22) - Output](#extender-3-adresse-0x22---output)
    - [Legende und wichtige Hinweise](#legende-und-wichtige-hinweise)
    - [Pin-Verteilung und Validierung](#pin-verteilung-und-validierung)
  - [4.3 Elektronische Verbindungsprinzipien](#43-elektronische-verbindungsprinzipien)
    - [4.3.1 Grundprinzipien der Verdrahtung](#431-grundprinzipien-der-verdrahtung)
    - [4.3.2 Besonderheiten der Implementierung](#432-besonderheiten-der-implementierung)
      - [Konsole](#konsole)
      - [Spannungsebenen](#spannungsebenen)
      - [Steuerungslogik](#steuerungslogik)
    - [4.3.3 I2C-Busprinzip](#433-i2c-busprinzip)
- [5. Softwarestand der Eisenbahnsteuerung](#5-softwarestand-der-eisenbahnsteuerung)
  - [5.1 Softwarearchitektur und Klassenstruktur](#51-softwarearchitektur-und-klassenstruktur)
    - [5.1.1 Übersicht der Softwarekomponenten](#511-übersicht-der-softwarekomponenten)
    - [5.1.2 Modulbeschreibungen](#512-modulbeschreibungen)
  - [5.2 Programmatische Implementierung](#52-programmatische-implementierung)
    - [5.2.1 Systeminitialisierung (setup())](#521-systeminitialisierung-setup)
    - [5.2.2 Hauptprogrammschleife (loop())](#522-hauptprogrammschleife-loop)
    - [5.2.3 Weichensteuerung](#523-weichensteuerung)
    - [5.2.4 I2C Kommunikation](#524-i2c-kommunikation)
  - [5.3 Besondere Implementierungsaspekte](#53-besondere-implementierungsaspekte)
    - [5.3.1 Taster-Entprellung](#531-taster-entprellung)
    - [5.3.2 LED-Steuerung](#532-led-steuerung)
  - [5.4 Sicherheits- und Fehlerbehandlung](#54-sicherheits--und-fehlerbehandlung)
    - [5.4.1 Implementierte Sicherheitsmechanismen](#541-implementierte-sicherheitsmechanismen)
    - [5.4.2 Debugging und Monitoring](#542-debugging-und-monitoring)

---

## 1. Einführung

### 1.1 Projektübersicht
Diese Dokumentation beschreibt die Logik2-Version der Weichensteuerung. Sie basiert auf dem RP2040 Mikrocontroller und stellt eine Weiterentwicklung des ursprünglichen Designs dar, mit dem Ziel einer präziseren Nachbildung des Originalverhaltens.

### 1.2 Systemarchitektur
Das System steuert sieben Weichen (W1-W7) mit verschiedenen Zuständen und Fahrstrassen. Die Steuerung erfolgt über Taster und bietet verschiedene Betriebsmodi.

---

## 2. Funktionelle Beschreibung

### 2.1 Grundzustände
Das System kennt folgende Grundzustände:
- Grundzustand (C)
- D-Zustand
- Fahrstrassen (D1-D4)

### 2.2 Betriebsmodi

**Zustandsdiagramm der Betriebsmodi:**

```
                    ┌──────────────────────────────────┐
                    │                                  │
                    ▼                                  │
    ┌─────────────────────────────┐                    │
    │     C (Grundzustand)        │                    │
    │  ─────────────────────────  │                    │
    │  Alle Weichen in            │                    │
    │  Grundposition              │                    │
    └─────────────────────────────┘                    │
           │              │                            │
           │ D-Taste      │ D1-D4 Taste                │ C-Taste
           ▼              ▼                            │
    ┌─────────────┐   ┌─────────────────────────┐      │
    │     D       │   │    Fahrstrassen         │      │
    │  (Betriebs- │   │  ┌─────┬─────┬────┬────┐│      │
    │   zustand)  │   │  │ D1  │ D2  │ D3 │ D4 ││──────┘
    └─────────────┘   │  └─────┴─────┴────┴────┘│
           │          │  Spezifische Weichen-   │
           │          │  positionen gemäss      │
           │ C-Taste  │  Matrix 3.3             │
           │          └─────────────────────────┘
           │                     │
           └──────────┬──────────┘
                      ▼
              [Zurück zu C]
```

**Zustandsübergänge:**

| Von-Zustand | Nach-Zustand | Auslöser      |
|-------------|--------------|---------------|
| Start       | C            | Systemstart   |
| C           | D            | T_D Taste     |
| C           | D1-D4        | T_D1-T_D4     |
| D           | C            | T_C Taste     |
| D1-D4       | C            | T_C Taste     |

---

## 3. Zustandsmatrizen

### 3.1 Fahrstrassen-Logik (Betriebsmodus)
Stand: 04.11.2024 RAe

Die Fahrstrassen-Logik definiert das Zusammenspiel der Hauptrelais (RL1, RL2) mit den Fahrstrassen-Ausgängen (D1-D4). Dabei werden die **Eingänge** als Taster (**T_C**, **T_D**, **T_D1**, etc.) und die **Ausgänge** als LEDs auf den Tastern (**L_C**, **L_D1**, etc.) bezeichnet.

**Tabelle: Fahrstrassen-Logik**

| Ausgänge \ Eingänge | T\_C | T\_D | T\_D1 | T\_D2 | T\_D3 | T\_D4 |
| ------------------- | ---- | ---- | ----- | ----- | ----- | ----- |
| **L\_C**            | I    | Ø    | Ø     | Ø     | Ø     | Ø     |
| **L\_D**            | Ø    | I    | Ø     | Ø     | Ø     | Ø     |
| **RL1**             | Ø    | I    | I     | I     | I     | I     |
| **RL2**             | Ø    | I    | Ø     | Ø     | Ø     | Ø     |
| **L\_D1**           | Ø    | Ø    | I     | Ø     | Ø     | Ø     |
| **L\_D2**           | Ø    | Ø    | Ø     | I     | Ø     | Ø     |
| **L\_D3**           | Ø    | Ø    | Ø     | Ø     | I     | Ø     |
| **L\_D4**           | Ø    | Ø    | Ø     | Ø     | Ø     | I     |

**Legende:**

- **Ausgänge (LED Betriebsmodus)**
  - **L\_C:** LED für den Grundzustand.
  - **L\_D:** LED für den Betriebszustand.
  - **RL1:** Hauptrelais für Fahrspannungsumschaltung.
  - **RL2:** Hauptrelais für Richtungsumschaltung.
  - **L\_D1 - L\_D4:** LEDs zur Anzeige der aktivierten Fahrstrassen D1-D4.
- **Eingänge (Taster):**
  - **T\_C:** Taster für den Grundzustand.
  - **T\_D:** Taster für den Betriebszustand.
  - **T\_D1 - T\_D4:** Taster zur Aktivierung der Fahrstrassen D1-D4.
- **I:** LED oder Relais aktiv (leuchtet/gezogen).
- **Ø:** LED oder Relais inaktiv (aus/nicht gezogen).

---

### 3.2 Fahrstromverteilung
Stand: 19.11.2024 RAe

| Fahrtrichtung | Eingang   | FR-A1 | FR-A2 | FR-B1 | FR-B2 |       | RL1   | RL2   | L_Betriebsmodus |
|---------------|-----------|-------|-------|-------|-------|-------|-------|-------|-----------------|
| ----          | T_C       | B     | B     | B     | B     |       | Ø     | Ø     | L_C             |
| ----          | T_D       | A     | A     | A     | A     |       | I     | I     | L_D             |
| ↻             | T_D1      | A     | A     | A     | B     |       | I     | Ø     | L_D1            |
| ↺             | T_D2      | A     | A     | A     | B     |       | I     | Ø     | L_D2            |
| ↻             | T_D3      | A     | A     | A     | B     |       | I     | Ø     | L_D3            |
| ↺             | T_D4      | A     | A     | A     | B     |       | I     | Ø     | L_D4            |

**Legende:**
- **FR-A1, FR-A2**: Fahrtregler Hauptstrecke
- **FR-B1, FR-B2**: Fahrtregler Nebenstrecke
- **RL1, RL2**: Relais für Fahrspannung und Richtungsumschaltung
- **L_Fahrtrichtung**: LED-Anzeige für aktive Fahrtrichtung
- **T_C, T_D, T_D1-D4**: Taster für Grund- und Betriebszustände
- **A/B**: Schalterstellungen der Fahrtregler
- **I/Ø**: Relais aktiv/inaktiv

---

### 3.3 Weichenzustand
Stand: 23.11.2024 RAe

**Tabelle A: Weichen W1–W4**

| Zustand | Taster | W1 ↑ | W1 → | W2 ↑ | W2 → | W3 ↑ | W3 → | W4 ↑ | W4 → |
|---------|--------|------|------|------|------|------|------|------|------|
| **C**   | T_C    | Ø    | П    | Ø    | П    | Ø    | П    | Ø    | П    |
| **D**   | T_D    | П    | Ø    | Ø    | П    | Ø    | П    | П    | Ø    |
| **D1**  | T_D1   | П    | Ø    | Ø    | П    | Ø    | П    | П    | Ø    |
| **D2**  | T_D2   | П    | Ø    | П    | Ø    | Ø    | П    | П    | Ø    |
| **D3**  | T_D3   | П    | Ø    | Ø    | П    | Ø    | П    | П    | Ø    |
| **D4**  | T_D4   | П    | Ø    | Ø    | П    | Ø    | П    | П    | Ø    |
| *Ausgang* |      | R_W1↑| R_W1→| R_W2↑| R_W2→| R_W3↑| R_W3→| R_W4↑| R_W4→|

**Tabelle B: Weichen W5–W7**

| Zustand | Taster | W5 ↑ | W5 → | W6 ↑ | W6 → | W7 ↑ | W7 → |
|---------|--------|------|------|------|------|------|------|
| **C**   | T_C    | Ø    | П    | П    | Ø    | Ø    | П    |
| **D**   | T_D    | Ø    | П    | П    | Ø    | Ø    | П    |
| **D1**  | T_D1   | Ø    | П    | П    | Ø    | Ø    | П    |
| **D2**  | T_D2   | Ø    | П    | П    | Ø    | Ø    | П    |
| **D3**  | T_D3   | Ø    | П    | Ø    | П    | Ø    | П    |
| **D4**  | T_D4   | Ø    | П    | Ø    | П    | П    | Ø    |
| *Ausgang* |      | R_W5↑| R_W5→| R_W6↑| R_W6→| R_W7↑| R_W7→|

**Legende:**
- **↑, →:** Abzweig- bzw. Geradeausposition der Weiche.
- **П (Impuls):** Relais wird kurzzeitig aktiviert (ca. 1 Sekunde).
- **Ø:** Relais inaktiv.
- **R_Wx↑, R_Wx→:** Relais-Ausgang für die Weichensteuerung (durch RP2040 gesteuert).

**Hinweis zu den Weichen-LEDs:**

Die LEDs zur Anzeige der Weichenstellung (L_W1↑, L_W1→, L_W2↑, L_W2→, ..., L_W7↑, L_W7→) werden **nicht** vom RP2040, sondern von der **separaten Schaltkonsole** gesteuert. Die LEDs leuchten dauerhaft und zeigen die aktuelle Position der jeweiligen Weiche an (Abzweig oder Geradeaus).

---

### 3.4 Haltepunkt-Steuerung
Die Haltepunkt-Steuerung koordiniert elf Haltestellensignale (T1–T11) und deren zugehörige Schienenunterbrecher. Dargestellt in mehreren Matrizen:

**Matrix 1: Grundzustände und Betriebszustand (C, D, D1-D4)**
Diese Matrix zeigt die LED-Zustände der Haltepunkte in den Grundzuständen und im Betriebszustand. Die Fahrstrassen D1-D4 haben keinen Einfluss auf die Haltepunkte.

**Tabelle A: Haltepunkte 1–4**

| Betriebszustand         | L_1A | L_1B | L_2A | L_2B | L_3A | L_3B | L_4A | L_4B |
|-------------------------|------|------|------|------|------|------|------|------|
| **C (Grundzustand)**    | I    | Ø    | Ø    | I    | Ø    | I    | Ø    | I    |
| **D (Betriebszustand)** | Ø    | I    | I    | Ø    | Ø    | I    | Ø    | I    |
| **D1-D4 (irrelevant)**  | ---  | ---  | ---  | ---  | ---  | ---  | ---  | ---  |

**Tabelle B: Haltepunkte 5–8**

| Betriebszustand         | L_5A | L_5B | L_6A | L_6B | L_7A | L_7B | L_8A | L_8B |
|-------------------------|------|------|------|------|------|------|------|------|
| **C (Grundzustand)**    | Ø    | I    | I    | Ø    | I    | Ø    | Ø    | I    |
| **D (Betriebszustand)** | Ø    | I    | I    | Ø    | Ø    | I    | Ø    | I    |
| **D1-D4 (irrelevant)**  | ---  | ---  | ---  | ---  | ---  | ---  | ---  | ---  |

**Tabelle C: Haltepunkte 9–11**

| Betriebszustand         | L_9A | L_9B | L_10A | L_10B | L_11A | L_11B |
|-------------------------|------|------|-------|-------|-------|-------|
| **C (Grundzustand)**    | Ø    | I    | Ø     | I     | I     | Ø     |
| **D (Betriebszustand)** | Ø    | I    | Ø     | I     | I     | Ø     |
| **D1-D4 (irrelevant)**  | ---  | ---  | ---   | ---   | ---   | ---   |

**Matrix 2: Manueller Modus (Dm)**  
Diese Matrix zeigt die Logik der manuellen Steuerung *eines* Haltepunkt-Paares (z.B. L\_1A / L\_1B). Diese Logik gilt **analog für alle elf Haltepunkte** (L\_2A/L\_2B bis L\_11A/L\_11B).

| Situation       | L_xA (Grün) | L_xB (Rot) |
| :-------------- | :---------- | :--------- |
| **T\_xA gedrückt** | **I**        | **Ø**      |
| **T\_xB gedrückt** | **Ø**        | **I**      |

**Legende:**
- **I:** LED leuchtet (aktiv) - LOW geschaltet.
- **Ø:** LED leuchtet nicht (inaktiv) - HIGH geschaltet.
- **---:** Keine Zustandsänderung (vorheriger Zustand bleibt erhalten).
- **L\_1A - L\_11A:** Grüne LEDs der Haltepunkte (Durchfahrt), gesteuert vom **RP2040**.
- **L\_1B - L\_11B:** Rote LEDs der Haltepunkte (Halt), gesteuert von der **Schaltkonsole**.
- **T\_xA / T\_xB:** Steht stellvertretend für die Tasterpaare T\_1A/T\_1B bis T\_11A/T\_11B.



---

## 4. Hardware


![Systemarchitektur Eisenbahnsteuerung](schema.png)

Die Eisenbahnsteuerung basiert auf einer modularen Hardware-Architektur mit dem RP2040 Mikrocontroller als zentraler Steuereinheit. Das System gliedert sich in vier Hauptkomponenten:


1. **Mikrocontroller-Einheit**
   - RP2040 als zentrale Steuerung
   - I2C-Bus für Peripherie-Kommunikation
   - 24 direkt genutzte GPIO-Pins

2. **I/O-Erweiterung**
   - Drei PCF8575 Port-Extender (Adressen 0x20-0x22)
   - Gesamterweiterung um 48 I/O-Pins
   - Verteilte Steuerung von LEDs und Tastern

3. **Direktanschlüsse**
   - Betriebstaster für Grundfunktionen
   - Weichenrelais für Streckenkonfiguration
   - Hauptrelais für Fahrstromsteuerung

4. **Externe Schaltkonsole**
   - Eigenständige Bedieneinheit
   - Separate Stromversorgung
   - Unabhängige Weichensteuerung



## 4.1 Ein- und Ausgänge

Die Hardware der Eisenbahnsteuerung besteht aus zwei Hauptkomponenten:
1. Einem RP2040 (Raspberry Pi Pico) als zentraler Mikrocontroller
2. Drei PCF8575 I2C Port-Extendern zur I/O-Erweiterung

### 4.1.1 Systemübersicht

Die Steuerung verarbeitet insgesamt:
- 28 Eingänge (Taster)
- 33 Ausgänge (LEDs und Relais)
- 7 Weichen mit je 2 Richtungen
- 11 Haltepunkte mit je 2 LEDs (grün/rot)

### 4.1.2 Eingänge (Taster) – RP2040 gesteuert

Eingänge sind als Taster ausgeführt und dienen der manuellen Steuerung verschiedener Funktionen. Der RP2040 erkennt Tasterzustände durch **Pull-up-Konfiguration** und verarbeitet sie als **aktiv LOW**.

| Eingang           | Beschreibung                                     | Funktion                                                                                                  | Anzahl | Steuerung durch RP2040 | Spannung (V) |
| :--------------- | :----------------------------------------------- | :-------------------------------------------------------------------------------------------------------- | :----- | :---------------------- | :----------- |
| **T_C**          | Taster C                                         | Aktiviert den Grundzustand.                                                                               | 1      | Aktiv LOW              | 3.3          |
| **T_D**          | Taster D                                         | Aktiviert den Betriebszustand.                                                                            | 1      | Aktiv LOW              | 3.3          |
| **T_D1**         | Taster D1                                        | Aktiviert die Fahrstrasse D1 (Fahrtrichtung ↻).                                                           | 1      | Aktiv LOW              | 3.3          |
| **T_D2**         | Taster D2                                        | Aktiviert die Fahrstrasse D2 (Fahrtrichtung ↺).                                                           | 1      | Aktiv LOW              | 3.3          |
| **T_D3**         | Taster D3                                        | Aktiviert die Fahrstrasse D3 (Fahrtrichtung ↻).                                                           | 1      | Aktiv LOW              | 3.3          |
| **T_D4**         | Taster D4                                        | Aktiviert die Fahrstrasse D4 (Fahrtrichtung ↺).                                                           | 1      | Aktiv LOW              | 3.3          |
| **T_1A - T_11A** | Taster 1A bis 11A                                | Steuern die grünen LEDs (L_1A – L_11A) der Haltepunkte 1 bis 11 (Durchfahrt).                              | 11     | Aktiv LOW              | 3.3          |
| **T_1B - T_11B** | Taster 1B bis 11B                                | Steuern die roten LEDs (L_1B – L_11B) der Haltepunkte 1 bis 11 (Halt). **Schalten die grünen LEDs aus.** | 11     | Aktiv LOW              | 3.3          |
| **Gesamt**       |                                                 |                                                                                                           | **28** |                         |              |

### 4.1.3 Ausgänge (Relais und LEDs) – RP2040 und I/O-Extender gesteuert

Die Ausgänge umfassen sowohl die **Relais** für die Steuerung der Weichen sowie die **Hauptrelais** und **Betriebs-LEDs**, als auch die **LEDs** über die I/O-Extender. Die LEDs werden gemäss den Eigenschaften des PCF8575 aktiv auf **LOW** (Sink Current) geschaltet.

#### 4.1.3.1 Relais – RP2040 gesteuert

| **Ausgang**        | **Beschreibung**                    | **Funktion**                                | **Anzahl** | **Steuerung durch RP2040** | **Spannung (V)** |
|--------------------|-------------------------------------|---------------------------------------------|------------|-----------------------------|-------------------|
| **R_W1↑ - R_W7↑**  | Relais Weiche 1–7 ↑                  | Schaltet die Weiche in die Abzweigposition. | 7          | Impuls (1s **HIGH**)        | 3.3               |
| **R_W1→ - R_W7→**  | Relais Weiche 1–7 →                  | Schaltet die Weiche in die Geradeausposition.| 7          | Impuls (1s **HIGH**)        | 3.3               |
| **RL1**            | Hauptrelais für Fahrspannungsumschaltung | Steuert die primäre Stromversorgung.         | 1          | Dauerzustand (LOW)          | 3.3               |
| **RL2**            | Hauptrelais für Richtungsumschaltung | Wechselt die Fahrtrichtung.                  | 1          | Dauerzustand (LOW)          | 3.3               |
| **Gesamt**         |                                     |                                             | **16**     |                             |                   |


#### 4.1.3.2 LEDs – I/O-Extender gesteuert

**LED-Beschaltung:**
```
PCF8575 Pin ---- LED ---- Vorwiderstand ---- VCC
```
Die LEDs leuchten bei einem **LOW**-Signal (aktiv) und sind bei einem **HIGH**-Signal aus.

| Ausgang           | Beschreibung                                 | Funktion                                      | Anzahl | Steuerung                      | Spannung (V)                 |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|--------------------------------|-------------------------------|
| **L_C**           | LED Grundzustand                             | Signalisiert den Grundzustand.                | 1      | **RP2040** (GP24), LOW aktiv   | 3.3                           |
| **L_D**           | LED Betriebszustand                          | Signalisiert den Betriebszustand.             | 1      | **RP2040** (GP26), LOW aktiv   | 3.3                           |
| **L_D1 - L_D4**   | LEDs für Fahrstrassen D1–D4                  | Anzeigen der aktivierten Fahrstrasse.         | 4      | I/O-Extender (0x22), LOW aktiv | 3.3                           |
| **L_1A - L_11A**  | LEDs Haltepunkte 1–11 Grün                   | Zeigen Durchfahrt an.                         | 11     | I/O-Extender (0x22), LOW aktiv | 3.3 (intern), Konsole 15V¹    |
| **L_1B - L_11B**  | LEDs Haltepunkte 1–11 Rot                    | Zeigen Halt an.                               | 0      | **Konsole** (nicht RP2040)     | 15V (externe Schaltkonsole)   |
| **Gesamt**        |                                              |                                               | **17** |                                |                               |

<small>¹ Bei manchen Konsoleninstallationen erfolgt die LED-Versorgung mit 15V, da diese mit Vorwiderständen auf der Konsole belegt sind.</small>  
<small>² Die roten LEDs (L_1B - L_11B) werden nicht vom RP2040 oder Extender gesteuert.</small>

### 4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert

| Eingang/Ausgang    | Beschreibung                                  | Funktion                                      | Anzahl | Steuerung |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|----------|
| **T_W1↑ - T_W7↑** | Weichentaster 1–7 (Abzweigposition ↑)        | Schaltet die Weichen in die Abzweigposition.   | 7      | Konsole  |
| **T_W1→ - T_W7→** | Weichentaster 1–7 (Geradeausposition →)      | Schaltet die Weichen in die Geradeausposition. | 7      | Konsole  |
| **L_W1↑ - L_W7↑** | LED Weiche 1–7 ↑                             | Zeigt den Zustand der Abzweigposition an.      | 7      | Konsole  |
| **L_W1→ - L_W7→** | LED Weiche 1–7 →                             | Zeigt den Zustand der Geradeausposition an.    | 7      | Konsole  |
| **L_1B - L_11B**  | Rote LEDs der Haltepunkte 1–11               | Zeigen Halt an (manuelle Schaltkonsole).       | 11     | Konsole  |
| **Gesamt**        |                                              |                                               | **39** |          |


### 4.2 Hardware-Umsetzung

#### 4.2.1 RP2040 Mikrocontroller

Der Raspberry Pi Pico (RP2040) dient als zentraler Mikrocontroller und bietet:
- 26 programmierbare GPIO-Pins
- Hardware I2C für die Kommunikation mit den Port-Extendern
- 3.3V Betriebsspannung
- Integriertes USB für Programmierung und Debugging

<div style="page-break-after: always;"></div>
<!-- pagebreak -->


#### Pin-Belegung RP2040

| Pin | Board-Label | GPIO   | Funktion | Beschreibung                     | Signal-Typ                 |
| --- | ----------- | ------ | -------- | -------------------------------- | -------------------------- |
| 1   | GP0         | GP0    | T_C      | Taster Grundzustand              | Input (Pull-up 10kΩ)       |
| 2   | GP1         | GP1    | T_OP     | Taster Betriebszustand           | Input (Pull-up 10kΩ)       |
| 3   | GP2         | GP2    | T_D1     | Taster Fahrstrasse D1             | Input (Pull-up 10kΩ)       |
| 4   | GP3         | GP3    | T_D2     | Taster Fahrstrasse D2             | Input (Pull-up 10kΩ)       |
| 5   | GP4         | GP4    | I2C_SDA  | I2C-Datenleitung zur I/O-Extender | Input (I2C, Open Drain)    |
| 6   | GND         | -      | GND      | Masse                            | Masse                      |
| 7   | GP5         | GP5    | I2C_SCL  | I2C-Taktleitung zur I/O-Extender | Input (I2C, Open Drain)    |
| 8   | GP6         | GP6    | T_D3     | Taster Fahrstrasse D3             | Input (Pull-up 10kΩ)       |
| 9   | GP7         | GP7    | T_D4     | Taster Fahrstrasse D4             | Input (Pull-up 10kΩ)       |
| 10  | GP8         | GP8    | RL1      | Relais Fahrspannungsumschaltung   | Output (Dauerzustand LOW)  |
| 11  | GP9         | GP9    | RL2      | Relais Richtungsumschaltung      | Output (Dauerzustand LOW)  |
| 12  | GP10        | GP10   | R_W1↑    | Relais Weiche 1 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 13  | GP11        | GP11   | R_W1→    | Relais Weiche 1 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 14  | GP12        | GP12   | R_W2↑    | Relais Weiche 2 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 15  | GND         | -      | GND      | Masse                            | Masse                      |
| 16  | GP13        | GP13   | R_W2→    | Relais Weiche 2 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 17  | GP14        | GP14   | R_W3↑    | Relais Weiche 3 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 18  | GP15        | GP15   | R_W3→    | Relais Weiche 3 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 19  | GP16        | GP16   | R_W4↑    | Relais Weiche 4 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 20  | GP17        | GP17   | R_W4→    | Relais Weiche 4 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 21  | GP18        | GP18   | R_W5↑    | Relais Weiche 5 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 22  | GP19        | GP19   | R_W5→    | Relais Weiche 5 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 23  | GP20        | GP20   | R_W6↑    | Relais Weiche 6 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 24  | GP21        | GP21   | R_W6→    | Relais Weiche 6 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 25  | GP22        | GP22   | R_W7↑    | Relais Weiche 7 Abzweig          | Output (Impuls ca. 1000ms, HIGH) |
| 26  | GP23        | GP23   | R_W7→    | Relais Weiche 7 Geradeaus        | Output (Impuls ca. 1000ms, HIGH) |
| 27  | GP24        | GP24   | L_C      | LED Grundzustand                 | Output (LOW)                     |
| 28  | GP25        | GP25   | -        | Interne LED                      | -                                |
| 29  | AG          | -      | AGND     | Analoge Masse                    | Masse                            |
| 30  | AO          | GP26   | L_D      | LED Betriebszustand              | -                          |
| 31  | A1          | GP27   | -        | -                                | -                          |
| 32  | A2          | GP28   | -        | -                                | -                          |
| 33  | A3          | GP29   | -        | -                                | -                          |
| 34  | RUN         | -      | Reset    | Prozessor-Reset                  | Input                      |
| 35  | GND         | -      | GND      | Masse                            | Masse                      |
| 36  | 3V3         | -      | VDD      | 3.3V Ausgang                     | Power Out                  |
| 37  | 3V3_EN      | -      | Enable   | 3.3V Enable                      | Input                      |
| 38  | GND         | -      | GND      | Masse                            | Masse                      |
| 39  | VSYS        | -      | VIN      | Eingangsspannung                 | Power In                   |
| 40  | VBUS        | -      | USB 5V   | USB-Versorgung                   | Power In                   |


#### 4.2.2 PCF8575 I2C Port-Extender

Drei PCF8575 I2C Port-Extender erweitern die verfügbaren I/O-Pins:
- 16-Bit bidirektionale I/O-Ports
- I2C-Schnittstelle (400 kHz)
- Integrierte Pull-up Widerstände
- Interrupt-Funktion (nicht verwendet)

**Adressen:**
- Extender 1: 0x20
- Extender 2: 0x21
- Extender 3: 0x22


### 4.2.4 Pin-Belegung I/O-Extender

Die I/O-Extender (**PCF8575**) erweitern die Anzahl der verfügbaren Ein- und Ausgänge des RP2040. Jeder Extender verfügt über **16 I/O-Pins**. Die Haltepunkt-Taster und LEDs werden über diese Extender gesteuert.

#### Extender 1 (Adresse 0x20) - Input Haltepunkte "grün"

| Pin | Board-Label | GPIO | Funktion | Beschreibung           | Signal-Typ     |
| --- | ----------- | ---- | -------- | ---------------------- | -------------- |
| -   | VDD         | -    | +3.3V    | Versorgungsspannung +3.3V | Power          |
| -   | VSS         | -    | GND      | Masse                  | Ground         |
| -   | P0.0        | P0   | -        | -                      | -              |
| -   | P0.1        | P1   | T_1A     | Taster Haltepunkt 1A   | Input (Pull-up) |
| -   | P0.2        | P2   | T_2A     | Taster Haltepunkt 2A   | Input (Pull-up) |
| -   | P0.3        | P3   | T_3A     | Taster Haltepunkt 3A   | Input (Pull-up) |
| -   | P0.4        | P4   | T_4A     | Taster Haltepunkt 4A   | Input (Pull-up) |
| -   | P0.5        | P5   | T_5A     | Taster Haltepunkt 5A   | Input (Pull-up) |
| -   | P0.6        | P6   | T_6A     | Taster Haltepunkt 6A   | Input (Pull-up) |
| -   | P0.7        | P7   | T_7A     | Taster Haltepunkt 7A   | Input (Pull-up) |
| -   | P1.0        | P8   | T_8A     | Taster Haltepunkt 8A   | Input (Pull-up) |
| -   | P1.1        | P9   | T_9A     | Taster Haltepunkt 9A   | Input (Pull-up) |
| -   | P1.2        | P10  | T_10A    | Taster Haltepunkt 10A  | Input (Pull-up) |
| -   | P1.3        | P11  | T_11A    | Taster Haltepunkt 11A  | Input (Pull-up) |
| -   | P1.4        | P12  | -        | -                      | -              |
| -   | P1.5        | P13  | -        | -                      | -              |
| -   | P1.6        | P14  | -        | -                      | -              |
| -   | P1.7        | P15  | -        | -                      | -              |
| -   | A0          | -    | Adresspin | Adresspin A0          | Input          |
| -   | A1          | -    | Adresspin | Adresspin A1          | Input          |
| -   | A2          | -    | Adresspin | Adresspin A2          | Input          |
| -   | SDA         | -    | I2C Data | I2C Datensignal        | I2C            |
| -   | SCL         | -    | I2C Clock | I2C Taktsignal        | I2C            |

#### Extender 2 (Adresse 0x21) - Input Haltepunkte "rot"

| Pin | Board-Label | GPIO | Funktion | Beschreibung           | Signal-Typ     |
| --- | ----------- | ---- | -------- | ---------------------- | -------------- |
| -   | VDD         | -    | +3.3V    | Versorgungsspannung +3.3V | Power          |
| -   | VSS         | -    | GND      | Masse                  | Ground         |
| -   | P0.0        | P0   | -        | -                      | -              |
| -   | P0.1        | P1   | T_1B     | Taster Haltepunkt 1B   | Input (Pull-up) |
| -   | P0.2        | P2   | T_2B     | Taster Haltepunkt 2B   | Input (Pull-up) |
| -   | P0.3        | P3   | T_3B     | Taster Haltepunkt 3B   | Input (Pull-up) |
| -   | P0.4        | P4   | T_4B     | Taster Haltepunkt 4B   | Input (Pull-up) |
| -   | P0.5        | P5   | T_5B     | Taster Haltepunkt 5B   | Input (Pull-up) |
| -   | P0.6        | P6   | T_6B     | Taster Haltepunkt 6B   | Input (Pull-up) |
| -   | P0.7        | P7   | T_7B     | Taster Haltepunkt 7B   | Input (Pull-up) |
| -   | P1.0        | P8   | T_8B     | Taster Haltepunkt 8B   | Input (Pull-up) |
| -   | P1.1        | P9   | T_9B     | Taster Haltepunkt 9B   | Input (Pull-up) |
| -   | P1.2        | P10  | T_10B    | Taster Haltepunkt 10B  | Input (Pull-up) |
| -   | P1.3        | P11  | T_11B    | Taster Haltepunkt 11B  | Input (Pull-up) |
| -   | P1.4        | -    | -        | -                      | -              |
| -   | P1.5        | -    | -        | -                      | -              |
| -   | P1.6        | -    | -        | -                      | -              |
| -   | P1.7        | -    | -        | -                      | -              |
| -   | A0          | -    | Adresspin | Adresspin A0          | Input          |
| -   | A1          | -    | Adresspin | Adresspin A1          | Input          |
| -   | A2          | -    | Adresspin | Adresspin A2          | Input          |
| -   | SDA         | -    | I2C Data | I2C Datensignal        | I2C            |
| -   | SCL         | -    | I2C Clock | I2C Taktsignal        | I2C            |

#### Extender 3 (Adresse 0x22) - Output

| Pin | Board-Label | GPIO | Funktion | Beschreibung           | Signal-Typ      |
| --- | ----------- | ---- | -------- | ---------------------- | --------------- |
| -   | VDD         | -    | +3.3V    | Versorgungsspannung +3.3V | Power           |
| -   | VSS         | -    | GND      | Masse                  | Ground          |
| -   | P0.0        | P0   | -        | -                      | -               |
| -   | P0.1        | P1   | L_1A     | LED Haltepunkt 1A      | Output (LOW)   |
| -   | P0.2        | P2   | L_2A     | LED Haltepunkt 2A      | Output (LOW)   |
| -   | P0.3        | P3   | L_3A     | LED Haltepunkt 3A      | Output (LOW)   |
| -   | P0.4        | P4   | L_4A     | LED Haltepunkt 4A      | Output (LOW)   |
| -   | P0.5        | P5   | L_5A     | LED Haltepunkt 5A      | Output (LOW)   |
| -   | P0.6        | P6   | L_6A     | LED Haltepunkt 6A      | Output (LOW)   |
| -   | P0.7        | P7   | L_7A     | LED Haltepunkt 7A      | Output (LOW)   |
| -   | P1.0        | P8   | L_8A     | LED Haltepunkt 8A      | Output (LOW)   |
| -   | P1.1        | P9   | L_9A     | LED Haltepunkt 9A      | Output (LOW)   |
| -   | P1.2        | P10  | L_10A    | LED Haltepunkt 10A     | Output (LOW)   |
| -   | P1.3        | P11  | L_11A    | LED Haltepunkt 11A     | Output (LOW)   |
| -   | P1.4        | P12  | L_D1     | LED Fahrstraße D1      | Output (LOW)   |
| -   | P1.5        | P13  | L_D2     | LED Fahrstraße D2      | Output (LOW)   |
| -   | P1.6        | P14  | L_D3     | LED Fahrstraße D3      | Output (LOW)   |
| -   | P1.7        | P15  | L_D4     | LED Fahrstraße D4      | Output (LOW)   |
| -   | A0          | -    | Adresspin | Adresspin A0          | Input           |
| -   | A1          | -    | Adresspin | Adresspin A1          | Input           |
| -   | A2          | -    | Adresspin | Adresspin A2          | Input           |
| -   | SDA         | -    | I2C Data | I2C Datensignal        | I2C             |
| -   | SCL         | -    | I2C Clock | I2C Taktsignal        | I2C             |

### Legende und wichtige Hinweise

**Pull-up Widerstände:**
- Alle Taster-Eingänge am RP2040 benötigen externe 10kΩ Pull-up Widerstände gegen 3.3V
- Die Taster-Eingänge an den I/O-Extendern verwenden die internen Pull-ups des PCF8575
- I2C-Leitungen (SDA/SCL) benötigen je einen 4.7kΩ Pull-up Widerstand gegen 3.3V

**Signaltypen:**
- **Input**: Eingang, aktiv LOW (Taster gegen GND)
- **Output**: Ausgang, aktiv LOW (LED gegen VCC)
- **Output**: Ausgang, aktiv HIGH (Relais gegen GND)
- **I2C**: Bidirektionale Kommunikation mit Open-Drain-Konfiguration (GP4/GP5)
- **Power**: Spannungsversorgung und Referenzen
- **Ground**: Systemerdung

**Besonderheiten:**
1. Die betriebsrelevanten Taster (T_C, T_OP, T_D1-T_D4) sind direkt am RP2040 angeschlossen.
2. Alle LEDs sind aktiv LOW geschaltet.
3. **Die Relais werden mit 1000ms-Impulsen (HIGH) angesteuert.**
4. Freie Pins sind als Reserven für zukünftige Erweiterungen vorgesehen.

### Pin-Verteilung und Validierung

| Kategorie    | Anzahl | RP2040 | Ext1 (0x20) | Ext2 (0x21) | Ext3 (0x22) | Status |
|--------------|--------|--------|-------------|-------------|-------------|--------|
| **Eingänge** | 28     | 6      | 11          | 11          | 0           | ✅      |
| **Ausgänge** | 33     | 18     | 0           | 0           | 15          | ✅      |
| **Gesamt**   | 61     | 24     | 11          | 11          | 15          | ✅      |

---


## 4.3 Elektronische Verbindungsprinzipien

### 4.3.1 Grundprinzipien der Verdrahtung

Das System basiert auf zwei fundamentalen Schaltungsprinzipien:
1. **Active-LOW Ausgänge für LEDs und Relais:**
   - **LED-Anschlussprinzip:**
     Die LEDs werden nach dem Active-LOW Prinzip angeschlossen. Dies bedeutet:
     - Die LED-Anode (+) wird über einen Vorwiderstand mit der Versorgungsspannung verbunden.
     - Die LED-Kathode (-) wird mit dem Steuerpin verbunden.
     - Beim Setzen des Pins auf **LOW** leuchtet die LED.
     - Beim Setzen des Pins auf **HIGH** erlischt die LED.
   
   - **Relais-Anschlussprinzip:**
     Die Relais werden ebenfalls nach dem Active-LOW Prinzip gesteuert. Dies bedeutet:
     - Die Relais-Anode (+) wird über einen Vorwiderstand mit der Versorgungsspannung verbunden.
     - Die Relais-Kathode (-) wird mit dem Steuerpin verbunden.
     - Beim Setzen des Pins auf **HIGH** wird das Relais aktiviert.
     - Beim Setzen des Pins auf **LOW** wird das Relais deaktiviert.

2. **Pull-up Eingänge für Taster:**
   Die Taster arbeiten nach dem Pull-up Prinzip:
   - Ein Kontakt des Tasters wird mit Masse (GND) verbunden.
   - Der andere Kontakt geht an den Steuerpin.
   - Der Steuerpin wird intern als Pull-up konfiguriert.
   - Beim Drücken des Tasters wird der Pin auf **LOW** gezogen.
   - Im Ruhezustand hält der Pull-up den Pin auf **HIGH**.

**Änderungen:**
- **Relais-Anschlussprinzip:** Klärung, dass Relais durch das Setzen der Pins auf **HIGH** aktiviert und auf **LOW** deaktiviert werden, um die korrekte Steuerungslogik zu reflektieren.

### 4.3.2 Besonderheiten der Implementierung

#### Konsole

Die Konsole operiert **vollständig unabhängig** vom RP2040 und den I/O-Extendern. Es besteht keine I2C-Verbindung zwischen der Konsole und dem RP2040. Somit kann die Software auf dem RP2040 den Zustand der Konsolen-Komponenten nicht überwachen oder beeinflussen.

**Schlüsselpunkte:**
- **Unabhängigkeit:** Die Konsole funktioniert autonom ohne Interaktion mit dem RP2040.
- **Status unbekannt:** Der RP2040 kennt den aktuellen Zustand der Konsolen-LEDs und Taster nicht und muss in der Logik entsprechend agieren.
- **Kommunikation:** Es gibt keine bidirektionale Kommunikation über I2C zwischen der Konsole und dem RP2040.

#### Spannungsebenen
- Das gesamte System arbeitet mit 3.3V Logik
- LEDs werden über 220Ω Vorwiderstände betrieben
- Die I2C-Leitungen benötigen 4.7kΩ Pull-up Widerstände

#### Steuerungslogik
**LED-Steuerung:**
```text
VCC (3.3V) --- [220Ω] --- LED(+) LED(-) --- Steuerpin
Steuerpin LOW  -> LED leuchtet
Steuerpin HIGH -> LED aus
```

**Taster-Steuerung:**
```text
VCC (3.3V) --[interner Pull-up]--+
                                 |
Steuerpin -----------------------+--[Taster]--- GND
```

### 4.3.3 I2C-Busprinzip

Das I2C-Bussystem verbindet den RP2040 mit den Port-Extendern:
- Gemeinsame Datenleitungen (SDA und SCL) für alle Teilnehmer
- Jeder Extender hat eine eindeutige I2C-Adresse
- Pull-up Widerstände nur einmal pro Busleitung erforderlich

---

# 5. Softwarestand der Eisenbahnsteuerung

## 5.1 Softwarearchitektur und Klassenstruktur

### 5.1.1 Übersicht der Softwarekomponenten

Die Software ist nach dem Prinzip der Separation of Concerns in eigenständige Module aufgeteilt:

**Klassenstruktur:**

```
┌─────────────────────────────────────────────────────────────────────────┐
│                              Main                                       │
│  +setup()  +loop()                                                      │
└──────┬──────────┬──────────┬───────────────┬──────────────┬─────────────┘
       │          │          │               │              │
       ▼          ▼          ▼               ▼              ▼
┌──────────────┐ ┌──────────────┐ ┌───────────────┐ ┌──────────────────┐
│ButtonHandler │ │ StateManager │ │Weichensteuerung│ │Haltepunktsteuerung│
├──────────────┤ ├──────────────┤ ├───────────────┤ ├──────────────────┤
│+handleButtons│ │-currentState │ │-weichenStatus │ │-haltepunkte-     │
│+handleHalte- │ │+setState()   │ │  [7]          │ │  Zustaende[2][11]│
│ punktButtons │ │+getCurrentS. │ │+setWeiche()   │ │+setHaltepunkte() │
└──────┬───────┘ └──────┬───────┘ │+update()      │ │+setHaltepunktLED │
       │                │         └───────────────┘ └──────────────────┘
       │                │                ▲                    ▲
       │                │                │                    │
       └────────────────┴────────────────┴────────────────────┘
                          verwendet
```

**Abhängigkeiten:**

| Modul               | Verwendet                              |
|---------------------|----------------------------------------|
| Main                | StateManager, ButtonHandler, Weichensteuerung, Haltepunktsteuerung, StartupManager |
| ButtonHandler       | StateManager                           |
| StateManager        | Weichensteuerung, Haltepunktsteuerung  |

### 5.1.2 Modulbeschreibungen

| Modul | Hauptaufgaben | Wichtige Methoden |
|-------|---------------|-------------------|
| `main.cpp` | - System-Initialisierung<br>- Hauptprogrammschleife<br>- Koordination der Module | - `setup()`<br>- `loop()` |
| `PinConfig` | - Pin-Konfiguration<br>- I/O-Management<br>- Hardware-Abstraktion | - `initializePins()`<br>- `isButtonPressed()`<br>- `setLED()` |
| `StateManager` | - Zustandsverwaltung<br>- Koordination der Subsysteme<br>- LED-Steuerung | - `setState()`<br>- `getCurrentState()`<br>- `getStateName()` |
| `Weichensteuerung` | - Weichensteuerung<br>- Impulssteuerung<br>- Fahrstraßenlogik | - `setWeiche()`<br>- `update()`<br>- `setFahrstrasse()` |
| `Haltepunktsteuerung` | - LED-Steuerung<br>- Zustandsmanagement<br>- I/O-Extender Kommunikation | - `setHaltepunkte()`<br>- `setHaltepunktLED()`<br>- `readExtender()` |
| `ButtonHandler` | - Tastererkennung<br>- Entprellung<br>- Ereignisweiterleitung | - `handleButtons()`<br>- `handleHaltepunktButtons()` |
| `StartupManager` | - Systemstart<br>- LED-Test<br>- Initialisierungssequenz | - `startSequence()` |
| `Utilities` | - Hilfsfunktionen<br>- Fehlerbehandlung<br>- Debugging | - `debounceButton()`<br>- `handleError()` |

## 5.2 Programmatische Implementierung

### 5.2.1 Systeminitialisierung (setup())

```cpp
void setup() {
    // 1. Serielle Kommunikation
    Serial.begin(115200);
    Serial.println(F("=== SYSTEM START ==="));
    
    // 2. Pin-Initialisierung
    Serial.println(F("1. Initialisiere Pins"));
    PinConfig::initializePins();
    
    // 3. I2C-Start
    Serial.println(F("2. Starte I2C"));
    Wire.begin();
    
    // 4. I/O-Extender Setup
    Serial.println(F("3. Initialisiere Expander"));
    PinConfig::initializeExpanders();

    // 5. LED-Test
    Serial.println(F("4. Starte LED-Sequenz"));
    startupManager.startSequence();

    // 6. Grundzustand setzen
    Serial.println(F("5. Setze Grundzustand C"));
    stateManager.setState(SystemState::STATE_C);

    Serial.println(F("=== SYSTEM BEREIT ==="));
}
```

### 5.2.2 Hauptprogrammschleife (loop())

Die Hauptschleife arbeitet nach folgendem Ablaufdiagramm:

```
    ┌────────────────┐
    │  Start loop()  │◄─────────────────────────────────┐
    └───────┬────────┘                                  │
            │                                           │
            ▼                                           │
    ┌───────────────────┐                               │
    │ Neue Taste        │                               │
    │ gedrückt?         │                               │
    └───────┬───────────┘                               │
            │                                           │
       Ja ──┼── Nein                                    │
            │      │                                    │
            ▼      │                                    │
    ┌──────────────────┐                                │
    │ Zustand          │                                │
    │ aktualisieren    │                                │
    └────────┬─────────┘                                │
             │◄────────┘                                │
             ▼                                          │
    ┌──────────────────┐                                │
    │ Haltepunkte      │                                │
    │ prüfen           │                                │
    └────────┬─────────┘                                │
             ▼                                          │
    ┌──────────────────┐                                │
    │ Weichen updaten  │                                │
    └────────┬─────────┘                                │
             ▼                                          │
    ┌──────────────────┐                                │
    │ Debug Info       │                                │
    │ ausgeben         │────────────────────────────────┘
    └──────────────────┘
```

Implementierung:

```cpp
void loop() {
    // 1. Tastenabfrage und Zustandsaktualisierung
    SystemState newState = buttonHandler.handleButtons();
    if (newState != stateManager.getCurrentState()) {
        stateManager.setState(newState);
        delay(10);
    }

    // 2. Haltepunkt-Verarbeitung
    buttonHandler.handleHaltepunktButtons();

    // 3. Weichen-Update (Impulsdauer)
    weichensteuerung.update();

    // 4. Debug-Ausgabe
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;
        Serial.print(F("Aktueller State: "));
        Serial.println(stateManager.getStateName());
    }
}
```

### 5.2.3 Weichensteuerung

Die Weichensteuerung implementiert eine zeitgesteuerte Impulssteuerung:

```cpp
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            if (currentMillis - weichenStatus[i].startTime >= 1000) {
                uint8_t abzweigPin = 10 + i * 2;    // GP10, GP12, ..., GP22
                uint8_t geradeausPin = 11 + i * 2;  // GP11, GP13, ..., GP23
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;
                digitalWrite(pin, LOW);  // Relais deaktivieren
                weichenStatus[i].aktiv = false;
            }
        }
    }
}
```

### 5.2.4 I2C Kommunikation

Die I2C-Kommunikation mit den PCF8575 Port-Extendern erfolgt über definierte Funktionen:

```cpp
// Lesen vom I2C-Extender
uint16_t readExtender(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t l = Wire.read();
        uint8_t h = Wire.read();
        return (h << 8) | l;
    }
    return 0xEEEE; // Fehlerfall
}

// Schreiben an I2C-Extender
void writeExtender(uint8_t addr, uint16_t data) {
    Wire.beginTransmission(addr);
    Wire.write(lowByte(data));
    Wire.write(highByte(data));
    Wire.endTransmission();
    delay(2);
}
```

## 5.3 Besondere Implementierungsaspekte

### 5.3.1 Taster-Entprellung

Die Taster werden durch eine zeitbasierte Entprellungslogik stabilisiert:

```cpp
bool Utilities::debounceButton(
    bool currentState, 
    bool& lastState, 
    unsigned long& lastDebounceTime, 
    unsigned long debounceDelay
) {
    if (currentState != lastState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentState != lastState) {
            lastState = currentState;
            return true;
        }
    }
    return false;
}
```

### 5.3.2 LED-Steuerung

Die LED-Steuerung erfolgt nach dem Active-LOW Prinzip:

```cpp
void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name);
    if (!pin || !pin->isOutput) return;

    if (pin->deviceType == DeviceType::RP2040) {
        digitalWrite(pin->number, state ? LOW : HIGH);
    } else {
        uint16_t extState = readExtender(pin->extenderAddress);
        if (state) {
            extState &= ~(1 << (pin->number - 1));  // LED an
        } else {
            extState |= (1 << (pin->number - 1));   // LED aus
        }
        writeExtender(pin->extenderAddress, extState);
    }
}
```

## 5.4 Sicherheits- und Fehlerbehandlung

### 5.4.1 Implementierte Sicherheitsmechanismen

1. **Zustandsvalidierung**
   - Prüfung auf gültige Systemzustände
   - Automatische Rückkehr in sichere Zustände

2. **Hardwareschutz**
   - Zeitliche Begrenzung der Weichenimpulse
   - Überwachung der I2C-Kommunikation

3. **Fehlerbehandlung**
   ```cpp
   void Utilities::handleError(const char* errorMessage) {
       Serial.print(F("FEHLER: "));
       Serial.println(errorMessage);
       // System läuft weiter, nur Logging
   }
   ```

### 5.4.2 Debugging und Monitoring

- Serielle Debug-Ausgaben
- Statusüberwachung der I2C-Kommunikation
- LED-Statusanzeigen für Systemzustände


---

