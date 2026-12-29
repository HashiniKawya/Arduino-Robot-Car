# Arduino Robot Car 🤖🚗

## Overview
This project is an Arduino-based robot car developed using Arduino IDE and various electronic components.
The robot car uses an ultrasonic sensor to measure distances and detect nearby obstacles. A servo motor adjusts the sensor's direction, while a motor driver controls the two DC motors for vehicle movement.
The car is controlled wirelessly through an HC-06 Bluetooth module using a custom controller created with the Bluetooth Electronics mobile application.
The project also includes an LED lighting system with a repeating sequence of different colours.

## Features
- Bluetooth-based mobile control using the HC-06 module.
- Forward, reverse, left, right and stop commands.
- Ultrasonic distance measurement for obstacle detection.
- Servo motor control to adjust the ultrasonic sensor's direction.
- Dual DC motor control using the L298N motor driver.
- Three-LED lighting system with a repeating lighting pattern.
- Serial communication between the control system and Arduino.

## Technologies Used
- Arduino IDE
- Arduino Programming Language (C++)
- Bluetooth Electronics Mobile Application
- Embedded Systems

## Hardware Components
- Arduino UNO R3
- Robot car chassis
- DC motors
- Robot car wheels
- Universal caster wheel
- HC-SR04 ultrasonic sensor
- SG90 9G servo motor
- L298N dual H-bridge motor driver module
- HC-06 Bluetooth module
- Breadboard
- Red, green and blue LEDs
- Batteries and dual battery case
- Power switch
- Jumper wires
- Nuts and screws

## Mobile Control Interface
The robot car is controlled using a custom controller configured within the Bluetooth Electronics mobile application.
The application communicates with the Arduino through the HC-06 Bluetooth module. Different buttons send commands to control the robot car's movements.

![Bluetooth Mobile Controller](images/bluetooth-controller.jpeg)

## Movement Controls
The mobile controller provides the following commands:

| Command | Action |
|---|---|
| 1 | Forward |
| 2 | Reverse |
| 3 | Stop |
| 4 | Turn Right |
| 5 | Turn Left |

## Working Process

### 1. Bluetooth Communication
The HC-06 Bluetooth module receives commands from the Bluetooth Electronics application on the mobile phone and passes them to the Arduino through serial communication.

### 2. Motor Control
The Arduino processes the received commands and controls the two DC motors through the L298N motor driver.
The motor directions are controlled to perform forward, reverse, left-turn, right-turn and stop operations.

### 3. Ultrasonic Obstacle Detection
The HC-SR04 ultrasonic sensor measures the distance to nearby obstacles.
The SG90 servo motor changes the sensor's direction depending on the movement command.
The program uses a 20 cm distance threshold when checking whether forward or turning movements should proceed. If an obstacle is detected within this threshold, the corresponding movement is prevented.

### 4. LED Lighting System
Three LEDs (red, green and blue) display a repeating lighting sequence.

The sequence consists of:
- Red LED ON
- Green LED ON
- Blue LED ON
- All three LEDs ON

Each lighting step lasts 250 milliseconds before moving to the next step.

## Project Photographs

### Arduino Robot Car
![Arduino Robot Car](images/robot-car.jpeg)

## Robot Car Demonstration
[Watch the Robot Car Video](video/robot-car-demo.mp4)

## Author
**Hashini Kawya**

Developed as a practical project to explore Arduino programming, embedded systems, Bluetooth communication, sensor integration, motor control and basic robotics.

© Hashini Kawya. All rights reserved.
