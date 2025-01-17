# Änderungsliste für die Technische Dokumentation der Eisenbahnsteuerung

Diese Änderungsliste dokumentiert alle vorgenommenen Anpassungen und Verbesserungen an der bestehenden technischen Dokumentation der Eisenbahnsteuerung. Jede Änderung wird ausführlich beschrieben und begründet, um die Nachvollziehbarkeit und Transparenz zu gewährleisten.

## 1. Korrektur der LED-Ansteuerungslogik

**Änderung:**
- **Abschnitt:** 4.2.2 PCF8575 I2C Port-Extender
- **Beschreibung:** Die LED-Ansteuerungslogik wurde von "aktiv HIGH" auf "aktiv LOW" geändert, um der Sink-Current-Charakteristik des PCF8575 I/O-Extenders zu entsprechen.
- **Begründung:** Der PCF8575 unterstützt ausschließlich Sink-Current, was bedeutet, dass die LEDs nur durch Herunterziehen der Ports auf LOW aktiviert werden können. Eine "aktiv HIGH"-Logik würde zu Inkonsistenzen und Fehlfunktionen führen.

**Details:**
```diff
- Alle LEDs werden aktiv HIGH geschaltet.
+ Alle LEDs werden aktiv LOW geschaltet, um mit der Sink-Current-Logik des PCF8575 kompatibel zu sein.
```

## 2. Anpassung der Pin-Belegung und Dokumentation

**Änderung:**
- **Abschnitt:** 4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert
- **Beschreibung:** Korrektur der Pin-Belegung für die I/O-Extender und des RP2040 Mikrocontrollers, um die tatsächliche Anzahl der genutzten Pins widerzuspiegeln.
- **Begründung:** In der ursprünglichen Dokumentation gab es Unstimmigkeiten zwischen der Validierungstabelle und der tatsächlichen Pin-Belegung, insbesondere hinsichtlich der ungenutzten RP2040 Pins GP26-GP29.

**Details:**
```diff
- Mehrere GPIO-Pins des RP2040 (GP26-GP29) sind als ungenutzt markiert.
+ Die ungenutzten RP2040 Pins GP26-GP29 sind nun als Reserven gekennzeichnet und ihre Funktionen werden klar definiert.
```

## 3. Ergänzung der Spannungsversorgung und Berechnungen

**Änderung:**
- **Abschnitt:** 4.3.2 Berechnung der Vorwiderstände
- **Beschreibung:** Hinzufügen detaillierter Berechnungen für die Vorwiderstände der LEDs unter Berücksichtigung der unterschiedlichen Versorgungsspannungen.
- **Begründung:** Die ursprüngliche Dokumentation fehlte eine präzise Berechnung der Vorwiderstände, was zu potenziellen Problemen bei der LED-Helligkeit und -Sicherheit führen könnte.

**Details:**
```markdown
### 4.3.2 Berechnung der Vorwiderstände

Die Vorwiderstände für die LEDs wurden gemäß der unterschiedlichen Versorgungsspannungen berechnet, um eine konstante Helligkeit und Sicherheit zu gewährleisten.

**Formel:**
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
```

## 4. Klarstellung zur Konsole

**Änderung:**
- **Abschnitt:** 4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert und 4.4.2 Besonderheiten der Implementierung
- **Beschreibung:** Die Konsole ist von der Software komplett unabhängig und nicht über I2C mit dem RP2040 verbunden. Die Implementierung mit dem RP2040 muss davon ausgehen, dass der effektive Zustand der Konsole nicht bekannt ist.
- **Begründung:** Ursprünglich fehlten klare Spezifikationen zur Unabhängigkeit der Konsole, was zu Missverständnissen in der Systemintegration führen könnte.

**Details:**
```markdown
### 4.1.4 Ein- und Ausgänge (Taster, LEDs) – Konsolen gesteuert

Die Konsole ist **von der Software komplett unabhängig** und nicht über I2C mit dem RP2040 verbunden. Daher werden alle Konsolen-bezogenen Eingänge und Ausgänge separat gehandhabt und sind nicht Teil der I/O-Erweiterung durch die PCF8575 Extender.

**Anmerkung:**
- Die Konsolen-LEDs und Taster werden ausschließlich von der Konsole selbst gesteuert.
- Der RP2040 hat keinen Zugriff auf den effektiven Zustand der Konsole und muss daher immer davon ausgehen, dass dieser unbekannt ist.
- In der Umsetzung mit dem RP2040 sind die Konsolen-Komponenten als externe, unabhängige Systeme zu betrachten.

### 4.4.2 Besonderheiten der Implementierung

#### Konsole

Die Konsole operiert **vollständig unabhängig** vom RP2040 und den I/O-Extendern. Es besteht keine I2C-Verbindung zwischen der Konsole und dem RP2040. Somit kann die Software auf dem RP2040 den Zustand der Konsolen-Komponenten nicht überwachen oder beeinflussen.

**Schlüsselpunkte:**
- **Unabhängigkeit:** Die Konsole funktioniert autonom ohne Interaktion mit dem RP2040.
- **Status unbekannt:** Der RP2040 kennt den aktuellen Zustand der Konsolen-LEDs und Taster nicht und muss in der Logik entsprechend agieren.
- **Kommunikation:** Es gibt keine bidirektionale Kommunikation über I2C zwischen der Konsole und dem RP2040.

```

## 5. Dokumentation der Relais-Entstörmaßnahmen

**Änderung:**
- **Abschnitt:** 4.3 Anpassung der Dokumentation
- **Beschreibung:** Ergänzung von Informationen zu den Entstörmaßnahmen für die Relais.
- **Begründung:** In der ursprünglichen Dokumentation fehlten Angaben zu Entstörmaßnahmen, die jedoch essenziell für die zuverlässige Funktion der Relais sind.

**Details:**
```markdown
### Relais-Entstörmaßnahmen

Um die Zuverlässigkeit und Langlebigkeit der Relais zu gewährleisten, wurden folgende Entstörmaßnahmen implementiert:

1. **Freilaufdioden:** Parallel zu den Relais-Spulen installiert, um induktive Spannungsspitzen beim Abschalten zu absorbieren.
2. **Übergangsfilter:** Bestehend aus Kondensatoren und Widerständen, um elektromagnetische Störungen (EMI) zu minimieren.
3. **Entkopplungskondensatoren:** Nahe den Relais-Pins angebracht, um schnelle Spannungsschwankungen zu puffern.
```

## 6. Ergänzung der Firmware-Update-Vorgehensweise

**Änderung:**
- **Abschnitt:** 4.3 Anpassung der Dokumentation
- **Beschreibung:** Hinzufügen einer detaillierten Vorgehensweise für Firmware-Updates im eingebauten Zustand.
- **Begründung:** Die ursprüngliche Dokumentation enthielt keine Informationen zur Aktualisierung der Firmware, was zukünftige Wartungsarbeiten erschweren könnte.

**Details:**
```markdown
### Firmware-Update

Die Firmware der Eisenbahnsteuerung kann im eingebauten Zustand wie folgt aktualisiert werden:

1. **Verbindung herstellen:**
   - Schließen Sie ein USB-Kabel an den integrierten USB-Port des RP2040 an.
   - Verbinden Sie das andere Ende mit einem Computer.

2. **Bootloader aktivieren:**
   - Halten Sie die **Boot-Taste** gedrückt und setzen Sie den RP2040 in den Bootloader-Modus, indem Sie ihn neu starten.

3. **Firmware hochladen:**
   - Ziehen Sie die Firmware-Datei (.uf2) per Drag & Drop in das erscheinende Laufwerk auf Ihrem Computer.
   - Der RP2040 startet automatisch mit der neuen Firmware.

4. **Verifizierung:**
   - Überprüfen Sie die Funktionalität der Steuerung nach dem Update.
   - Stellen Sie sicher, dass alle Relais und LEDs korrekt arbeiten.

**Hinweis:** Stellen Sie sicher, dass die Stromversorgung während des Updates stabil ist, um Schäden am Mikrocontroller zu vermeiden.
```

## 7. Beseitigung von Redundanzen und Präzisierung der Dokumentation

**Änderung:**
- **Abschnitt:** Allgemein in der gesamten Dokumentation
- **Beschreibung:** Entfernung von redundanten Abschnitten und Präzisierung von bestehenden Informationen zur Verbesserung der Lesbarkeit und Verständlichkeit.
- **Begründung:** Redundanzen erschweren das Verständnis und die Wartung der Dokumentation. Eine präzisere Darstellung fördert die Effizienz und Klarheit.

**Details:**
```diff
- Abschnitt 4.2 Hardware-Umsetzung wurde zweimal aufgeführt.
+ Abschnitt 4.2 Hardware-Umsetzung wurde konsolidiert und Duplikate entfernt.
```

---
