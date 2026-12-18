# Smart Railway Crossing

An Arduino Uno railway crossing prototype using one ultrasonic sensor, two servo-controlled gates, traffic lights, and a buzzer.

## Project media

![Railway crossing prototype](media/railway-crossing.webp)

[Watch the project demonstration video](media/railway-crossing-demo.mp4)

## Features

- HC-SR04 train detection.
- Two servo-controlled crossing barriers.
- Two red/green traffic-light sets.
- Warning buzzer.
- Filtered and simple Arduino sketches.

## Pin configuration

| Component | Arduino pin |
|---|---:|
| Ultrasonic TRIG | D2 |
| Ultrasonic ECHO | D3 |
| Servo 1 | D5 |
| Servo 2 | D6 |
| Buzzer | D8 |
| Red light 1 | D9 |
| Yellow light 1 | D10 |
| Green light 1 | D11 |
| Red light 2 | D12 |
| Yellow light 2 | D13 |
| Green light 2 | D4 |

## Sketches

- [Filtered version](arduino/filtered_crossing/filtered_crossing.ino): confirms the train after five consecutive readings at 5 cm or less and keeps the crossing closed for at least 10 seconds.
- [Simple version](arduino/simple_crossing/simple_crossing.ino): smaller demonstration version using a direct distance check and 10-second delay.

## Hardware notes

Use an external regulated 5V supply for the servos when needed and connect its ground to Arduino GND. Open Serial Monitor at 115200 baud. Adjust the 5 cm threshold and servo angles to match the model.

This is an educational model railway prototype, not a real railway safety system.
