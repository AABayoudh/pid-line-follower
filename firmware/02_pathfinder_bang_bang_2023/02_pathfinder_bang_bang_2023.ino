// Pathfinder (Dec 2023): four digital IR sensors, bang-bang steering; after 20 s it takes a second route with a 2 s stop at the crossing.

// By Bayoudh Amen Allah 2023 - First test Suiveur de Ligne "Pathfinder"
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

int r=0,i;
void setup() {
  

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
go();
delay(500);
}

void go()
{
  analogWrite(right_speed, 60);
  analogWrite(left_speed, 50);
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



void round2()
{
  if ((digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    go();
    delay(500);
    sleep();
    delay(2000);
    go();
    delay(1000);
    r=3;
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
  long now =millis();
  if(now>20000)
  {
    if((digitalRead(capteur_rightasf))&&r==0)
   {
    right();delay(750);r=2;
   }
   while(r==2)
   {
    round2();
   }
  }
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
