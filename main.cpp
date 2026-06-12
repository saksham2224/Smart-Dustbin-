#include <Servo.h>

Servo lidServo;

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lidServo.attach(servoPin);
  lidServo.write(0);   // Lid closed

  Serial.begin(9600);
}

void loop() {
  // Ultrasonic sensor trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Echo read
  duration = pulseIn(echoPin, HIGH);

  // Distance in cm
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // If hand/object comes near
  if (distance > 0 && distance <= 20) {
    lidServo.write(90);   // Open lid
    delay(3000);          // Wait 3 seconds
    lidServo.write(0);    // Close lid
    delay(1000);
  }

  delay(200);
}
