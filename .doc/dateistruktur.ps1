# Setze den Pfad des PlatformIO-Projekts
$projectPath = "C:\Users\patri\OneDrive\Dokumente\Projekte\Eisenbahn-Steuerung\RP2040_Eisenbahn_Steuerung"
$outputFile = "C:\Users\patri\OneDrive\Dokumente\Projekte\Eisenbahn-Steuerung\Doc\Logik_Komplett\dateistruktur.md"

# Lösche bestehende Ausgabedatei, falls vorhanden
if (Test-Path $outputFile) {
    Remove-Item $outputFile
}

# Funktion zum Schreiben der Verzeichnisstruktur in Baumstruktur
function Write-DirectoryTree {
    param (
        [string]$path,         # Der Verzeichnispfad
        [string]$relativeRoot, # Der relative Root-Pfad
        [int]$indentLevel = 0  # Die Einrückungsebene
    )

    # Hole alle Elemente im aktuellen Verzeichnis und sortiere nach Typ und Name
    $items = Get-ChildItem -Path $path | Sort-Object -Property PSIsContainer, Name

    foreach ($item in $items) {
        # Erzeuge Einrückung basierend auf der Tiefe
        $indent = "|   " * $indentLevel
        if ($item.PSIsContainer) {
            # Schreibe den Verzeichnisnamen in Baumstruktur
            "$indent|-- $($item.Name)" | Out-File $outputFile -Append -Encoding utf8
            # Rekursiver Aufruf für Unterverzeichnisse
            Write-DirectoryTree -path $item.FullName -relativeRoot $relativeRoot -indentLevel ($indentLevel + 1)
        }
        else {
            # Schreibe den Dateinamen in Baumstruktur
            "$indent|-- $($item.Name)" | Out-File $outputFile -Append -Encoding utf8
        }
    }
}

# Schreibe eine Überschrift in die Ausgabedatei
"eisenbahnsteuerung/" | Out-File $outputFile -Encoding utf8

# Verarbeite die 'src' und 'include' Verzeichnisse
foreach ($dir in @("include", "src")) {
    $dirPath = Join-Path $projectPath $dir
    if (Test-Path $dirPath) {
        # Schreibe den Verzeichnisnamen als Abschnitt
        "|-- $dir/" | Out-File $outputFile -Append -Encoding utf8
        # Schreibe die Struktur des aktuellen Verzeichnisses
        Write-DirectoryTree -path $dirPath -relativeRoot $projectPath -indentLevel 1
    }
}

# Füge 'platformio.ini' als eigenständige Datei hinzu
"\-- platformio.ini" | Out-File $outputFile -Append -Encoding utf8

Write-Host "Export abgeschlossen: $outputFile"
