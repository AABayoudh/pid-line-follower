// Five digital IR sensors (May 2024): error lookup table, PD control (Kp 36.6, Kd 47), lost-line recovery.

// (originally HAKATON_PID.ino, May 2024)
//======================================================================
#define capteur1 12
#define capteur2 13
#define capteur3 8
#define capteur4 6
#define capteur5 7

#define right_speed 10
#define right1 2
#define right2 3

#define left_speed 11
#define left1 4
#define left2 5

#define echoPin1 A0
#define trigPin1 A1
#define echoPin2 A2
#define trigPin2 A3

boolean a;
int x=1,i=0,integral=0,error=0,MinorError=0,lastError=0,prevError=0,irELS,irLS,irMS,irRS,irERS;
float duration, distance,Kp=36.6,Kd=47 ;
  
void setup() {
  Serial.begin(9600);
  pinMode(capteur1,INPUT);
  pinMode(capteur2,INPUT);
  pinMode(capteur3,INPUT);
  pinMode(capteur4,INPUT);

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
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  go();
  delay(100);
}

  int calculateDistance(int x){ 
  if(x==1)
  {
    digitalWrite( trigPin1, LOW); 
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite( trigPin1, HIGH); 
  delayMicroseconds(10);
  digitalWrite( trigPin1, LOW);
  duration = pulseIn(echoPin1, HIGH); // Reads the echoPin, returns the sound wave travel time in microseconds
  distance= duration / 58;
  return distance;
  }else
  {
    digitalWrite( trigPin2, LOW); 
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite( trigPin2, HIGH); 
  delayMicroseconds(10);
  digitalWrite( trigPin2, LOW);
  duration = pulseIn(echoPin2, HIGH); // Reads the echoPin, returns the sound wave travel time in microseconds
  distance= duration / 58;
  return distance;
  }
  
}

void GetError(){

  if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=0; a=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=0; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==1))
  {error=3; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==1))
  {error=3; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=2;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==0))
  {error=2;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=1;a=false;}
  else if ((irELS==1) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;a=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;a=false;} 
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-2;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-2;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-1;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=lastError;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=lastError;a=true;}
  else
  {error=MinorError;a=false;}

  if(error!=0)
  {lastError = error;} // Update last error
 // MinorError=(error/abs(error));}
  //else
  //MinorError=0;
}

void GetError2(){

  if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=0; a=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=0; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==1))
  {error=3; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==1))
  {error=3; a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=2;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==0))
  {error=2;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=1;a=false;}
  else if ((irELS==1) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;a=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;a=false;} 
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-2;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-2;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-1;a=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=lastError;a=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=0;a=false;}
  else
  {error=MinorError;a=false;}

  if(error!=0)
  {lastError = error;} // Update last error
 // MinorError=(error/abs(error));}
  //else
  //MinorError=0;
}
  
void go()
{
 // analogWrite(right_speed, 255);
 // analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{
  //analogWrite(right_speed, 255);
 // analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void left()
{
  //nalogWrite(right_speed, 255);
  //analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

void sleep()
{
  analogWrite(right_speed, 0);
 analogWrite(left_speed, 0);
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
  
}

void PID(){
 // integral += error; // Update integral

  // Calculate PID control output
  int pidOutput = Kp * error + Kd * (error - prevError);
  
  prevError = error;

  // Calculate motor speeds
  int leftSpeed = 90 + pidOutput;
  int rightSpeed = 90 - pidOutput;

  // Ensure motor speeds are within limits
  leftSpeed = constrain(leftSpeed, 0,  180);
  rightSpeed = constrain(rightSpeed,0, 80);
  
  if(a){
    analogWrite(right_speed, 80);
    analogWrite(left_speed, 80);  
    
  if(lastError>0){
    
  right();  }
  
  else{  
  left(); }
  
  }
  
  else{
  analogWrite(right_speed, leftSpeed);  
  analogWrite(left_speed, rightSpeed); 
  go(); 
  }
  }
/*
void gogo(int x){
  analogWrite(right_speed, 120);
  analogWrite(left_speed, 120);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}
void goright(int x,int y){
  if(x<0)
  analogWrite(right_speed, x);
  analogWrite(left_speed, y);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}
void goleft(int x,int y){
  analogWrite(right_speed, x);
  analogWrite(left_speed, y);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}
*/
void loop() {
long now =millis();
irELS=(digitalRead(capteur5));
irLS=(digitalRead(capteur4));
irMS=(digitalRead(capteur3)); 
irRS=(digitalRead(capteur2));
irERS=(digitalRead(capteur1));
  
  PID();
  //éGetError();
   
  if(now<6500)
   {
      GetError();
   }
  if(now>=6500 && now<=8000)
   {
      GetError2();
   }
   if(now>8000)
   {
      GetError();
   }
  /*
   if((calculateDistance(1)<=5)&&(i==0))
   {
    i=1;
    sleep();
    delay(3000);
   }
   if((calculateDistance(2)<=5)&&(i==1))
   {
    i=2;
    sleep();
    delay(5000);
   }
  
   
    if(now<7500)
   {
      GetError();
   }
  if(now>=7500 && now<=9500)
   {
      GetError2();
   }
   if(now>9500)
   {
      GetError();
   }
  if(now ==1000)
  Kp++;
  if(now ==2000)
  Kp++;
  if(now ==3000)
  Kp++;
  if(now ==4000)
  Kp++;
  if(now ==5000)
  Kp++;
  if(now ==6000)
  Kp++;
  if(now ==7000)
  Kp++;
  if(now ==8000)
  Kp++;
  if(now ==9000)
  Kp++;
  if(now ==10000)
  Kp++;
  if(now ==11000)
  Kp++;
  if(now ==12000)
  Kp++;
  if(now ==13000)
  Kp++;
  if(now ==14000)
  Kp++;
  if(now ==15000)
  Kp++;
  if(now ==16000)
  Kp++;
  if(now ==17000)
  Kp++;
  if(now ==18000)
  Kp++;
  if(now ==19000)
  Kp++;
  if(now ==20000)
  Kp++;
  if(now ==21000)
  Kp++;
  if(now ==22000)
  Kp++;
  if(now ==23000)
  Kp++;
  if(now ==24000)
  Kp++;
  if(now ==25000)
  Kp++;
  if(now ==26000)
  Kp++;
  if(now ==27000)
  Kp++;
  if(now ==28000)
  Kp++;
  if(now ==29000)
  Kp++;
  if(now ==30000)
  Kp++;
  if(now ==31000)
  Kp++;
  if(now ==32000)
  Kp++;
  if(now ==33000)
  Kp++;
  if(now ==34000)
  Kp++;
  if(now ==35000)
  Kp++;
  if(now ==36000)
  Kp++;
  if(now ==37000)
  Kp++;
  if(now ==38000)
  Kp++;
  if(now ==39000)
  Kp++;
  if(now ==40000)
  Kp++;
  if(now ==41000)
  Kp++;
  if(now ==42000)
  Kp++;
  if(now ==43000)
  Kp++;
  if(now ==44000)
  Kp++;
  if(now ==45000)
  Kp++;
  if(now ==46000)
  Kp++;
  if(now ==47000)
  Kp++;
  if(now ==48000)
  Kp++;
  

   
//go();
 // analogWrite(right_speed, 255);
// analogWrite(left_speed, 255);




 * if(!a)
 * //GetError();
{
  if(error==0);
{
  gogo();
}else if(error==1){
  goright();
}else if(error==2){
  goright();
}else if(error==3){
  goright();
}else if(error==-1){
  goright();
}else if(error==-2){
  goright();
}else if(error==-3){
  goright();
}
}else{
    if(error==0);
{
  gogo();
}else if(lastError==1){
  goright();
}else if(lastError==2){
  goright();
}else if(lastError==3){
  goright();
}else if(lastError==-1){
  goright();
}else if(lastError==-2){
  goright();
}else if(lastError==-3){
  goright();
}
}
PID();
*/

}
