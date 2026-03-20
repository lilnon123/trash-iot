#include <Servo.h>
Servo servo_9;

// Ultrasonic 1 (เปิดฝา)
const int trigPin1 = 7; 
const int echoPin1 = 6;

// Ultrasonic 2 (วัดระดับขยะ)
const int trigPin2 = 4;
const int echoPin2 = 3;

// LED
const int redLED = 11;
const int greenLED = 12;

long duration;
int distanceOpen;
int distanceTrash;

void setup() {
  servo_9.attach(9);

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);

  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
}

void loop() {
  /* ---------- Ultrasonic เปิดฝา ---------- */
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);

  duration = pulseIn(echoPin1, HIGH);
  distanceOpen = duration * 0.034 / 2;

  if (distanceOpen > 0 && distanceOpen <= 20) {
    servo_9.write(90);   // เปิดฝา
  } else {
    servo_9.write(0);    // ปิดฝา
  }

  /* ---------- Ultrasonic วัดระดับขยะ ---------- */
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);

  duration = pulseIn(echoPin2, HIGH);
  distanceTrash = duration * 0.034 / 2;

  // สมมติ ถ้าระยะ < 10 cm = ขยะเต็ม
  if (distanceTrash > 0 && distanceTrash <= 10) {
    digitalWrite(redLED, HIGH);    // ขยะเต็ม
    digitalWrite(greenLED, LOW);
  } else {
    digitalWrite(redLED, LOW);     // ยังไม่เต็ม
    digitalWrite(greenLED, HIGH);
  }

  delay(300);
}
