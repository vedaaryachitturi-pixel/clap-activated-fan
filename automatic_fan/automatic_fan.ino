#include <Servo.h>

Servo servo1;
Servo servo2;

const int soundSensorPin = A0;
const int threshold = 500;   // Adjust this after testing
bool fanState = false;

void setup() {
  Serial.begin(9600);        // Debugging
  servo1.attach(9);
  servo2.attach(10);
  pinMode(soundSensorPin, INPUT);
}

void loop() {
  int sensorValue = analogRead(soundSensorPin);
  Serial.println(sensorValue);   // See sensor values in Serial Monitor

  if (sensorValue > threshold) {
    delay(300);                  // Debounce
    fanState = !fanState;        // Toggle state

    if (fanState) {
      Serial.println("Fan ON → Servos at 90°");
      servo1.write(90);          // Adjust angles to press ON
      servo2.write(90);
    } else {
      Serial.println("Fan OFF → Servos at 0°");
      servo1.write(0);           // Adjust angles to press OFF
      servo2.write(0);
    }
  }
}
