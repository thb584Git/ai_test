/**
 * @file main.cpp
 * @brief Steuerung der Onboard-LED auf dem ESP32-C3 mit TaskScheduler.
 *
 * Dieses Programm nutzt die TaskScheduler-Bibliothek, um eine LED-Zustandsmaschine
 * auszuführen. Die LED läuft in einem wiederholten Zyklus:
 * 2 Sekunden dunkel, 500 ms Fade-in, 2 Sekunden hell, 500 ms Fade-out.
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
  setLedBrightness(0); // LED aus (active LOW)

  runner.init();
  runner.addTask(stateTask);
  stateTask.enable();

  Serial.println("State: dark 2s");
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
 * @brief Setzt die LED-Helligkeit für aktive LOW-Logik.
 *
 * @param brightness Helligkeit 0..255 (0 = aus, 255 = voll an)
 */
void setLedBrightness(int brightness) {
  analogWrite(activePin, 255 - brightness);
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
      if (stateTimer >= 2000) {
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
        Serial.println("State: bright 2s");
      }
      break;
    }

    case STATE_BRIGHT:
      stateTimer += fadeIntervalMs;
      if (stateTimer >= 2000) {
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
        Serial.println("State: dark 2s");
      }
      break;
    }
  }
}
