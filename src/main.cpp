/**
 * @file main.cpp
 * @brief Steuerung der Onboard-LED auf dem ESP32-C3 mit TaskScheduler.
 *
 * Dieses Programm nutzt die TaskScheduler-Bibliothek, um die LED zuverlässig
 * im Hintergrund zu wechseln: 2 Sekunden dunkel, 500 ms fade-in, 2 Sekunden
 * hell, 500 ms fade-out.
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
int fadeStep = 0;

void startFadeOn();
void fadeOnStep();
void startFadeOff();
void fadeOffStep();

Task darkTask(2000, TASK_ONCE, &startFadeOn);
Task fadeOnTask(10, 50, &fadeOnStep);
Task brightTask(2000, TASK_ONCE, &startFadeOff);
Task fadeOffTask(10, 50, &fadeOffStep);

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
  analogWrite(activePin, 0);

  runner.init();
  runner.addTask(darkTask);
  runner.addTask(fadeOnTask);
  runner.addTask(brightTask);
  runner.addTask(fadeOffTask);

  Serial.println("State: dark 2s");
  darkTask.enable();
}

/**
 * @brief Führt den TaskScheduler aus.
 */
void loop() {
  runner.execute();
}

/**
 * @brief Startet die Fade-in-Phase nach der dunklen Phase.
 */
void startFadeOn() {
  Serial.println("State: fading on 500ms");
  fadeStep = 0;
  fadeOnTask.enable();
}

/**
 * @brief Schrittweises Hochfahren der LED-Helligkeit.
 *
 * Diese Funktion wird alle 10 ms vom Scheduler aufgerufen.
 */
void fadeOnStep() {
  int brightness = map(fadeStep, 0, fadeSteps - 1, 0, 255);
  analogWrite(activePin, brightness);
  fadeStep++;

  if (fadeStep >= fadeSteps) {
    brightTask.enable();
  }
}

/**
 * @brief Startet die helle Phase nach dem Fade-in.
 */
void startFadeOff() {
  Serial.println("State: bright 2s");
  analogWrite(activePin, 255);
  fadeStep = 0;
  fadeOffTask.disable();
  fadeOffTask.enable();
}

/**
 * @brief Schrittweises Runterfahren der LED-Helligkeit.
 *
 * Diese Funktion wird alle 10 ms vom Scheduler aufgerufen.
 */
void fadeOffStep() {
  int brightness = map(fadeStep, 0, fadeSteps - 1, 255, 0);
  analogWrite(activePin, brightness);
  fadeStep++;

  if (fadeStep >= fadeSteps) {
    Serial.println("State: dark 2s");
    fadeOffTask.disable();
    darkTask.enable();
  }
}
