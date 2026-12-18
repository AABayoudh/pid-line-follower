// 2025 robot: Arduino Mega, five IR sensors, PD control, start button (with Hamza Touati and Seif Ben Azzouz).

// Line follower, 2025 - Amen Allah Bayoudh with Hamza Touati and Seif Ben Azzouz
#define BOTNA 46

#define right_speed 3
#define right1 30
#define right2 28

#define left_speed 2
#define left1 26
#define left2 24

#define capteur_rightasf 34
#define capteur_right 36
#define capteur_MID 38
#define capteur_left 40
#define capteur_leftasf 42

int i=0,error=0,lastError=0,irELS=0,irLS=0,irMS=0,irRS=0,irERS=0,Kp=35,Kd=34;
boolean F=false;

void setup() {
    Serial.begin(115200);
  // put your setup code here, to run once:
  pinMode(capteur_right,INPUT);
  pinMode(capteur_left,INPUT);
  pinMode(capteur_rightasf,INPUT);
  pinMode(capteur_leftasf,INPUT);
  pinMode(capteur_MID,INPUT);
  pinMode(BOTNA,INPUT);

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
  
}
void GetError(){

  if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=0; F=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=0; F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==1))
  {error=3; F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==1))
  {error=3; F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==1))
  {error=2;F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==1) && (irERS==0))
  {error=2;F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=1;F=false;}
  else if ((irELS==1) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;F=false;}
  else if ((irELS==1) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-3;F=false;} 
  else if ((irELS==1) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-2;F=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=-2;F=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=-1;F=false;}
  else if ((irELS==0) && (irLS==1) && (irMS==1) && (irRS==1) && (irERS==0))
  {error=0;F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==1) && (irRS==0) && (irERS==0))
  {error=0;F=false;}
  else if ((irELS==0) && (irLS==0) && (irMS==0) && (irRS==0) && (irERS==0))
  {error=lastError;F=true;}
  else
  {error=lastError;F=false;}

  if(error!=0)
  {lastError = error;} // Update last error

}

void PID(){

  // Calculate PID control output
  int pidOutput = Kp * error + Kd * (error - lastError);


  // Calculate motor speeds
  int leftSpeed = 120 + pidOutput;
  int rightSpeed = 120 - pidOutput;

  // Ensure motor speeds are within limits
  leftSpeed = constrain(leftSpeed, 0,  255);
  rightSpeed = constrain(rightSpeed,0, 255);
  
  if(F){
    analogWrite(right_speed, 150);
    analogWrite(left_speed, 150);  
    
  if(lastError>0){
    
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);  }
  
  else{  
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH); }
  
  }
  
  else{
  analogWrite(left_speed, leftSpeed);  
  analogWrite(right_speed, rightSpeed); 
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW); 
  }
  }

/*
void go()
{
  analogWrite(right_speed, 200);
  analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void left()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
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

void lteli()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}
*/

void loop() {
  irELS=digitalRead(capteur_leftasf);
  irLS=digitalRead(capteur_left);
  irMS=digitalRead(capteur_MID);
  irRS=digitalRead(capteur_right);
  irERS=digitalRead(capteur_rightasf);

  GetError();
  if(digitalRead(BOTNA))
  {i=1;}
  if(i==1)
  {
//Serial.println("OK");
    
  PID();
  }
  
  /*
  Serial.print(irELS);
  Serial.print(" ");
  Serial.print(irLS);
  Serial.print(" ");
  Serial.print(irMS);
  Serial.print(" ");
  Serial.print(irRS);
  Serial.print(" ");
  Serial.println(irERS);*/
  
}
