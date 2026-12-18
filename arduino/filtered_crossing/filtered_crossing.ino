#include <Servo.h>

#define TRIG 2
#define ECHO 3
#define SERVO1 5
#define SERVO2 6
#define BUZZER 8
#define RED1 9
#define YELLOW1 10
#define GREEN1 11
#define RED2 12
#define YELLOW2 13
#define GREEN2 4

Servo gate1;
Servo gate2;
int counter = 0;
bool trainDetected = false;
unsigned long trainTime = 0;

float getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000);
  if (duration == 0) return 999;
  return duration / 58.3;
}

void trafficLights(bool red, bool yellow, bool green) {
  digitalWrite(RED1, red);
  digitalWrite(RED2, red);
  digitalWrite(YELLOW1, yellow);
  digitalWrite(YELLOW2, yellow);
  digitalWrite(GREEN1, green);
  digitalWrite(GREEN2, green);
}

void closeGates() {
  trafficLights(HIGH, LOW, LOW);
  gate1.write(0);
  gate2.write(90);
  digitalWrite(BUZZER, HIGH);
  Serial.println("TRAIN DETECTED - GATES CLOSED");
}

void openGates() {
  trafficLights(LOW, LOW, HIGH);
  gate1.write(90);
  gate2.write(0);
  digitalWrite(BUZZER, LOW);
  Serial.println("GATES OPEN");
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(RED1, OUTPUT);
  pinMode(YELLOW1, OUTPUT);
  pinMode(GREEN1, OUTPUT);
  pinMode(RED2, OUTPUT);
  pinMode(YELLOW2, OUTPUT);
  pinMode(GREEN2, OUTPUT);

  gate1.attach(SERVO1);
  gate2.attach(SERVO2);
  openGates();
}

void loop() {
  float distance = getDistance();

  if (!trainDetected) {
    if (distance <= 5) counter++;
    else counter = 0;

    if (counter >= 5) {
      trainDetected = true;
      trainTime = millis();
      closeGates();
    }
  }

  if (trainDetected && millis() - trainTime >= 10000 && distance > 5) {
    openGates();
    trainDetected = false;
    counter = 0;
    Serial.println("READY FOR NEXT TRAIN");
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Counter: ");
  Serial.print(counter);
  Serial.print(" | Train: ");
  Serial.println(trainDetected);

  delay(60);
}
