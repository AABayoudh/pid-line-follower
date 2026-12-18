// INSAT competition (30 Mar 2024): Arduino Mega, QTR-8A analog array, full PID (Kp 0.2, Ki 0.00001, Kd 0.73), start signal on pin 40.

// 2024-03-30 - Compétition INSAT
//======================================================================

//_________________________:::::::::::::::::::::::::::::::::::::::::GLOBAL VAR:::::::::::::::::::::::::::::::::::::::::_________________________//



//_________________________LIB_________________________//
#include <QTRSensors.h>

//_________________________MOTOR PINS_________________________//
#define right_speed 2
#define right1 24
#define right2 26

#define left_speed 3
#define left1 30
#define left2 28

//_________________________INIT PID (QTR)_________________________//
int P;
int I;
int D;

float Kp = 0.2;
float Ki = 0.00001;
float Kd = 0.73;

int lastError = 0;

int x=0;
int motorSpeedB=255;
int motorSpeedA=255;
int motorSpeedChange=0; 

//_________________________INIT QTR_________________________//
QTRSensors qtr;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

//_________________________:::::::::::::::::::::::::::::::::::::::::SETUP:::::::::::::::::::::::::::::::::::::::::_________________________//
void setup() {
 Serial.begin(115200);
  pinMode(40,INPUT);

//_________________________MOTORS INIT_________________________//
  pinMode(right_speed,OUTPUT);
  pinMode(right1,OUTPUT);
  pinMode(right2,OUTPUT);
  pinMode(left_speed,OUTPUT);
  pinMode(left1,OUTPUT);
  pinMode(left2,OUTPUT);
  
  
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
  
  //_________________________setup QTR_________________________//
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){A7, A6, A5, A4, A3, A2, A1,A0}, SensorCount);
  qtr.setEmitterPin(22);
  
  //_________________________CALIBRATE_________________________//
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  for (uint16_t i = 0; i < 150; i++)
  {
    qtr.calibrate();
  }
  digitalWrite(LED_BUILTIN, LOW);
}

//_________________________:::::::::::::::::::::::::::::::::::::::::FUNCTIONS:::::::::::::::::::::::::::::::::::::::::_________________________//

//_________________________GO_________________________//
void go()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

//_________________________RIGHT_________________________//
void right()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

//_________________________LEFT_________________________//
void left()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

//_________________________SLEEP_________________________//
void sleep()
{
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
  
}

//_________________________QTR CONTROLL_________________________//



void PID_control() {
    
  uint16_t positionLine = qtr.readLineBlack(sensorValues);
  int error = 3500 - positionLine;

  P = error;
  I = error + I;
  D = error - lastError;
  lastError = error; 

  motorSpeedChange = P*Kp + I*Ki + D*Kd;

  motorSpeedA = 200 + motorSpeedChange;
  motorSpeedB = 200 - motorSpeedChange;

  if (motorSpeedA > 255) {
    motorSpeedA = 255;
  }
  if (motorSpeedB > 255) {
    motorSpeedB = 255;
  }
  if (motorSpeedA < -255) {
    motorSpeedA = -255;
  }
  if (motorSpeedB < -255) {
    motorSpeedB = -255;
  }
  if(x==1)
  forward_movement(motorSpeedA, motorSpeedB);
}



//_________________________MOTOR SPEED FUNC_________________________//
void forward_movement(int speedA, int speedB) {
  
  if (speedB < 0) {
    speedB = 0 - speedB;
      

  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  }
  else {
    
    digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  }
  if (speedA < 0) {
    speedA = 0 - speedA;
      digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
  }
  else {
      digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
  }
  analogWrite(right_speed, speedB);
  analogWrite(left_speed, speedA);
}

//_________________________:::::::::::::::::::::::::::::::::::::::::LOOP:::::::::::::::::::::::::::::::::::::::::_________________________//
void loop() {
  Serial.print(digitalRead(40));
  if(digitalRead(40)==0&&x==0)
  {
  x=1;
  forward_movement(motorSpeedA, motorSpeedB);}
  PID_control();
}
