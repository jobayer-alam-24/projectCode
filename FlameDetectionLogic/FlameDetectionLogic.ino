#include <Servo.h>

Servo myservo;

// Flame sensor analog pins
const int flamePins[5] = { A0, A1, A2, A3, A4 };

// Servo angles corresponding to each sensor
const int servoAngles[5] = { 0, 45, 90, 135, 180 };

// Number of samples to average for stability
const int samples = 5;

// Hysteresis to prevent small servo jitter
const int hysteresis = 10;

// Minimum difference to consider a sensor as detecting fire
const int relativeThreshold = 100; // adjust if needed

// Current servo position
int currentServoAngle = 90;

void setup() {
  Serial.begin(9600);
  myservo.attach(9);
  myservo.write(currentServoAngle); // center servo initially
}

void loop() {
  int flameValues[5];
  int sum = 0;

  // Read and average sensors
  for (int i = 0; i < 5; i++) {
    int s = 0;
    for (int j = 0; j < samples; j++) {
      s += analogRead(flamePins[i]);
      delay(5); // small delay between samples
    }
    flameValues[i] = s / samples;
    sum += flameValues[i];
  }

  // Find the sensor with the minimum value (strongest flame)
  int minValue = flameValues[0];
  int flameIndex = 0;
  for (int i = 1; i < 5; i++) {
    if (flameValues[i] < minValue) {
      minValue = flameValues[i];
      flameIndex = i;
    }
  }

  // Calculate average of all sensors
  int avgValue = sum / 5;

  // Fire detected only if minValue is significantly lower than average
  bool fireDetected = (avgValue - minValue > relativeThreshold);

  if (fireDetected) {
    int targetAngle = servoAngles[flameIndex];

    // Move servo only if the change is significant
    if (abs(currentServoAngle - targetAngle) > hysteresis) {
      myservo.write(targetAngle);
      currentServoAngle = targetAngle;
      Serial.print("Flame detected at sensor ");
      Serial.print(flameIndex + 1);
      Serial.print(" | Servo moved to ");
      Serial.println(targetAngle);
    }
  } else {
    // No flame → center servo only if needed
    if (abs(currentServoAngle - 90) > hysteresis) {
      myservo.write(90);
      currentServoAngle = 90;
      Serial.println("No flame detected | Servo centered");
    }
  }

  // Debug: print sensor values
  Serial.print("Sensors: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(flameValues[i]);
    if (i < 4) Serial.print(", ");
  }
  Serial.println();

  delay(200);
}
