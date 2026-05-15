# ESP32-C3 LED Fading Example

Dieses Projekt steuert die Onboard-LED eines ESP32-C3 mit PlatformIO und Arduino.
Der Code wurde auf die `TaskScheduler`-Bibliothek umgebaut und nutzt eine Zustandsmaschine:

- 2 Sekunden dunkel gehalten
- 500 ms langsam hochgefahren
- 2 Sekunden hell gehalten
- 500 ms langsam heruntergefahren

## Dateien

- `src/main.cpp` - Programmcode für das LED-Fading mit TaskScheduler und serielle Statusausgaben
- `platformio.ini` - PlatformIO-Projektkonfiguration für das `esp32-c3-devkitc-02` Board
- `.gitignore` - Ausgeschlossene Dateien für das Git-Repository

## Build & Upload

Im Projektverzeichnis:

```powershell
pio run
pio run -t upload
```

## Serieller Monitor

```powershell
pio device monitor -b 115200
```

## Git

Das Projekt ist als Git-Repository initialisiert. Änderungen können mit folgenden Befehlen erfasst werden:

```powershell
git add .
git commit -m "Beschreibe hier deine Änderungen"
```

## Hinweise

- Nutze das Board `esp32-c3-devkitc-02` oder ein kompatibles ESP32-C3-Board.
- Die Onboard-LED ist im aktuellen Projekt auf GPIO 8 konfiguriert.
- Der serielle Monitor ist auf `115200` Baud eingestellt.
- Bei Problemen mit dem seriellen Monitor prüfe den COM-Port mit `pio device list`.

## Bedienung

1. Verbinde das ESP32-C3-DevKit mit dem PC.
2. Baue das Projekt mit `pio run`.
3. Lade die Firmware mit `pio run -t upload` hoch.
4. Öffne den seriellen Monitor mit `pio device monitor -b 115200`.
5. Beobachte die LED und die Statusmeldungen auf der Konsole.

## Projektstruktur

- `src/main.cpp` - Hauptprogramm mit LED-Fading und seriellen Ausgaben
- `platformio.ini` - Board- und Framework-Konfiguration für PlatformIO
- `.gitignore` - Ausgeschlossene Dateien für das Git-Repository
- `README.md` - Projektbeschreibung und Nutzungshinweise

## Anpassungen

- Ändere die PIN-Nummer in `src/main.cpp`, wenn deine LED an einem anderen GPIO angeschlossen ist.
- Passe die Werte `fadeSteps`, `fadeIntervalMs` und den `stateTimer` in `src/main.cpp` an, um Dauer und Übergangszeit des Fades zu verändern.
- Für andere Baudraten kannst du `Serial.begin(115200)` in `src/main.cpp` und `pio device monitor -b 115200` im Monitor-Befehl ändern.
