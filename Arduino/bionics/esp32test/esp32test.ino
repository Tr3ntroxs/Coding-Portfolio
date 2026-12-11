#include <ESP32Servo.h>
// #include "MPU6050.h"
#include "esp_adc_cal.h"

// ESP32 DEVKIT V1 30-pin pin assignments for an expansion shield.
// These GPIO numbers are the actual ESP32 pins, not Arduino shield labels.
#define FSR_PIN1 32
#define FSR_PIN2 33
#define FSR_PIN3 34
#define FSR_PIN4 35
#define FSR_PIN5 36

// Servos for tendons and knuckles
#define SERVO_PIN1 25
#define SERVO_PIN2 26
#define SERVO_PIN3 27
#define SERVO_PIN4 14
#define SERVO_PIN5 23
Servo s1;
Servo s2;
Servo s3;
Servo s4;
Servo s5;

#define MICRO_SERVO_PIN1 13
#define MICRO_SERVO_PIN2 18
#define MICRO_SERVO_PIN3 19
#define MICRO_SERVO_PIN4 5
#define MICRO_SERVO_PIN5 17
Servo m1;
Servo m2;
Servo m3;
Servo m4;
Servo m5;

// MPU sensor for orientation
#define MPU_SDA_PIN 21
#define MPU_SCL_PIN 22
MPU6050 mpu;
const int MPU_ADDR = 0x68;

// DHT11 sensor for temperature and humidity
#define temp 33
dht11 DHT11;

// EMG sensor for muscle activity
#define EMG_PIN 39

// ADC configuration
#define ADC_WIDTH ADC_WIDTH_BIT_12
#define ADC_ATTEN ADC_ATTEN_DB_11
#define FORCE_THRESHOLD 400

esp_adc_cal_characteristics_t adc_chars;


void setup() {
  pinMode(FSR_PIN1, INPUT);
  pinMode(FSR_PIN2, INPUT);
  pinMode(FSR_PIN3, INPUT);
  pinMode(FSR_PIN4, INPUT);
  pinMode(FSR_PIN5, INPUT);

  // Wire.begin();
  
  // Servos (continuous)
  s1.attach(SERVO_PIN1);
  s2.attach(SERVO_PIN2);
  s3.attach(SERVO_PIN3);
  s4.attach(SERVO_PIN4);
  s5.attach(SERVO_PIN5);

  // Microservos (continuous)
  m1.attach(MICRO_SERVO_PIN1);
  m2.attach(MICRO_SERVO_PIN2);
  m3.attach(MICRO_SERVO_PIN3);
  m4.attach(MICRO_SERVO_PIN4);
  m5.attach(MICRO_SERVO_PIN5);

  Serial.begin(115200);
  delay(1000);

  // ADC configuration
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // MPU configuration
  // mpu.initialize();

  // if (mpu.testConnection()) {
  //   Serial.println("MPU6050 connection successful");
  // } else {
  //   Serial.println("MPU6050 connection failed");
  // }

  // Characterize ADC
  esp_adc_cal_value_t cal_type = esp_adc_cal_characterize(
    ADC_UNIT_1,
    ADC_ATTEN,
    ADC_WIDTH,
    1100,     // default Vref (used if no eFuse data)
    &adc_chars
  );

  Serial.print("ADC calibration: ");
  if (cal_type == ESP_ADC_CAL_VAL_EFUSE_TP) {
    Serial.println("Two Point (best)");
  } else if (cal_type == ESP_ADC_CAL_VAL_EFUSE_VREF) {
    Serial.println("eFuse Vref");
  } else {
    Serial.println("Default Vref (manual calibration recommended)");
  }
}



void rotate_servo(Servo &servo, Servo &micro, int forceInput) {
  if (forceInput > FORCE_THRESHOLD) {
    int servoPosition = map(forceInput, FORCE_THRESHOLD, 4095, 0, 180);
    servo.write(servoPosition);

    Serial.println("FORCE TOUCH");
    micro.writeMicroseconds(1500);
  } else {
    servo.write(90);
  }
}


void gripping(){
  // Force sensors control grip and touch detection.
}


void loop() {

  // INPUT

  // Force sensors also act as touch sensors
  uint32_t force1 = analogRead(FSR_PIN1);
  uint32_t force2 = analogRead(FSR_PIN2);
  uint32_t force3 = analogRead(FSR_PIN3);
  uint32_t force4 = analogRead(FSR_PIN4);
  uint32_t force5 = analogRead(FSR_PIN5);
  uint32_t voltage = esp_adc_cal_raw_to_voltage(force1, &adc_chars);

  // Linear Acceleration, Rot. Speed
  // int16_t ax, ay, az;
  // int16_t gx, gy, gz;

  // mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Serial.print("a/g:\t");
  // Serial.print(ax); Serial.print("\t");
  // Serial.print(ay); Serial.print("\t");
  // Serial.print(az); Serial.print("\t");
  // Serial.print(gx); Serial.print("\t");
  // Serial.print(gy); Serial.print("\t");
  // Serial.println(gz);

  Serial.print("Raw ADC: ");
  Serial.print(force1);
  Serial.print(" | Voltage: ");
  Serial.print(voltage);
  Serial.println(" mV");

  // Temp
  // dht11.begin();

  // float humidity = dht11.readHumidity();
  // float tempC = dht11.readTemperature();
  // float tempF  = dht11.readTemperature(true);

  // if (humidity > 0.30) {
  //   Serial.print("Integer: Humidity is high; readjusting...");
  // }

  // if (tempF > 86) {
  //   Serial.print("Integer: Temperature is high; ventilatating...");
  // }

  // OUTPUT -----------------------------------------------------------

  // Thumb, fingers
  rotate_servo(s1, m1, force1);
  rotate_servo(s2, m2, force2);
  rotate_servo(s3, m3, force3);
  rotate_servo(s4, m4, force4);
  rotate_servo(s5, m5, force5);
  // delay(500);
  // digitalWrite(5,LOW);

  delay(200);

  // delay(1000); // Optional delay for smoother servo movement
  // exit(0); // Functions only on button-press (keeps things smooth for a test; comment out for continuous)
}
