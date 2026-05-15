/**
 * @file main.cpp
 * @brief Steuerung der Onboard-LED auf dem ESP32-C3 mit sanftem Fading.
 *
 * Dieses Programm schaltet die LED für 2 Sekunden aus, fährt sie in 500 ms
 * auf volle Helligkeit hoch, hält sie für 2 Sekunden an und fährt sie in 500 ms
 * wieder herunter.
 */

#include <Arduino.h>

// Falls LED_BUILTIN nicht definiert ist, Fallback auf GPIO2
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

const int activePin = 8; /**< Onboard-LED am ESP32-C3: GPIO 8 */

/**
 * @brief Initialisiert die serielle Schnittstelle und das LED-Pin.
 *
 * Die serielle Schnittstelle wird mit 115200 Baud gestartet. Anschließend wird
 * das LED-Pin als Ausgang konfiguriert und initial auf LOW gesetzt.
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

  // Nur das angegebene Onboard-LED-Pin setzen. Keine Flash-Pins berühren.
  pinMode(activePin, OUTPUT);
  digitalWrite(activePin, LOW);
}

/**
 * @brief Führt das Fading der LED von einer Helligkeit zur anderen durch.
 *
 * @param from Helligkeitswert beim Start (0..255)
 * @param to Helligkeitswert beim Ende (0..255)
 * @param duration_ms Gesamtdauer des Fades in Millisekunden
 */
void fadeLed(int from, int to, int duration_ms) {
  const int steps = 50;
  const int delay_ms = duration_ms / steps;

  for (int i = 0; i <= steps; i++) {
    int brightness = map(i, 0, steps, from, to);
    analogWrite(activePin, brightness);
    delay(delay_ms);
  }
}

/**
 * @brief Führt die LED-Zustandsmaschine aus.
 *
 * Die LED verbleibt 2 Sekunden dunkel, fährt dann in 500 ms hoch,
 * bleibt 2 Sekunden hell und fährt anschließend in 500 ms wieder herunter.
 */
void loop() {
  Serial.println("State: dark 2s");
  analogWrite(activePin, 0);
  delay(2000);
  
  Serial.println("State: fading on 500ms");
  fadeLed(0, 255, 500);
  
  Serial.println("State: bright 2s");
  analogWrite(activePin, 255);
  delay(2000);
  
  Serial.println("State: fading off 500ms");
  fadeLed(255, 0, 500);
}