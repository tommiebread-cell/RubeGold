/*
 * Simple Arduino Rube Goldberg Machine
 * ------------------------------------
 * A Rube Goldberg machine is a chain reaction: each step triggers the next.
 * This sketch runs a 5-step chain where every stage uses the previous
 * stage's "event" to start the next one.
 *
 * The chain:
 *   1. Press the start button            -> kicks off the machine
 *   2. LED blinks (the "spark")          -> visual countdown
 *   3. Servo swings an arm               -> knocks a marble onto a ramp
 *   4. Marble rolls past an IR sensor    -> sensor sees it pass
 *   5. Buzzer beeps (the grand finale)   -> machine resets
 *
 * Everything is written for a beginner: common parts, one file, lots of
 * comments. See README.md for the wiring diagram and parts list.
 */

#include <Servo.h>

// ---- Pin assignments ----
const int BUTTON_PIN = 2;   // push button to start the machine
const int LED_PIN    = 9;   // LED (the "spark")
const int SERVO_PIN  = 6;   // servo that knocks the marble
const int IR_PIN     = 4;   // IR sensor that detects the rolling marble
const int BUZZER_PIN = 8;   // buzzer for the finale

// ---- Tuning values (change these to taste) ----
const int SERVO_REST   = 20;    // servo resting angle (arm up)
const int SERVO_KNOCK  = 120;   // servo "knock" angle (arm down)
const int BLINK_COUNT  = 3;     // how many times the LED blinks
const int BLINK_MS     = 250;   // blink on/off time in milliseconds
const unsigned long IR_TIMEOUT_MS = 5000; // give up waiting for marble after 5s

Servo armServo;

void setup() {
  Serial.begin(9600);

  pinMode(BUTTON_PIN, INPUT_PULLUP); // button connects pin to GND when pressed
  pinMode(LED_PIN, OUTPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  armServo.attach(SERVO_PIN);
  armServo.write(SERVO_REST);

  Serial.println("Rube Goldberg machine ready. Press the button to start!");
}

void loop() {
  // Step 1: wait for the start button.
  // With INPUT_PULLUP the pin reads LOW when the button is pressed.
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50);                       // simple debounce
    if (digitalRead(BUTTON_PIN) == LOW) {
      runMachine();
    }
  }
}

// Runs the full chain reaction once.
void runMachine() {
  Serial.println("--- Machine started! ---");

  sparkLED();      // Step 2
  knockMarble();   // Step 3
  waitForMarble(); // Step 4
  finale();        // Step 5

  Serial.println("--- Done! Press the button to run it again. ---");
}

// Step 2: blink the LED a few times like a fuse burning down.
void sparkLED() {
  Serial.println("Step 2: spark!");
  for (int i = 0; i < BLINK_COUNT; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(BLINK_MS);
    digitalWrite(LED_PIN, LOW);
    delay(BLINK_MS);
  }
}

// Step 3: swing the servo arm to knock the marble onto the ramp.
void knockMarble() {
  Serial.println("Step 3: knock the marble!");
  armServo.write(SERVO_KNOCK);
  delay(500);
  armServo.write(SERVO_REST);
}

// Step 4: wait until the IR sensor sees the marble roll past.
// Most IR obstacle sensors read LOW when something is in front of them.
void waitForMarble() {
  Serial.println("Step 4: waiting for the marble to roll past...");
  unsigned long start = millis();
  while (digitalRead(IR_PIN) == HIGH) {
    if (millis() - start > IR_TIMEOUT_MS) {
      Serial.println("  (timed out - did the marble make it?)");
      return;
    }
  }
  Serial.println("  Marble detected!");
}

// Step 5: the grand finale - beep the buzzer a few times.
void finale() {
  Serial.println("Step 5: finale!");
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 1000); // 1 kHz beep
    delay(150);
    noTone(BUZZER_PIN);
    delay(100);
  }
}
