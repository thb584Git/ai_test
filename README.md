# ESP32-C3 LED Fading Example

Dieses Projekt steuert die Onboard-LED eines ESP32-C3 mit PlatformIO und dem Arduino-Framework.
Der Code verwendet die `TaskScheduler`-Bibliothek und eine einfache Zustandsmaschine.

LED-Zyklus (aktualisiert):
- 1 Sekunde dunkel
- 500 ms Fade-In (linear über `fadeSteps` Schritte)
- 1 Sekunde hell
- 500 ms Fade-Out

## TaskScheduler – Kooperativer Multitasking-Scheduler

Die `TaskScheduler`-Bibliothek ist ein nicht-blockierender Echtzeit-Scheduler für Arduino,
der mehrere Tasks kooperativ ausführt, ohne die Hauptschleife zu blockieren.

### Konzept und Nutzung in diesem Projekt

- **Task-Definition**: Ein `Task`-Objekt mit 10 ms Intervall (`Task stateTask(10, TASK_FOREVER, &ledStateTick)`)
  führt die Zustandsmaschinen-Funktion `ledStateTick()` periodisch auf.
- **Initialisierung**: In `setup()`:
  - `runner.init()` startet den Scheduler
  - `runner.addTask(stateTask)` registriert den LED-Task
  - `stateTask.enable()` aktiviert die periodische Ausführung
- **Ausführung**: In `loop()` ruft `runner.execute()` auf, was den Scheduler einen Zyklus durchlaufen lässt.
  Der Scheduler prüft alle registrierten Tasks und führt diejenigen aus, deren Intervall abgelaufen ist.

### Vorteile gegenüber blockierenden Delays

- **Keine blockierenden Aufrufe**: Statt `delay(10)` kann der ESP32 in der gleichen Zeit andere Aufgaben erledigen.
- **Einfache Erweiterbarkeit**: Weitere Tasks können einfach mit `runner.addTask()` hinzugefügt werden,
  ohne die Ablauflogik zu verändern.
- **Präzise Timing**: Der 10 ms-Takt der LED-Zustandsmaschine wird mit hoher Genauigkeit eingehalten.

## Dateien

- `src/main.cpp` - Programmcode für das LED-Fading mit TaskScheduler und serielle Statusausgaben
- `platformio.ini` - PlatformIO-Projektkonfiguration für das `esp32-c3-devkitc-02` Board
- `.gitignore` - Ausgeschlossene Dateien für das Git-Repository
Additional notes:
- `src/main.cpp` uses ESP32 LEDC PWM (channel 0) for reliable PWM output instead of `analogWrite()`.
- The project assumes the onboard LED is wired with active LOW logic; the code inverts the brightness values.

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

Weitere Hinweise:
- Die PWM wird über die ESP32-LEDC-API betrieben (`ledcSetup`, `ledcAttachPin`, `ledcWrite`).
- In `src/main.cpp` sind die aktuellen Defaultwerte gesetzt: `fadeSteps = 50`, `fadeIntervalMs = 10`.
- Falls deine Hardware eine aktive HIGH-LED verwendet, invertiere den Duty-Code oder verwende einen geeigneten GPIO.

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
 
Änderungsprotokoll:
- Timings für dunkel/hell wurden von 2s auf 1s reduziert (Stand: Mai 2026).
- PWM-Ansteuerung auf ESP32-LEDC umgestellt für stabilere PWM-Ausgabe.
