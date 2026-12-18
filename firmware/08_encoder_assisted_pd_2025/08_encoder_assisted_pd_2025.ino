// 2025 robot, encoder version: wheel encoders on interrupts 18/19 add a term that balances left/right wheel speed.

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

#define ENCODER_LEFT 18
#define ENCODER_RIGHT 19

volatile long encoderLeftCount = 0;
volatile long encoderRightCount = 0;

int i = 0, error = 0, lastError = 0;
int irELS = 0, irLS = 0, irMS = 0, irRS = 0, irERS = 0;
int Kp = 35, Kd = 34, Ke = 2;
boolean F = false;

void setup() {
  Serial.begin(115200);

  pinMode(capteur_right, INPUT);
  pinMode(capteur_left, INPUT);
  pinMode(capteur_rightasf, INPUT);
  pinMode(capteur_leftasf, INPUT);
  pinMode(capteur_MID, INPUT);
  pinMode(BOTNA, INPUT);

  pinMode(right_speed, OUTPUT);
  pinMode(right1, OUTPUT);
  pinMode(right2, OUTPUT);
  pinMode(left_speed, OUTPUT);
  pinMode(left1, OUTPUT);
  pinMode(left2, OUTPUT);

  pinMode(ENCODER_LEFT, INPUT_PULLUP);
  pinMode(ENCODER_RIGHT, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_LEFT), leftEncoderISR, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_RIGHT), rightEncoderISR, RISING);

  digitalWrite(right1, LOW);
  digitalWrite(right2, LOW);
  digitalWrite(left1, LOW);
  digitalWrite(left2, LOW);
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
}

void leftEncoderISR() {
  encoderLeftCount++;
}

void rightEncoderISR() {
  encoderRightCount++;
}

void GetError() {
  if ((irELS == 0) && (irLS == 0) && (irMS == 1) && (irRS == 0) && (irERS == 0)) error = 0;
  else if ((irELS == 1) && (irLS == 1) && (irMS == 1) && (irRS == 1) && (irERS == 1)) error = 0;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 0) && (irRS == 0) && (irERS == 1)) error = 3;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 0) && (irRS == 1) && (irERS == 1)) error = 3;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 1) && (irRS == 1) && (irERS == 1)) error = 2;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 0) && (irRS == 1) && (irERS == 0)) error = 2;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 1) && (irRS == 1) && (irERS == 0)) error = 1;
  else if ((irELS == 1) && (irLS == 0) && (irMS == 0) && (irRS == 0) && (irERS == 0)) error = -3;
  else if ((irELS == 1) && (irLS == 1) && (irMS == 0) && (irRS == 0) && (irERS == 0)) error = -3;
  else if ((irELS == 1) && (irLS == 1) && (irMS == 1) && (irRS == 0) && (irERS == 0)) error = -2;
  else if ((irELS == 0) && (irLS == 1) && (irMS == 0) && (irRS == 0) && (irERS == 0)) error = -2;
  else if ((irELS == 0) && (irLS == 1) && (irMS == 1) && (irRS == 0) && (irERS == 0)) error = -1;
  else if ((irELS == 0) && (irLS == 1) && (irMS == 1) && (irRS == 1) && (irERS == 0)) error = 0;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 1) && (irRS == 0) && (irERS == 0)) error = 0;
  else if ((irELS == 0) && (irLS == 0) && (irMS == 0) && (irRS == 0) && (irERS == 0)) {
    error = lastError;
    F = true;
  } else {
    error = lastError;
  }

  if (error != 0) lastError = error;
}

void PID() {
  static long lastLeft = 0, lastRight = 0;
  long currentLeft = encoderLeftCount;
  long currentRight = encoderRightCount;

  long deltaLeft = currentLeft - lastLeft;
  long deltaRight = currentRight - lastRight;

  long encoderError = deltaLeft - deltaRight;

  int pidOutput = Kp * error + Kd * (error - lastError) + Ke * encoderError;

  int leftPWM = 120 + pidOutput;
  int rightPWM = 120 - pidOutput;

  leftPWM = constrain(leftPWM, 0, 255);
  rightPWM = constrain(rightPWM, 0, 255);

  if (F) {
    analogWrite(right_speed, 150);
    analogWrite(left_speed, 150);

    if (lastError > 0) {
      digitalWrite(right1, LOW);
      digitalWrite(right2, HIGH);
      digitalWrite(left1, HIGH);
      digitalWrite(left2, LOW);
    } else {
      digitalWrite(right1, HIGH);
      digitalWrite(right2, LOW);
      digitalWrite(left1, LOW);
      digitalWrite(left2, HIGH);
    }
  } else {
    analogWrite(left_speed, leftPWM);
    analogWrite(right_speed, rightPWM);
    digitalWrite(right1, HIGH);
    digitalWrite(right2, LOW);
    digitalWrite(left1, HIGH);
    digitalWrite(left2, LOW);
  }

  lastLeft = currentLeft;
  lastRight = currentRight;
}

void loop() {
  irELS = digitalRead(capteur_leftasf);
  irLS = digitalRead(capteur_left);
  irMS = digitalRead(capteur_MID);
  irRS = digitalRead(capteur_right);
  irERS = digitalRead(capteur_rightasf);

  GetError();

  if (digitalRead(BOTNA)) i = 1;
  if (i == 1) PID();
}
