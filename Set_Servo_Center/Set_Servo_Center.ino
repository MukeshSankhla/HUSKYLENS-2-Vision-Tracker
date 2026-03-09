#include <ESP32Servo.h>

Servo tiltServo;
Servo panServo;

#define TILT_PIN 4
#define PAN_PIN  5

void setup() {
  Serial.begin(115200);

  // Attach servos
  tiltServo.attach(TILT_PIN);
  panServo.attach(PAN_PIN);

  // Move both servos to center (90°)
  tiltServo.write(90);
  panServo.write(90);

  Serial.println("Servos moved to center position (90 degrees)");
}

void loop() {
  // Nothing here — servos stay centered
}