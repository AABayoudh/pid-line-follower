// Sensor test (Sep 2023): two digital IR sensors, prints go/left/right/stop to the serial monitor.

// By Bayoudh Amen Allah 2023 - First capteur test Suiveur de Ligne "Pathfinder"
//==============================================================================
#define capteur_right 10
#define capteur_left 2

// #define right_speed 3
#define right1 4
#define right2 5

// #define left_speed 9
#define left1 6
#define left2 7

void setup() {
  Serial.begin(9600);
  
  pinMode(capteur_right,INPUT);
  pinMode(capteur_left,INPUT);


 // pinMode(right_speed,OUTPUT);
  pinMode(right1,OUTPUT);
  pinMode(right2,OUTPUT);
 // pinMode(left_speed,OUTPUT);
  pinMode(left1,OUTPUT);
  pinMode(left2,OUTPUT);

  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
 // analogWrite(right_speed, 0);
 // analogWrite(left_speed, 0);


}

void go()
{
  Serial.println("go");
}

void right()
{
  Serial.println("right");
}

void left()
{
  Serial.println("left");
}

void sleep()
{
  Serial.println("sleep");
}

void loop() {
  if ((digitalRead(capteur_right))&&(digitalRead(capteur_left)))
  {
    sleep();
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
