#include <Servo.h>

#define TRIG 2
#define ECHO 3
#define BUZZER 8
#define RED1 9
#define YELLOW1 10
#define GREEN1 11
#define RED2 12
#define YELLOW2 13
#define GREEN2 4

Servo gate1;
Servo gate2;

float getDistance() {
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 25000) / 58.3;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  digitalWrite(TRIG, LOW);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(RED1, OUTPUT);
  pinMode(YELLOW1, OUTPUT);
  pinMode(GREEN1, OUTPUT);
  pinMode(RED2, OUTPUT);
  pinMode(YELLOW2, OUTPUT);
  pinMode(GREEN2, OUTPUT);

  digitalWrite(YELLOW1, LOW);
  digitalWrite(YELLOW2, LOW);

  gate1.attach(5);
  gate2.attach(6);
}

void loop() {
  float distance = getDistance();
  Serial.println(distance);

  if (distance > 0 && distance <= 5) {
    digitalWrite(RED1, HIGH);
    digitalWrite(RED2, HIGH);
    digitalWrite(GREEN1, LOW);
    digitalWrite(GREEN2, LOW);
    digitalWrite(BUZZER, HIGH);
    gate1.write(0);
    gate2.write(90);
    delay(10000);
  } else {
    digitalWrite(RED1, LOW);
    digitalWrite(RED2, LOW);
    digitalWrite(GREEN1, HIGH);
    digitalWrite(GREEN2, HIGH);
    digitalWrite(BUZZER, LOW);
    gate1.write(90);
    gate2.write(0);
  }

  delay(60);
}
