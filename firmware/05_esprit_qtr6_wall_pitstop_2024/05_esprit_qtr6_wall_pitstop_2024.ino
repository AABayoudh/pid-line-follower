// ESPRIT competition (Mar 2024): QTR-6A with sweep calibration, PID, three-state mission with an ultrasonic wall section, pit-stop LED routine.

// 2024 - Compétition ESPRIT
//======================================================================

//_________________________:::::::::::::::::::::::::::::::::::::::::GLOBAL VAR:::::::::::::::::::::::::::::::::::::::::_________________________//



//_________________________LIB_________________________//
#include <QTRSensors.h>

//_________________________MOTOR PINS_________________________//
#define right_speed 10
#define right1 8
#define right2 9

#define left_speed 5
#define left1 7
#define left2 6

int x=0;

//_________________________INIT PID (QTR)_________________________//
int P;
int I;
int D;

float Kp = 0.07;
float Ki = 0.00001;
float Kd = 0.73;

int lastError = 0;

//_________________________INIT QTR_________________________//
QTRSensors qtr;
const uint8_t SensorCount = 6;
uint16_t sensorValues[SensorCount];

//_________________________INIT SUPERRARE_________________________//
long duration;
int distance;

#define WALL_DISTANCE_THRESHOLD 7 // Adjust this value according to the desired wall detection distance
const int WALL_CORRECTION = 50; // Adjust this value according to the desired correction amount

const int LINE_THRESHOLD = 900; // Adjust this value based on line detection threshold
const int LINE_CORRECTION = 50; // Adjust this value for line following correction
const int WHITE_CORRECTION = 10;

//_________________________:::::::::::::::::::::::::::::::::::::::::SETUP:::::::::::::::::::::::::::::::::::::::::_________________________//
void setup() {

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
  qtr.setSensorPins((const uint8_t[]){A0, A1, A2, A3, A4, A5}, SensorCount);
  qtr.setEmitterPin(2);
  
  //_________________________CALIBRATE_________________________//
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
go();
    delay(200);
  for (uint16_t i = 0; i < 22; i++)
  {    
    qtr.calibrate();
    if (i<5){
      right();
    }else if(i<15)
    {
      left();
    }else{
      right();
      
    }
  }
  for (uint16_t i = 0; i < 22; i++)
  {    
    qtr.calibrate();
    if (i<5){
      right();
    }else if(i<15)
    {
      left();
    }else{
      right();
      
    }
  }
    for (uint16_t i = 0; i < 22; i++)
  {    
    qtr.calibrate();
    if (i<4){
      right();
    }else if(i<15)
    {
      left();
    }else{
      right();
      
    }
  }
    for (uint16_t i = 0; i < 22; i++)
  {    
    qtr.calibrate();
    if (i<5){
      right();
    }else if(i<15)
    {
      left();
    }else{
      right();
      
    }
  }
  digitalWrite(LED_BUILTIN, LOW);
  sleep();
  delay(1000);

//_________________________SUPERRARE PINS_________________________//
  pinMode(4,OUTPUT);
  pinMode(3,INPUT);

//_________________________LEDS PITSTOP_________________________//
  pinMode(11,OUTPUT);
  pinMode(12,OUTPUT);
  pinMode(13,OUTPUT);
  digitalWrite(11,LOW);
  digitalWrite(12,LOW);
  digitalWrite(13,LOW);


}

//_________________________:::::::::::::::::::::::::::::::::::::::::FUNCTIONS:::::::::::::::::::::::::::::::::::::::::_________________________//

//_________________________GO_________________________//
void go()
{
  analogWrite(right_speed, 150);
  analogWrite(left_speed, 150);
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
void PID_control(int y) {
  
  uint16_t positionLine = qtr.readLineBlack(sensorValues);
  int error = 2500 - positionLine;

  P = error;
  I = error + I;
  D = error - lastError;
  lastError = error; 

  int motorSpeedChange = P*Kp + I*Ki + D*Kd;

  int motorSpeedA = y + motorSpeedChange;
  int motorSpeedB = y - motorSpeedChange;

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
  forward_movement(motorSpeedA, motorSpeedB);
}

/*void lineFollowing() {
  uint16_t positionLine = qtr.readLineBlack(sensorValues);
  int error = 2500 - positionLine;

  P = error;
  I = error + I;
  D = error - lastError;
  lastError = error;

  int motorSpeedChange = P * Kp + I * Ki + D * Kd;

  int motorSpeedA = 100 + motorSpeedChange;
  int motorSpeedB = 100 - motorSpeedChange;

  // Adjust motor speeds for line following
  motorSpeedA += LINE_CORRECTION;
  motorSpeedB -= LINE_CORRECTION;

  // Limit motor speeds to the maximum values
  motorSpeedA = constrain(motorSpeedA, -255, 255);
  motorSpeedB = constrain(motorSpeedB, -255, 255);

  forward_movement(motorSpeedA, motorSpeedB);
}*/

void wallDetection() {
  // Read distance from HY-SRF05 sensor
  int distance = readDistanceFromSensor();

  // Check if a wall is detected
  bool isWallDetected = (distance < WALL_DISTANCE_THRESHOLD);

  // Read line sensor values
  qtr.read(sensorValues);

  // Check if all sensors are detecting white
  bool isAllWhite = true;
  for (int i = 0; i < 6; i++) {
    if (sensorValues[i] < LINE_THRESHOLD) {
      isAllWhite = false;
      break;
    }
  }

  // Adjust motor speeds to stay within walls
  if (isWallDetected) {
    int motorSpeedA = 100 + WALL_CORRECTION;
    int motorSpeedB = 100 - WALL_CORRECTION;
  } else if (isAllWhite) {
    // Adjust motor speeds for white surface
    int motorSpeedA = 100 + WHITE_CORRECTION;
    int motorSpeedB = 100 - WHITE_CORRECTION;
  } else {
    int motorSpeedA = 100;
    int motorSpeedB = 100;
  }

  // Limit motor speeds to the maximum values
int  motorSpeedA = constrain(motorSpeedA, -255, 255);
  int motorSpeedB = constrain(motorSpeedB, -255, 255);

  forward_movement(motorSpeedA, motorSpeedB);
}

/*void PID_control() {
  uint16_t positionLine = qtr.readLineBlack(sensorValues);
  int error = 2500 - positionLine;

  P = error;
  I = error + I;
  D = error - lastError;
  lastError = error;

  int motorSpeedChange = P * Kp + I * Ki + D * Kd;

  int motorSpeedA = 100 + motorSpeedChange;
  int motorSpeedB = 100 - motorSpeedChange;

  // Read distance from HY-SRF05 sensor
  int distance = readDistanceFromSensor();

  // Check if a wall is detected
  bool isWallDetected = (distance < WALL_DISTANCE_THRESHOLD);

  // Adjust motor speeds to stay within walls
  if (isWallDetected) {
    motorSpeedA += WALL_CORRECTION;
    motorSpeedB -= WALL_CORRECTION;
  }

  // Check if the line is detected
  bool isLineDetected = (positionLine > LINE_THRESHOLD);

  // Adjust motor speeds to follow the line
  if (isLineDetected) {
    motorSpeedA += LINE_CORRECTION;
    motorSpeedB -= LINE_CORRECTION;
  }

  // Limit motor speeds to the maximum values
  motorSpeedA = constrain(motorSpeedA, -255, 255);
  motorSpeedB = constrain(motorSpeedB, -255, 255);

  forward_movement(motorSpeedA, motorSpeedB);
}*/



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


//_________________________SUPERRARE FUNCT_________________________//    
  int calculateDistance(){ 
  
  digitalWrite(4, LOW); 
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(4, HIGH); 
  delayMicroseconds(10);
  digitalWrite(4, LOW);
  duration = pulseIn(3, HIGH); // Reads the echoPin, returns the sound wave travel time in microseconds
  distance= duration / 58;
  return distance;
}

int readDistanceFromSensor() {
  // Trigger the ultrasonic sensor by sending a 10us pulse
  digitalWrite(4, HIGH);
  delayMicroseconds(10);
  digitalWrite(4, LOW);

  // Measure the duration of the pulse from the echo pin
  long duration = pulseIn(3, HIGH);

  // Calculate the distance based on the speed of sound
  int distance = duration / 58; // Divide by 58 for distance in centimeters

  return distance;
}

//_________________________PITSTOP FUNCT_________________________//
void PitStop(){
  digitalWrite(11,HIGH);
  delay(2000);
  digitalWrite(12,HIGH);
  delay(2000);
  digitalWrite(13,HIGH);
  delay(1000);
  digitalWrite(11,LOW);
  digitalWrite(12,LOW);
  digitalWrite(13,LOW);
}


//_________________________:::::::::::::::::::::::::::::::::::::::::LOOP:::::::::::::::::::::::::::::::::::::::::_________________________//
void loop() {
  //lineFollowing();
  //wallDetection();
  long now =millis();
  switch(x)
  {
    case 0:
      PID_control(80);
      if((now>20350)&&(sensorValues[0]<700)&&(sensorValues[1]<700)&&(sensorValues[2]<700)&&(sensorValues[3]<700)&&(sensorValues[4]<700)&&(sensorValues[5]<700)){
          digitalWrite(LED_BUILTIN,HIGH);
          x=1;
          go();
        }
      break;
    case 1:
      if(calculateDistance()==5){
        left();
        delay(300);
        
        x=2;
              sleep();
                    delay(500);
                    go();
    delay(300);
        }
      break;
    case 2:
      PID_control(150);
      break;
  }
  
  /*if((x==0) || (x==2)){
       PID_control();
    }
 
 if (now>13000)
 {  digitalWrite(11,HIGH);
  
  x=1;
  go();
         
   }
   if((calculateDistance() == 7) && (x==1))
      {
        left();
        delay(50);
        sleep();
        x=2;
        }*/

  
}
