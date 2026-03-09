#include <Wire.h>
#include "DFRobot_HuskylensV2.h"
#include <ESP32Servo.h>

HuskylensV2 huskylens;

// Servo objects
Servo tiltServo;
Servo panServo;

// Servo pins
#define TILT_PIN 4
#define PAN_PIN  5

// Camera resolution (HuskyLens default)
#define FRAME_WIDTH  320
#define FRAME_HEIGHT 240

// Current servo angles
int panAngle = 90;
int tiltAngle = 90;

// Tuning (adjust if movement too fast/slow)
float panGain  = 0.05;  
float tiltGain = 0.05;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Attach servos
  tiltServo.attach(TILT_PIN);
  panServo.attach(PAN_PIN);

  // Center servos initially
  tiltServo.write(tiltAngle);
  panServo.write(panAngle);

  while (!huskylens.begin(Wire)) {
    Serial.println("HuskyLens Begin failed!");
    delay(100);
  }

  huskylens.switchAlgorithm(ALGORITHM_FACE_RECOGNITION);
  delay(2000);
}

void loop() {

  if (huskylens.getResult(ALGORITHM_ANY)) {

    while (huskylens.available(ALGORITHM_ANY)) {

      Result *result =
          static_cast<Result *>(huskylens.popCachedResult(ALGORITHM_ANY));

      int x = result->xCenter;
      int y = result->yCenter;

      Serial.print("Face Center: ");
      Serial.print(x);
      Serial.print(", ");
      Serial.println(y);

      // Calculate error from center
      int errorX = x - FRAME_WIDTH / 2;
      int errorY = y - FRAME_HEIGHT / 2;

      // Adjust angles
      panAngle  -= errorX * panGain;
      tiltAngle += errorY * tiltGain;

      // Constrain angles
      panAngle  = constrain(panAngle, 0, 180);
      tiltAngle = constrain(tiltAngle, 0, 180);

      // Move servos
      panServo.write(panAngle);
      tiltServo.write(tiltAngle);
    }
  }

  delay(20);
}