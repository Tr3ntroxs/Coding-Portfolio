// Define the pins for LEDs
const int ledPin1 = 7; // Right launching mechanism 1
const int ledPin2 = 2; // Left launching mechanism 2

// Define the time intervals (in milliseconds) between throws of opposite hands
const unsigned long interval = 841;

unsigned long previousTime = 0;
int ledState1 = HIGH;
int ledState2 = HIGH;
int throwing = 1;

void setup() {
  // Set the LED pins as output
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
}

void loop() {
  // Get the current time
  unsigned long currentTime = millis();
  digitalWrite(ledPin1, HIGH);
  digitalWrite(ledPin2, HIGH);

  // if (currentTime - previousTime >= interval) {
  //   previousTime = currentTime;

    // Toggle the LED states
    // ledState1 = !ledState1;
    // ledState2 = !ledState2;
    // if (throwing == 1) {
    //   digitalWrite(ledPin1, ledState1);
    // }
    // else {
    //   digitalWrite(ledPin2, ledState2);
    // }    
    // delay(100);
    // ledState1 = !ledState1;
    // ledState2 = !ledState2;
    // if (throwing == 1) {
    //   digitalWrite(ledPin1, ledState1);
    //   throwing = 0;
    // }
    // else {
    //   digitalWrite(ledPin2, ledState2);
    //   throwing = 1;
    // }
  // }
}