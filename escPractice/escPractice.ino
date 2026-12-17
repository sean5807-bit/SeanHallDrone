#include <Servo.h>
Servo esc;

void setup() {
  Serial.begin(115200);
  esc.attach(9);                 // pin 9
  esc.writeMicroseconds(1000);   // zero throttle to arm
  delay(3000);
  Serial.println("Armed. Type 0-100.");
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length()) {
      int pct = constrain(line.toInt(), 0, 100);
      esc.writeMicroseconds(1000 + pct * 7);  // can change 7 later to 10 but right now be sage
      Serial.print("Throttle: "); Serial.println(pct);
    }
  }
}