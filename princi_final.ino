#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
Adafruit_MPU6050 mpu;
#define ENCODER_CLK 2
#define ENCODER_DT 3
const int trigPin = 9;
const int echoPin = 10;
const int laserPin = 8;
const int micPin = A0;
volatile long encoderPos = 0;
sensors_event_t a, g, temp;
float distance_cm = 0;

void setup() {
  Serial.begin(9600);
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found");
    while (1);
  }
  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_CLK), updateEncoder, CHANGE);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, HIGH); 
  
  Serial.println("Full ITMS DAU Online.");
}

void loop() {
  static unsigned long lastReadingTime = 0;
  if (millis() - lastReadingTime > 200) { 
    lastReadingTime = millis();
    
    mpu.getEvent(&a, &g, &temp);
    updateUltrasonic();
    printAllData();
  }
}

void updateEncoder() {
  if (digitalRead(ENCODER_CLK) != digitalRead(ENCODER_DT)) {
    encoderPos++;
  } else {
    encoderPos--;
  }
}

void updateUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  distance_cm = duration * 0.034 / 2;
}


void printAllData() {
  int soundLevel = analogRead(micPin);
  Serial.print("Chainage:");
  Serial.print(encoderPos);

  Serial.print(", Dist:");
  Serial.print(distance_cm);

  Serial.print(", Sound:");
  Serial.print(soundLevel);
  
  Serial.print(", AX:");
  Serial.print(a.acceleration.x);
  Serial.print(", AY:");
  Serial.print(a.acceleration.y);
  Serial.print(", AZ:");
  Serial.print(a.acceleration.z);

  Serial.print(", GX:");
  Serial.print(g.gyro.x);
  Serial.print(", GY:");
  Serial.print(g.gyro.y);
  Serial.print(", GZ:");
  Serial.print(g.gyro.z);
  Serial.println(); 
}