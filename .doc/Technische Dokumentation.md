# Eisenbahnsteuerung 
## Technische Dokumentation

### Dokumentinformation

| Information  | Details                                   |
|-------------|-------------------------------------------|
| Projekt     | Eisenbahnsteuerung                        |
| Version     | 6.1                                       |
| Status      | Software-Dokumentation in Bearbeitung     |
| Datum       | 17. Januar 2025                           |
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
  - [4. Hardware-Umsetzung](#4-hardware-umsetzung)
    - [4.2 Hardware-Umsetzung](#42-hardware-umsetzung)
      - [4.2.1 RP2040 Mikrocontroller](#421-rp2040-mikrocontroller)
      - [4.2.2 PCF8575 I2C Port-Extender](#422-pcf8575-i2c-port-extender)
      - [RP2040](#rp2040)
    - [4.2.4 Pin-Belegung I/O-Extender](#424-pin-belegung-io-extender)
      - [Extender 1 (Adresse 0x20) - Input Haltepunkte "grün"](#extender-1-adresse-0x20---input-haltepunkte-grün)
      - [Extender 2 (Adresse 0x21) - Input Haltepunkte "rot"](#extender-2-adresse-0x21---input-haltepunkte-rot)
      - [Extender 3 (Adresse 0x22) - Output](#extender-3-adresse-0x22---output)
    - [Legende und wichtige Hinweise](#legende-und-wichtige-hinweise)
    - [Pin-Verteilung und Validierung](#pin-verteilung-und-validierung)
  - [4. Hardware](#4-hardware-1)
    - [4.1 Ein- und Ausgänge](#41-ein--und-ausgänge-1)
    - [4.1.1 Systemübersicht](#411-systemübersicht-1)
    - [4.1.2 Eingänge (Taster) – RP2040 gesteuert](#412-eingänge-taster--rp2040-gesteuert-1)
    - [4.1.3 Ausgänge (Relais und LEDs) – RP2040 und I/O-Extender gesteuert](#413-ausgänge-relais-und-leds--rp2040-und-io-extender-gesteuert-1)
      - [4.1.3.1 Relais – RP2040 gesteuert](#4131-relais--rp2040-gesteuert-1)
      - [4.1.3.2 LEDs – I/O-Extender gesteuert](#4132-leds--io-extender-gesteuert-1)
    - [4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert](#414-ein--und-ausgänge-taster-leds--konsolen-gesteuert-1)
  - [4.2 Hardware-Umsetzung](#42-hardware-umsetzung-1)
    - [4.2.1 RP2040 Mikrocontroller](#421-rp2040-mikrocontroller-1)
    - [4.2.2 PCF8575 I2C Port-Extender](#422-pcf8575-i2c-port-extender-1)
      - [RP2040](#rp2040-1)
    - [4.2.4 Pin-Belegung I/O-Extender](#424-pin-belegung-io-extender-1)
      - [Extender 1 (Adresse 0x20) - Input Haltepunkte "grün"](#extender-1-adresse-0x20---input-haltepunkte-grün-1)
      - [Extender 2 (Adresse 0x21) - Input Haltepunkte "rot"](#extender-2-adresse-0x21---input-haltepunkte-rot-1)
      - [Extender 3 (Adresse 0x22) - Output](#extender-3-adresse-0x22---output-1)
    - [Legende und wichtige Hinweise](#legende-und-wichtige-hinweise-1)
    - [Pin-Verteilung und Validierung](#pin-verteilung-und-validierung-1)
  - [4.3 Anpassung der Dokumentation](#43-anpassung-der-dokumentation)
    - [4.3.1 Hinweise zur Sink Current Logik des PCF8575](#431-hinweise-zur-sink-current-logik-des-pcf8575)
    - [4.3.2 Berechnung der Vorwiderstände](#432-berechnung-der-vorwiderstände)
  - [4.4 Elektronische Verbindungsprinzipien](#44-elektronische-verbindungsprinzipien)
    - [4.4.1 Grundprinzipien der Verdrahtung](#441-grundprinzipien-der-verdrahtung)
      - [LED-Anschlussprinzip](#led-anschlussprinzip)
      - [Taster-Anschlussprinzip](#taster-anschlussprinzip)
    - [4.4.2 Besonderheiten der Implementierung](#442-besonderheiten-der-implementierung)
      - [Konsole](#konsole)
      - [Spannungsebenen](#spannungsebenen)
      - [Steuerungslogik](#steuerungslogik)
    - [4.4.3 I2C-Busprinzip](#443-i2c-busprinzip)
  - [5. Aktueller Softwarestand: Eisenbahnsteuerung](#5-aktueller-softwarestand-eisenbahnsteuerung)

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

```mermaid
stateDiagram-v2
    [*] --> StateC
    
    state "C (Grundzustand)" as StateC 
    state "D (D-Zustand)" as StateD
    state "Fahrstrassen" as Routes {
        D1
        D2
        D3
        D4
    }
    
    note right of StateD
        W1,W3,W5,W7: Abzweig (П)
        W2,W4,W6: Gerade (П)
    end note

    note right of Routes
        Spezifische 
        Weichenpositionen
        gemäss Matrix
    end note
    
    StateC --> StateD: D-Taste
    StateD --> StateC: C-Taste
    StateC --> Routes: D1-D4 Taste
    Routes --> StateC: C-Taste
```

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

**Tabelle: Weichenzustand mit Fahrtrichtung und Eingängen**

<div style="font-size: 7pt;">

| Fahrtrichtung   | Eingang (Taster) | W1 ↑  | W1 →  | W2 ↑  | W2 →  | W3 ↑  | W3 →  | W4 ↑  | W4 →  | W5 ↑  | W5 →  | W6 ↑  | W6 →  | W7 ↑  | W7 →  |
|-----------------|------------------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|
| **Grundzustand**    | **T_C**         | Ø     | П     | Ø     | П     | Ø     | П     | Ø     | П     | Ø     | П     | П     | Ø     | Ø     | П     |
| **Betriebszustand** | **T_D**         | П     | Ø     | Ø     | П     | Ø     | П     | П     | Ø     | Ø     | П     | П     | Ø     | Ø     | П     |
| **↻**               | **T_D1**        | П     | Ø     | Ø     | П     | Ø     | П     | П     | Ø     | Ø     | П     | П     | Ø     | Ø     | П     |
| **↺**               | **T_D2**        | П     | Ø     | П     | Ø     | Ø     | П     | П     | Ø     | Ø     | П     | П     | Ø     | Ø     | П     |
| **↻**               | **T_D3**        | П     | Ø     | Ø     | П     | Ø     | П     | П     | Ø     | Ø     | П     | Ø     | П     | Ø     | П     |
| **↺**               | **T_D4**        | П     | Ø     | Ø     | П     | Ø     | П     | П     | Ø     | Ø     | П     | Ø     | П     | П     | Ø     |
| **Ausgang**         |                  | R_W1↑ | R_W1→ | R_W2↑ | R_W2→ | R_W3↑ | R_W3→ | R_W4↑ | R_W4→ | R_W5↑ | R_W5→ | R_W6↑ | R_W6→ | R_W7↑ | R_W7→ |

</div>

**Legende:**
- **↑, →:** Abzweig- bzw. Geradeausposition der Weiche.
- **П (Impuls):** Relais wird kurzzeitig aktiviert (ca. 1 Sekunde).
- **Ø:** Relais inaktiv.
- **R_Wx↑, R_Wx→:** Relais-Ausgang für die Weichensteuerung (durch RP2040 gesteuert).

**Hinweis zu den Weichen-LEDs:**

Die LEDs zur Anzeige der Weichenstellung (L_W1↑, L_W1→, L_W2↑, L_W2→, ..., L_W7↑, L_W7→) werden **nicht** vom RP2040, sondern von der **separaten Schaltkonsole** gesteuert. Die LEDs leuchten dauerhaft und zeigen die aktuelle Position der jeweiligen Weiche an (Abzweig oder Geradeaus).

---

### 3.4 Haltepunkt-Steuerung
Die Haltepunkt-Steuerung koordiniert elf Haltestellensignale (T1–T11) und deren zugehörige Schienenunterbrecher. Dargestellt in zwei Matrizen:

**Matrix 1: Grundzustände und Betriebszustand (C, D, D1-D4)**  
Diese Matrix zeigt die LED-Zustände der Haltepunkte in den Grundzuständen und im Betriebszustand. Die Fahrstrassen D1-D4 haben keinen Einfluss auf die Haltepunkte.

<div style="font-size: 8pt;">

| Betriebszustand\ Ausgang | L\_1A | L\_1B | L\_2A | L\_2B | L\_3A | L\_3B | L\_4A | L\_4B | L\_5A | L\_5B | L\_6A | L\_6B | L\_7A | L\_7B | L\_8A | L\_8B | L\_9A | L\_9B | L\_10A | L\_10B | L\_11A | L\_11B |
| :----------------------- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- | :----- | :----- | :----- | :----- |
| **C (Grundzustand)**     | I     | Ø     | Ø     | I     | Ø     | I     | Ø     | I     | Ø     | I     | I     | Ø     | I     | Ø     | Ø     | I     | Ø     | I     | Ø      | I      | I      | Ø      |
| **D (Betriebszustand)**  | Ø     | I     | I     | Ø     | Ø     | I     | Ø     | I     | Ø     | I     | I     | Ø     | Ø     | I     | Ø     | I     | Ø     | I     | Ø      | I      | I      | Ø      |
| **D1-D4 (irrelevant)**   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---   | ---    | ---    | ---    | ---    |

</div>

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

| Ausgang           | Beschreibung                                 | Funktion                                      | Anzahl | Steuerung durch RP2040 | Spannung (V)             |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|-------------------------|---------------------------|
| **R_W1↑ - R_W7↑** | Relais Weiche 1–7 ↑                          | Schaltet die Weiche in die Abzweigposition.   | 7      | Impuls (1s LOW)         | 3.3                       |
| **R_W1→ - R_W7→** | Relais Weiche 1–7 →                          | Schaltet die Weiche in die Geradeausposition. | 7      | Impuls (1s LOW)         | 3.3                       |
| **RL1**           | Hauptrelais für Fahrspannungsumschaltung     | Steuert die primäre Stromversorgung.          | 1      | Dauerzustand (LOW)      | 3.3                       |
| **RL2**           | Hauptrelais für Richtungsumschaltung         | Wechselt die Fahrtrichtung.                   | 1      | Dauerzustand (LOW)      | 3.3                       |
| **Gesamt**        |                                              |                                               | **16** |                         |                           |

#### 4.1.3.2 LEDs – I/O-Extender gesteuert

**LED-Beschaltung:**
```
PCF8575 Pin ---- LED ---- Vorwiderstand ---- VCC
```
Die LEDs leuchten bei einem **LOW**-Signal (aktiv) und sind bei einem **HIGH**-Signal aus.

| Ausgang           | Beschreibung                                 | Funktion                                      | Anzahl | Steuerung durch I/O-Extender  | Spannung (V)                 |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|--------------------------------|-------------------------------|
| **L_C**           | LED Grundzustand                             | Signalisiert den Grundzustand.                | 1      | Output LOW aktiviert LED       | 3.3                           |
| **L_D**           | LED Betriebszustand                          | Signalisiert den Betriebszustand.             | 1      | Output LOW aktiviert LED       | 3.3                           |
| **L_D1 - L_D4**   | LEDs für Fahrstrassen D1–D4                  | Anzeigen der aktivierten Fahrstrasse.         | 4      | Output LOW aktiviert LED       | 3.3                           |
| **L_1A - L_11A**  | LEDs Haltepunkte 1–11 Grün                   | Zeigen Durchfahrt an.                         | 11     | Output LOW aktiviert LED       | 3.3 (intern), Konsole 15V¹    |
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

---

## 4. Hardware-Umsetzung

### 4.2 Hardware-Umsetzung

#### 4.2.1 RP2040 Mikrocontroller

Der Raspberry Pi Pico (RP2040) dient als zentraler Mikrocontroller und bietet:
- 26 programmierbare GPIO-Pins
- Hardware I2C für die Kommunikation mit den Port-Extendern
- 3.3V Betriebsspannung
- Integriertes USB für Programmierung und Debugging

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

#### RP2040

| Pin | Board-Label | GPIO   | Funktion | Beschreibung                     | Signal-Typ                 |
| --- | ----------- | ------ | -------- | -------------------------------- | -------------------------- |
| 1   | GP0         | GP0    | T_BASE   | Taster Grundzustand              | Input (Pull-up 10kΩ)       |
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
| 12  | GP10        | GP10   | R_W1↑    | Relais Weiche 1 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 13  | GP11        | GP11   | R_W1→    | Relais Weiche 1 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 14  | GP12        | GP12   | R_W2↑    | Relais Weiche 2 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 15  | GND         | -      | GND      | Masse                            | Masse                      |
| 16  | GP13        | GP13   | R_W2→    | Relais Weiche 2 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 17  | GP14        | GP14   | R_W3↑    | Relais Weiche 3 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 18  | GP15        | GP15   | R_W3→    | Relais Weiche 3 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 19  | GP16        | GP16   | R_W4↑    | Relais Weiche 4 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 20  | GP17        | GP17   | R_W4→    | Relais Weiche 4 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 21  | GP18        | GP18   | R_W5↑    | Relais Weiche 5 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 22  | GP19        | GP19   | R_W5→    | Relais Weiche 5 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 23  | GP20        | GP20   | R_W6↑    | Relais Weiche 6 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 24  | GP21        | GP21   | R_W6→    | Relais Weiche 6 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 25  | GP22        | GP22   | R_W7↑    | Relais Weiche 7 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 26  | GP23        | GP23   | R_W7→    | Relais Weiche 7 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 27  | GP24        | GP24   | L_C      | LED Grundzustand                 | Output (LOW)                    |
| 28  | GP25        | GP25   | L_D      | LED Betriebszustand              | Output (LOW)                    |
| 29  | AG          | -      | AGND     | Analoge Masse                    | Masse                            |
| 30  | AO          | GP26   | -        | -                                | -                          |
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
- **Output**: Ausgang, aktiv LOW (LED/Relais gegen VCC)
- **I2C**: Bidirektionale Kommunikation mit Open-Drain-Konfiguration (GP4/GP5)
- **Power**: Spannungsversorgung und Referenzen
- **Ground**: Systemerdung

**Besonderheiten:**
1. Die betriebsrelevanten Taster (T_BASE, T_OP, T_D1-T_D4) sind direkt am RP2040 angeschlossen
2. Alle LEDs sind aktiv LOW geschaltet
3. Die Relais werden mit 1000ms-Impulsen (LOW) angesteuert
4. Freie Pins sind als Reserven für zukünftige Erweiterungen vorgesehen

### Pin-Verteilung und Validierung

| Kategorie    | Anzahl | RP2040 | Ext1 (0x20) | Ext2 (0x21) | Ext3 (0x22) | Status |
|--------------|--------|--------|-------------|-------------|-------------|--------|
| **Eingänge** | 28     | 6      | 11          | 11          | 0           | ✅      |
| **Ausgänge** | 33     | 18     | 0           | 0           | 15          | ✅      |
| **Gesamt**   | 61     | 24     | 11          | 11          | 15          | ✅      |

---

## 4. Hardware

### 4.1 Ein- und Ausgänge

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

| Ausgang           | Beschreibung                                 | Funktion                                      | Anzahl | Steuerung durch RP2040 | Spannung (V)             |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|-------------------------|---------------------------|
| **R_W1↑ - R_W7↑** | Relais Weiche 1–7 ↑                          | Schaltet die Weiche in die Abzweigposition.   | 7      | Impuls (1s LOW)         | 3.3                       |
| **R_W1→ - R_W7→** | Relais Weiche 1–7 →                          | Schaltet die Weiche in die Geradeausposition. | 7      | Impuls (1s LOW)         | 3.3                       |
| **RL1**           | Hauptrelais für Fahrspannungsumschaltung     | Steuert die primäre Stromversorgung.          | 1      | Dauerzustand (LOW)      | 3.3                       |
| **RL2**           | Hauptrelais für Richtungsumschaltung         | Wechselt die Fahrtrichtung.                   | 1      | Dauerzustand (LOW)      | 3.3                       |
| **Gesamt**        |                                              |                                               | **16** |                         |                           |

#### 4.1.3.2 LEDs – I/O-Extender gesteuert

**LED-Beschaltung:**
```
PCF8575 Pin ---- LED ---- Vorwiderstand ---- VCC
```
Die LEDs leuchten bei einem **LOW**-Signal (aktiv) und sind bei einem **HIGH**-Signal aus.

| Ausgang           | Beschreibung                                 | Funktion                                      | Anzahl | Steuerung durch I/O-Extender  | Spannung (V)                 |
|-------------------|----------------------------------------------|-----------------------------------------------|--------|--------------------------------|-------------------------------|
| **L_C**           | LED Grundzustand                             | Signalisiert den Grundzustand.                | 1      | Output LOW aktiviert LED       | 3.3                           |
| **L_D**           | LED Betriebszustand                          | Signalisiert den Betriebszustand.             | 1      | Output LOW aktiviert LED       | 3.3                           |
| **L_D1 - L_D4**   | LEDs für Fahrstrassen D1–D4                  | Anzeigen der aktivierten Fahrstrasse.         | 4      | Output LOW aktiviert LED       | 3.3                           |
| **L_1A - L_11A**  | LEDs Haltepunkte 1–11 Grün                   | Zeigen Durchfahrt an.                         | 11     | Output LOW aktiviert LED       | 3.3 (intern), Konsole 15V¹    |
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

---

## 4.2 Hardware-Umsetzung

### 4.2.1 RP2040 Mikrocontroller

Der Raspberry Pi Pico (RP2040) dient als zentraler Mikrocontroller und bietet:
- 26 programmierbare GPIO-Pins
- Hardware I2C für die Kommunikation mit den Port-Extendern
- 3.3V Betriebsspannung
- Integriertes USB für Programmierung und Debugging

### 4.2.2 PCF8575 I2C Port-Extender

Drei PCF8575 I2C Port-Extender erweitern die verfügbaren I/O-Pins:
- 16-Bit bidirektionale I/O-Ports
- I2C-Schnittstelle (400 kHz)
- Integrierte Pull-up Widerstände
- Interrupt-Funktion (nicht verwendet)

**Adressen:**
- Extender 1: 0x20
- Extender 2: 0x21
- Extender 3: 0x22

#### RP2040

| Pin | Board-Label | GPIO   | Funktion | Beschreibung                     | Signal-Typ                 |
| --- | ----------- | ------ | -------- | -------------------------------- | -------------------------- |
| 1   | GP0         | GP0    | T_BASE   | Taster Grundzustand              | Input (Pull-up 10kΩ)       |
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
| 12  | GP10        | GP10   | R_W1↑    | Relais Weiche 1 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 13  | GP11        | GP11   | R_W1→    | Relais Weiche 1 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 14  | GP12        | GP12   | R_W2↑    | Relais Weiche 2 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 15  | GND         | -      | GND      | Masse                            | Masse                      |
| 16  | GP13        | GP13   | R_W2→    | Relais Weiche 2 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 17  | GP14        | GP14   | R_W3↑    | Relais Weiche 3 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 18  | GP15        | GP15   | R_W3→    | Relais Weiche 3 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 19  | GP16        | GP16   | R_W4↑    | Relais Weiche 4 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 20  | GP17        | GP17   | R_W4→    | Relais Weiche 4 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 21  | GP18        | GP18   | R_W5↑    | Relais Weiche 5 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 22  | GP19        | GP19   | R_W5→    | Relais Weiche 5 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 23  | GP20        | GP20   | R_W6↑    | Relais Weiche 6 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 24  | GP21        | GP21   | R_W6→    | Relais Weiche 6 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 25  | GP22        | GP22   | R_W7↑    | Relais Weiche 7 Abzweig          | Output (Impuls ca. 1000ms, LOW) |
| 26  | GP23        | GP23   | R_W7→    | Relais Weiche 7 Geradeaus        | Output (Impuls ca. 1000ms, LOW) |
| 27  | GP24        | GP24   | L_C      | LED Grundzustand                 | Output (LOW)                    |
| 28  | GP25        | GP25   | L_D      | LED Betriebszustand              | Output (LOW)                    |
| 29  | AG          | -      | AGND     | Analoge Masse                    | Masse                            |
| 30  | AO          | GP26   | -        | -                                | -                          |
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
- **Output**: Ausgang, aktiv LOW (LED/Relais gegen VCC)
- **I2C**: Bidirektionale Kommunikation mit Open-Drain-Konfiguration (GP4/GP5)
- **Power**: Spannungsversorgung und Referenzen
- **Ground**: Systemerdung

**Besonderheiten:**
1. Die betriebsrelevanten Taster (T_BASE, T_OP, T_D1-T_D4) sind direkt am RP2040 angeschlossen
2. Alle LEDs sind aktiv LOW geschaltet
3. Die Relais werden mit 1000ms-Impulsen (LOW) angesteuert
4. Freie Pins sind als Reserven für zukünftige Erweiterungen vorgesehen

### Pin-Verteilung und Validierung

| Kategorie    | Anzahl | RP2040 | Ext1 (0x20) | Ext2 (0x21) | Ext3 (0x22) | Status |
|--------------|--------|--------|-------------|-------------|-------------|--------|
| **Eingänge** | 28     | 6      | 11          | 11          | 0           | ✅      |
| **Ausgänge** | 33     | 18     | 0           | 0           | 15          | ✅      |
| **Gesamt**   | 61     | 24     | 11          | 11          | 15          | ✅      |

---

## 4.3 Anpassung der Dokumentation

### 4.3.1 Hinweise zur Sink Current Logik des PCF8575

Der PCF8575 unterstützt ausschließlich **Sink Current**, was bedeutet, dass die angeschlossenen LEDs nur durch das Herunterziehen der Ports auf **LOW** aktiviert werden können. Dies erfordert eine Anpassung der Steuerlogik sowohl in der Hardware-Beschaltung als auch in der Software.

### 4.3.2 Berechnung der Vorwiderstände

Die Vorwiderstände für die LEDs werden wie folgt berechnet:

```plaintext
R = (VCC - VF) / IF
```

- **VF:** LED-Durchlassspannung (typisch 2V)
- **IF:** Gewünschter Strom (typisch 10–20mA)

**Beispiel:**
Bei 3.3V und 10mA:
```plaintext
R = (3.3V - 2V) / 0.01A ≈ 130Ω (empfohlen: 150Ω)
```

Bei 15V und 10mA:
```plaintext
R = (15V - 2V) / 0.01A = 1300Ω (empfohlen: 1.3kΩ)
```

---

## 4.4 Elektronische Verbindungsprinzipien

### 4.4.1 Grundprinzipien der Verdrahtung

Das System basiert auf zwei fundamentalen Schaltungsprinzipien:
1. Active-LOW Ausgänge für LEDs
2. Pull-up Eingänge für Taster

#### LED-Anschlussprinzip

Die LEDs werden nach dem Active-LOW Prinzip angeschlossen. Dies bedeutet:
- Die LED-Anode (+) wird über einen Vorwiderstand mit der Versorgungsspannung verbunden
- Die LED-Kathode (-) wird mit dem Steuerpin verbunden
- Beim Setzen des Pins auf LOW leuchtet die LED
- Beim Setzen des Pins auf HIGH erlischt die LED

Diese Konfiguration bietet mehrere Vorteile:
- Geringer Stromverbrauch im Ruhezustand
- Einfache Treiberlogik
- Robustheit gegen Störungen

#### Taster-Anschlussprinzip

Die Taster arbeiten nach dem Pull-up Prinzip:
- Ein Kontakt des Tasters wird mit Masse (GND) verbunden
- Der andere Kontakt geht an den Steuerpin
- Der Steuerpin wird intern als Pull-up konfiguriert
- Beim Drücken des Tasters wird der Pin auf LOW gezogen
- Im Ruhezustand hält der Pull-up den Pin auf HIGH

Vorteile dieser Konfiguration:
- Keine externen Widerstände nötig
- Störungssicher durch definierten Ruhezustand
- Geringer Stromverbrauch

### 4.4.2 Besonderheiten der Implementierung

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

### 4.4.3 I2C-Busprinzip

Das I2C-Bussystem verbindet den RP2040 mit den Port-Extendern:
- Gemeinsame Datenleitungen (SDA und SCL) für alle Teilnehmer
- Jeder Extender hat eine eindeutige I2C-Adresse
- Pull-up Widerstände nur einmal pro Busleitung erforderlich

---

## 5. Aktueller Softwarestand: Eisenbahnsteuerung

*Hier wird der aktuelle Stand der Softwareentwicklung beschrieben. (In Bearbeitung)*

---
