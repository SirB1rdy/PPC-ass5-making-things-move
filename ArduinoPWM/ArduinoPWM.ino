#include <Servo.h>

/* ------------------------------------------
pins:
A0 = analog input pullup for the LDRs
9 = digital PMW output for the servo
------------------------------------------ */

Servo s;
int target = 90;  // angle should be clamped from 0 to 180
int current = target;

void setup() {
  // put your setup code here, to run once:
  pinMode(A0, INPUT);
  s.attach(9);                // no need to set pinmode bc its going to the servo
  // Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  target = map(analogRead(A0), 0, 1023, 0, 180);  // from analog to 0-180m, update the target
  current = s.read();
  current += max(-1, min(1, target - current)); // update current
  s.write(current);
  // Serial.println(angle);
  delay(10);
}
