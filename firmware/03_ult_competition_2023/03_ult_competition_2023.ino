// ULT competition (Dec 2023): bang-bang steering plus a state machine that counts right-side markers to time its turns and the final stop.

// 2023 - Compétition ULT
//======================================================================
#define capteur_right 10
#define capteur_left 12
#define capteur_rightasf 2
#define capteur_leftasf 3

#define right_speed 11
#define right1 4
#define right2 5

#define left_speed 9
#define left1 6
#define left2 7

int i,r=0;
void setup() {
  Serial.begin(115200);
  pinMode(capteur_right,INPUT);
  pinMode(capteur_left,INPUT);
  pinMode(capteur_rightasf,INPUT);
  pinMode(capteur_leftasf,INPUT);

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

  
    dimatool();
  delay(1000);
}

void go()
{
  analogWrite(right_speed, 60);
  analogWrite(left_speed, 60);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{
  analogWrite(right_speed, 200);
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void left()
{
  analogWrite(right_speed, 200);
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

void dimatool()
{
  if ((digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    go();
  }
  else if((digitalRead(capteur_right))&&!(digitalRead(capteur_left)))
  {
    right();
  }
  else if(!(digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    left();  
  }
  else if(!(digitalRead(capteur_right))&&!(digitalRead(capteur_left)))
  {
    go();  
  }
}

void round2()
{
  if ((digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    
    dimatool();
    delay(1500);
    sleep();
    delay(2000);
    dimatool();
    delay(2000);
    r=2;
  }
  else if((digitalRead(capteur_right))&&!(digitalRead(capteur_left)))
  {
    right();
  }
  else if(!(digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    left();  
  }
  else if(!(digitalRead(capteur_rightasf))&&!(digitalRead(capteur_leftasf)))
  {
    go();  
  }
}

void loop() {
  if(r==0){
    dimatool();
  }if((digitalRead(capteur_rightasf))&&(digitalRead(capteur_right)))
   round2();
  
   if(((digitalRead(capteur_rightasf))&&(digitalRead(capteur_right)))&&r==2)
   {
    r=1;
    right();
    delay(1250);
    round2();
   }
   if(r==1)
   round2();
   if(r==2&&(digitalRead(capteur_rightasf)))
   {
    right();
    delay(1250);
    dimatool();
   r=3;
   }
   if(r==3)
   {
    dimatool();
    delay(2000);
   }
    if(((digitalRead(capteur_rightasf))&&(digitalRead(capteur_right)))&&r==3)
    {
       r=4;
       dimatool();
    }
    if(((digitalRead(capteur_rightasf))&&(digitalRead(capteur_right)))&&r==4)
    {
       r=5;
       dimatool();
    }if(((digitalRead(capteur_rightasf))&&(digitalRead(capteur_right)))&&r==5)
    {
       sleep();
    }
}
