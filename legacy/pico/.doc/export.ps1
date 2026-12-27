# Setze den Pfad des PlatformIO-Projekts
$projectPath = "C:\Users\patri\OneDrive\Dokumente\Projekte\RP2040_Eisenbahn\"
$outputFile = "C:\Users\patri\OneDrive\Dokumente\Projekte\RP2040_Eisenbahn\.doc\RP2040_SRC.md"

# Lösche bestehende Ausgabedatei
if (Test-Path $outputFile) {
    Remove-Item $outputFile
}

function AppendFileContent {
    param (
        [string]$filePath,
        [string]$relPath
    )
    "# Datei: $relPath`n" | Out-File $outputFile -Append -Encoding utf8
    Get-Content $filePath | Out-File $outputFile -Append -Encoding utf8
    "`n`n" | Out-File $outputFile -Append -Encoding utf8
}

# Verarbeite Dateien
Get-ChildItem -Path "$projectPath\src", "$projectPath\include" -Recurse -File -Include *.cpp, *.h | ForEach-Object {
    $relPath = $_.FullName -replace [regex]::Escape($projectPath), ""
    AppendFileContent -filePath $_.FullName -relPath $relPath
}

# Füge platformio.ini hinzu
AppendFileContent -filePath "$projectPath\platformio.ini" -relPath "platformio.ini"

Write-Host "Export abgeschlossen: $outputFile"
