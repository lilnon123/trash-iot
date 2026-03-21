#include <Servo.h>
Servo servo_9;

const int trigPin1 = 6; const int echoPin1 = 7; // เซนเซอร์เปิดฝา (Hand Detection)
const int trigPin2 = 4; const int echoPin2 = 3; // เซนเซอร์วัดระดับขยะ (Trash Level)
const int redLED = 10; const int yellowLED = 11; const int greenLED = 12;

int distanceOpen, distanceTrash;
String currentStatus = ""; 
unsigned long lastNotifyTime = 0; 
const long interval = 2000; // ปรับให้แสดงผลทุก 2 วินาทีเพื่อให้ดูง่ายบนจอ

void setup() {
  Serial.begin(115200); 
  servo_9.attach(9);
  
  pinMode(trigPin1, OUTPUT); pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT); pinMode(echoPin2, INPUT);
  pinMode(redLED, OUTPUT); pinMode(yellowLED, OUTPUT); pinMode(greenLED, OUTPUT);
  
  servo_9.write(180); // ปิดฝาเริ่มต้น
  Serial.println("================================");
  Serial.println("   SMART TRASH BIN SYSTEM READY ");
  Serial.println("================================");
}

void loop() {
  // 1. ตรวจจับมือเพื่อเปิดฝา
  distanceOpen = readUltrasonic(trigPin1, echoPin1);
  
  if (distanceOpen > 0 && distanceOpen <= 50) { 
    servo_9.write(0);   // เปิดฝา
  } else {
    servo_9.write(180); // ปิดฝา
  }

  // 2. วัดระดับขยะและจัดการไฟ LED
  distanceTrash = readUltrasonic(trigPin2, echoPin2);

  if (distanceTrash > 1 && distanceTrash <= 5) {//distancetrash มากกว่า 0 และ น้อยกว่าหรือเท่ากับ 3 
    digitalWrite(redLED, HIGH); digitalWrite(yellowLED, LOW); digitalWrite(greenLED, LOW);
    currentStatus = "FULL (ขยะเต็ม!!)";
  } 
  else if (distanceTrash > 5 && distanceTrash <= 15) {//distance trash มากกว่า 5 และ น้อยกว่าหรือเท่ากับ 10 
    digitalWrite(redLED, LOW); digitalWrite(yellowLED, HIGH); digitalWrite(greenLED, LOW);
    currentStatus = "NEAR FULL (ใกล้เต็ม)";
  } 
  else {
    digitalWrite(redLED, LOW); digitalWrite(yellowLED, LOW); digitalWrite(greenLED, HIGH);
    currentStatus = "EMPTY (ขยะยังน้อย)";
  }

  // 3. แสดงผลบน Serial Monitor ทุกๆ interval
  unsigned long currentTime = millis();
  if (currentTime - lastNotifyTime >= interval) {
    Serial.print("Human Distance: "); Serial.print(distanceOpen); Serial.print(" cm | ");
    Serial.print("Trash Level: "); Serial.print(distanceTrash); Serial.print(" cm | ");
    Serial.println("Status: " + currentStatus);
    
    lastNotifyTime = currentTime;
  }

  delay(50); // หน่วงสั้นๆ เพื่อความเสถียรของระบบ
}

// ฟังก์ชันอ่านค่า Ultrasonic
int readUltrasonic(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long dur = pulseIn(echo, HIGH, 30000); 
  if (dur == 0) return 999; // หากวัดค่าไม่ได้ให้ส่งค่ามากไว้ก่อน
  return dur * 0.034 / 2;
}