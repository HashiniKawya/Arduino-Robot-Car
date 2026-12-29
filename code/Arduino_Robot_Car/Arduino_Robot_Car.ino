#include <Ultrasonic.h>
Ultrasonic u = Ultrasonic(3, 4); // Trig, Echo

#include <Servo.h>
Servo s = Servo();

// Motor A (Left)
int ENA = 11;
int IN1 = 10;
int IN2 = 9;

// Motor B (Right)
int ENB = 5;
int IN3 = 7;
int IN4 = 6;

// LED Pins (1 LED per pin)
int RED_LED   = 13; 
int GREEN_LED = 12; 
int BLUE_LED  = 8; 

// Non-blocking light pattern timer
unsigned long lastChange = 0;
int lightStep = 0;
const unsigned long stepDelay = 250; // Time per step in milliseconds (0.25 sec)

void updateLights() {
  if (millis() - lastChange >= stepDelay) {
    lastChange = millis();

    // Turn all LEDs OFF first
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BLUE_LED, LOW);

    if (lightStep == 0) {
      digitalWrite(RED_LED, HIGH);   //Red ON
    } else if (lightStep == 1) {
      digitalWrite(GREEN_LED, HIGH); //Green ON
    } else if (lightStep == 2) {
      digitalWrite(BLUE_LED, HIGH);  //Blue ON
    } else if (lightStep == 3) {
      digitalWrite(RED_LED, HIGH);   //All 3 ON
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(BLUE_LED, HIGH);
    }

    // Cycle back to 0 after step 3
    lightStep = (lightStep + 1) % 4;
  }
}

void setup() {
  s.attach(2); // Servo Pin

  // Motor A
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  analogWrite(ENA, 250);

  // Motor B
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  analogWrite(ENB, 250);

  // LED Setup
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Continuously run LED pattern
  updateLights();

  if (Serial.available() > 0) {
    int x = Serial.read();

    // Forward
    if (x == '1') {
      s.write(90);
      delay(300);

      int d = u.read();
      if (d > 20) {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
      } else {
        // Obstacle detected -> Stop
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      }
    }

    // Reverse
    else if (x == '2') {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
      delay(500);

      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }

    // Stop
    else if (x == '3') {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }

    // Turn Right
    else if (x == '4') {
      s.write(45);
      delay(300);

      int d = u.read();
      if (d > 20) {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        delay(500);

        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      }
      s.write(90);
    }

    // Turn Left
    else if (x == '5') {
      s.write(135);
      delay(300);
      
      int d = u.read();
      if (d > 20) {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        delay(500);

        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      }
      s.write(90);
    }
  }
}
