#include <Servo.h>
Servo myServo
const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;
long duration;
int distance;
int angle;
void setup() {
  Serial.begin(9600);
  myServo.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  // Calculate distance in cm
  distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  // Sweep from 0 to 80 degrees
  for(angle = 0; angle <= 80; angle += 5) {
    myServo.write(angle);
    delay(15);  // Allow servo to reach position
    distance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    delay(20);
  }

  // Sweep back from 80 to 0 degrees
  for(angle = 80; angle >= 0; angle -= 5) {
    myServo.write(angle);
    delay(15);
    distance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    delay(20);
  }
}