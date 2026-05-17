/**
 * @file main.cpp
 * @brief Steuerung der Onboard-LED auf dem ESP32-C3 mit TaskScheduler.
 *
 * @details
 * Dieses Programm nutzt die TaskScheduler-Bibliothek, um eine LED-Zustandsmaschine
 * zeitgesteuert auszuführen. Der Scheduler verwaltet einen einzelnen Task,
 * der alle 10 ms aufgerufen wird. Dadurch bleibt die Hauptschleife nicht blockiert
 * und andere Scheduler-Aufgaben können bei Bedarf einfach ergänzt werden.
 *
 * In `setup()` werden folgende Schritte ausgeführt:
 * - `runner.init()` initialisiert den Scheduler
 * - `runner.addTask(stateTask)` fügt den LED-Task hinzu
 * - `stateTask.enable()` aktiviert den Task
 *
 * In `loop()` wird `runner.execute()` aufgerufen, damit der Scheduler die Task-Ausführung
 * übernimmt.
 *
 * Der LED-Zyklus läuft in einem wiederholten Ablauf:
 * - 1 Sekunde dunkel
 * - 500 ms Fade-in
 * - 1 Sekunde hell
 * - 500 ms Fade-out
 *
 * @note Die LED ist am GPIO 8 angeschlossen und verwendet aktive LOW-Logik.
 */

#include <Arduino.h>
#include <TaskScheduler.h>

// Falls LED_BUILTIN nicht definiert ist, Fallback auf GPIO2
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

const int activePin = 8; /**< Onboard-LED am ESP32-C3: GPIO 8 */
Scheduler runner;
const int fadeSteps = 50;
const int fadeIntervalMs = 10;
int fadeStep = 0;
unsigned long stateTimer = 0;

/**
 * @brief Zustände der LED-Zustandsmaschine.
 */
enum LedState {
  STATE_DARK,
  STATE_FADE_ON,
  STATE_BRIGHT,
  STATE_FADE_OFF
};

LedState currentState = STATE_DARK;

void setLedBrightness(int brightness);
void ledStateTick();

Task stateTask(fadeIntervalMs, TASK_FOREVER, &ledStateTick);

/**
 * @brief Initialisiert die serielle Schnittstelle und den TaskScheduler.
 *
 * Die serielle Schnittstelle wird mit 115200 Baud gestartet. Anschließend wird
 * das LED-Pin als Ausgang konfiguriert, die Anfangshelligkeit gesetzt und die
 * Task-Objekte zum Scheduler hinzugefügt.
 */
void setup() {
  Serial.begin(115200);
  delay(2000); // Längere Verzögerung für ESP32-C3 serielle Initialisierung
  Serial.println("\n\nStarting...");
  Serial.print("LED_BUILTIN=");
  Serial.println(LED_BUILTIN);
  Serial.print("Using activePin=");
  Serial.println(activePin);
  Serial.flush();

  pinMode(activePin, OUTPUT);
  // Setup LEDC (ESP32 PWM): Kanal 0, 5 kHz, 8-bit Auflösung
  ledcSetup(0, 5000, 8);
  ledcAttachPin(activePin, 0);
  setLedBrightness(0); // LED aus (active LOW)

  runner.init();
  runner.addTask(stateTask);
  stateTask.enable();

  Serial.println("State: dark 1s");
  currentState = STATE_DARK;
  stateTimer = 0;
  fadeStep = 0;
}

/**
 * @brief Führt den TaskScheduler aus.
 */
void loop() {
  runner.execute();
}

/**
 * @brief Setzt die Helligkeit der Onboard-LED.
 *
 * @details
 * Diese Funktion steuert die Helligkeit der LED, die an `activePin` angeschlossen
 * ist. Die Hardware verwendet aktive LOW-Logik, d. h. ein niedriger Pin-Pegel
 * entspricht einer höheren LED-Helligkeit. Intern wird daher der übergebene
 * Helligkeitswert invertiert und als PWM-Duty an den LEDC-Kanal 0 geschrieben.
 *
 * Implementierungsdetails:
 * - Erwarteter Eingabebereich: 0..255 (8-bit). Werte außerhalb dieses Bereichs
 *   werden intern mit `constrain()` auf das zulässige Intervall begrenzt.
 * - Die Funktion nutzt den ESP32-LEDC-Treiber (`ledcWrite` auf Kanal 0). Der
 *   Kanal muss zuvor (in `setup()`) mit `ledcSetup()` initialisiert und der
 *   Pin mit `ledcAttachPin()` verbunden worden sein.
 * - Mapping: `brightness = 0` → LED aus (nach Inversion Duty=255),
 *   `brightness = 255` → LED voll an (nach Inversion Duty=0).
 *
 * @param[in] brightness Gewünschte Helligkeit im Bereich 0..255
 *                       (0 = aus, 255 = voll an). Werte außerhalb werden
 *                       automatisch auf 0..255 begrenzt.
 *
 * @pre `pinMode(activePin, OUTPUT)`, `ledcSetup(0, ...)` und
 *      `ledcAttachPin(activePin, 0)` müssen zuvor aufgerufen worden sein.
 * @post Die PWM-Duty am LEDC-Kanal 0 entspricht dem invertierten Helligkeitswert.
 *
 * @note
 * - Verwende diese Funktion nicht in zeitkritischen Interrupt-Routinen, da
 *   `ledcWrite()` intern SPIFFS/RTOS-Ressourcen benutzen kann; für ISR-sichere
 *   Anwendungen ist ein anderer Ansatz nötig.
 * - Falls eine andere PWM-Auflösung oder Frequenz benötigt wird, passe
 *   `ledcSetup()` in `setup()` entsprechend an.
 *
 * @see setup() — initialisiert LEDC-Kanal und Pin
 *
 * @example
 * // Volle Helligkeit
 * setLedBrightness(255);
 * // Halbe Helligkeit
 * setLedBrightness(128);
 */
void setLedBrightness(int brightness) {
  // Absichern des Wertebereichs und Umskalierung für aktive LOW-Logik
  brightness = constrain(brightness, 0, 255);
  uint8_t duty = 255 - brightness; // invertieren wegen active LOW
  ledcWrite(0, duty);
}

/**
 * @brief Tick-Funktion für die LED-Zustandsmaschine.
 *
 * Diese Funktion wird alle 10 ms aufgerufen und steuert dunkle, fade- und
 * helle Zustände.
 */
void ledStateTick() {
  switch (currentState) {
    case STATE_DARK:
      stateTimer += fadeIntervalMs;
      if (stateTimer >= 1000) {
        currentState = STATE_FADE_ON;
        stateTimer = 0;
        fadeStep = 0;
        Serial.println("State: fading on 500ms");
      }
      break;

    case STATE_FADE_ON: {
      int brightness = map(fadeStep, 0, fadeSteps - 1, 0, 255);
      setLedBrightness(brightness);
      fadeStep++;
        if (fadeStep >= fadeSteps) {
        currentState = STATE_BRIGHT;
        stateTimer = 0;
        setLedBrightness(255);
        Serial.println("State: bright 1s");
      }
      break;
    }

    case STATE_BRIGHT:
      stateTimer += fadeIntervalMs;
      if (stateTimer >= 1000) {
        currentState = STATE_FADE_OFF;
        stateTimer = 0;
        fadeStep = 0;
        Serial.println("State: fading off 500ms");
      }
      break;

    case STATE_FADE_OFF: {
      int brightness = map(fadeStep, 0, fadeSteps - 1, 255, 0);
      setLedBrightness(brightness);
      fadeStep++;
        if (fadeStep >= fadeSteps) {
        currentState = STATE_DARK;
        stateTimer = 0;
        setLedBrightness(0);
        Serial.println("State: dark 1s");
      }
      break;
    }
  }
}
