// Motors (PWM)
const int FL_DC_pin1 = 2; // First pin - ON/OFF
const int FL_DC_pin2 = 3; // Second pin - Direction
const int RL_DC_pin1 = 4;
const int RL_DC_pin2 = 7;
const int ENAFL_pin = 5; // ENA/B pin - Speed
const int ENBRL_pin = 6;
const int RR_DC_pin1 = 8;
const int RR_DC_pin2 = 11;
const int FR_DC_pin1 = 12;
const int FR_DC_pin2 = 13;
const int ENARR_pin = 9;
const int ENBFR_pin = 10;

// Motors (Digital)
// const int plow = 22;
const int planter = 50;

// Sensors (Analog)
int front_trig = A7;
int front_echo = A6;
// int left_trig = A3;
// int left_echo = A4;
// int right_trig = A5;
// int right_echo = A6;


// Motor & sensor setup
void setup() {
  // Sensors
  pinMode(front_trig, INPUT);
  pinMode(front_echo, INPUT);
  // pinMode(left_trig, INPUT);
  // pinMode(left_echo, INPUT);
  // pinMode(right_trig, INPUT);
  // pinMode(right_echo, INPUT);

  // Motors
  pinMode(FL_DC_pin1, OUTPUT);
  pinMode(FL_DC_pin2, OUTPUT);
  pinMode(FR_DC_pin1, OUTPUT);
  pinMode(FR_DC_pin2, OUTPUT);
  pinMode(RL_DC_pin1, OUTPUT);
  pinMode(RL_DC_pin2, OUTPUT);
  pinMode(RR_DC_pin1, OUTPUT);
  pinMode(RR_DC_pin2, OUTPUT);
  // pinMode(plow, OUTPUT);
  pinMode(planter, OUTPUT);
  Serial.begin(9600);
}


// Main loop
float prev; // Used for storing last sens value
void loop() {
  
  // Generate 10-ms pulse and measure duration per sensor
  digitalWrite(front_trig, HIGH);
  delay(1000);
  digitalWrite(front_trig, LOW);

  // digitalWrite(left_trig, HIGH);
  // delayMicroseconds(10);
  // digitalWrite(left_trig, LOW);

  // digitalWrite(right_trig, HIGH);
  // delayMicroseconds(10);
  // digitalWrite(right_trig, LOW);


  // Measure duration and calculate distance (cm) per sensor
  float duration_front = pulseIn(front_echo, HIGH);
  float dist_front = 0.017 * duration_front;
  prev = dist_front;

  // float duration_left = pulseIn(left_echo, HIGH);
  // float dist_left_cm = 0.017 * duration_left;

  // float duration_right = pulseIn(right_echo, HIGH);
  // float dist_right_cm = 0.017 * duration_right;


  // print the value to Serial Monitor
  Serial.print("distance from front sensor: ");
  Serial.println(dist_front);
  // Serial.println();
  // Serial.print("distance from left sensor (cm): ");
  // Serial.print(dist_left_cm);
  // Serial.println();
  // Serial.print("distance from right sensor (cm): ");
  // Serial.print(dist_right_cm);
  // Serial.println();

  // Direction System
  // if(dist_front_cm < 20){ // Turn in place when too close
  //   stop();
  //   right();
  //   forward();
  //   stop();
  //   right();
  // }else{ // Move forward, plant and plow!
  //   forward();
  //   plowing();
  //   planting();
  // }

  // if(dist_left_cm < 10){
  //   move(255, 100, 255, 75); // Make it slight
  //   delay(500);
  // }else if(dist_right_cm < 10){
  //   move(100, 255, 75, 255); // Make it slight
  //   delay(500);
  // }

  // Test

  // if(prev >= 25 && dist_front >= 25){
  //   forward();
  //   planting();
  // }else{
  //   stop();
  // }
  forward();
  // planting();
  delay(1000);
}


// Helper function (moves one motor)
void move(int pin1, int pin2, int pin_speed, int speed) {
  if(speed == 0){ // Enable or disable motor based on speed
    digitalWrite(pin1, LOW);
  }else{
    digitalWrite(pin1, HIGH);
  }
  digitalWrite(pin2, LOW); // Turns other pin off
  digitalWrite(pin_speed, HIGH); // Applies speed
  // analogWrite(pin_speed, speed);
  delay(600);
}

// Main functions (control all motors)
void stop() {
  move(FL_DC_pin1, FL_DC_pin2, ENAFL_pin, 0);
  move(FR_DC_pin2, FR_DC_pin1, ENBRL_pin, 0);
  move(RL_DC_pin1, RL_DC_pin2, ENARR_pin, 0);
  move(RR_DC_pin2, RR_DC_pin1, ENBFR_pin, 0);
  delay(1000);
}

void forward(){
  move(FL_DC_pin1, FL_DC_pin2, ENAFL_pin, 25);
  move(FR_DC_pin2, FR_DC_pin1, ENBRL_pin, 25);
  move(RL_DC_pin1, RL_DC_pin2, ENARR_pin, 25);
  move(RR_DC_pin2, RR_DC_pin1, ENBFR_pin, 25);
  delay(1500);
}

// void right(){
//   move(FL_DC_pin1, FL_DC_pin2, ENAF_pin, 255);
//   move(FR_DC_pin2, FR_DC_pin1, ENBF_pin, 255);
//   move(RL_DC_pin1, RL_DC_pin2, ENAR_pin, 255);
//   move(RR_DC_pin2, RR_DC_pin1, ENBR_pin, 255);
//   delay(1000);
// }



// void plowing() {
//   digitalWrite(plow, HIGH);
//   delay(1500);
//   analogWrite(plow, LOW);
//   delay(1500);
// }


void planting() {
  digitalWrite(planter, HIGH);
  delay(1500);
  digitalWrite(planter, LOW);
  delay(1500);
}