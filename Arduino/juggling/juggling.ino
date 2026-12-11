#include <Servo.h>

Servo s;

// Pin setup
const int buttonPin = 2;
const int servoPin = 3;
const int solenoidPin =  7;
const int IRPin = 8;

// Variables
int buttonState = 0;
int IRState = 0;
int val = 0; // To be used for servo output

void setup() {
  pinMode(buttonPin, INPUT);
  s.attach(servoPin);
  pinMode(solenoidPin, OUTPUT);
  pinMode(IRPin, INPUT);
}

void loop() {
  // read the state of the pushbutton value:
  // buttonState = digitalRead(buttonPin);
  // Serial.print(buttonState);

  s.write(0);
  delay (1000);
  s.write(-180); 
  delay (1000);
  
  // check if the pushbutton is pressed. If it is, the buttonState is HIGH:
  // if (buttonState == HIGH) {
  //   // turn solenoid on:
  //   digitalWrite(solenoidPin, HIGH);
  // } else {
  //   // turn solenoid off:
  //   digitalWrite(solenoidPin, LOW);
  // }

  // IRState = digitalRead(IRPin);
  // Serial.print(IRState);

  // if (IRState == HIGH) {
  //   s.write(512);
  // } else {
  //   s.write(-512);
  // }
}