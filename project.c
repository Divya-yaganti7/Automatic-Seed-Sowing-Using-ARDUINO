// Seed Sowing Robot
#include <AFMotor.h>
#include <SoftwareSerial.h>
#include <Servo.h>

SoftwareSerial BT(A0,A1);
Servo myServo;

AF_DCMotor M1(1);
AF_DCMotor M2(2);
AF_DCMotor M3(3);
AF_DCMotor M4(4);


uint8_t i;

void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps
  BT.begin(9600);
  
  // turn on motor
  M1.setSpeed(200);
  M2.setSpeed(200);
  M3.setSpeed(200);
  M4.setSpeed(200);

  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);

  myServo.attach(10);
}

void loop() {  
  wirelessRobot();
}

void wirelessRobot(){
  while(BT.available()){
    String s=BT.readString();
    if(s=="1"){
      roboFront();
      delay(500);
      roboStop();
    } else if(s=="2"){
      roboBack();
      delay(500);
      roboStop();
    } else if(s=="3"){
      roboLeft();
      delay(500);
      roboStop();
    } else if(s=="4"){    
      roboRight();
      delay(500);
      roboStop();
    } else if(s=="5"){
      roboStop();
    } else if(s=="6"){
      seedSower();
    }
  }
}

void seedSower(){
  myServo.write(0);
  delay(100);
  myServo.write(90);
  delay(100);
  myServo.write(0);
}

void roboStop(){
  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);
}

void roboFront(){
  M1.setSpeed(200);
  M2.setSpeed(200);
  M3.setSpeed(200);
  M4.setSpeed(200);
  
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void roboBack(){
  M1.setSpeed(200);
  M2.setSpeed(200);
  M3.setSpeed(200);
  M4.setSpeed(200);
  
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

void roboLeft(){
  M3.setSpeed(200);
  M4.setSpeed(200);
  
  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void roboRight(){
  M2.setSpeed(200);
  M1.setSpeed(200);
  
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(RELEASE);
  M4.run(RELEASE);
}