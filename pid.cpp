const int sensorPins[5] = {13, 12, 14, 27, 26}; 
int sensorValues[5];

const int motorA1 = 18;
const int motorA2 = 19;
const int motorB1 = 21;
const int motorB2 = 22;

float Kp = 20.0;  
float Ki = 0.0;   
float Kd = 5.0;   

int lastError = 0;
int integral = 0;
int baseSpeed = 150; 

void setup() {
  for(int i=0; i<5; i++) pinMode(sensorPins[i], INPUT);
  pinMode(motorA1, OUTPUT); pinMode(motorA2, OUTPUT);
  pinMode(motorB1, OUTPUT); pinMode(motorB2, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int error = calculateError();
  
  int P = error;
  integral += error;
  int D = error - lastError;
  
  int motorSpeed = (Kp * P) + (Ki * integral) + (Kd * D);
  lastError = error;

  int leftSpeed = baseSpeed + motorSpeed;
  int rightSpeed = baseSpeed - motorSpeed;

  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  moveMotors(leftSpeed, rightSpeed);
}

int calculateError() {
  for(int i=0; i<5; i++) sensorValues[i] = digitalRead(sensorPins[i]);

  if (sensorValues[0]==0 && sensorValues[1]==0 && sensorValues[2]==0 && sensorValues[3]==0 && sensorValues[4]==1) return 4;
  if (sensorValues[0]==0 && sensorValues[1]==0 && sensorValues[2]==0 && sensorValues[3]==1 && sensorValues[4]==1) return 3;
  if (sensorValues[0]==0 && sensorValues[1]==0 && sensorValues[2]==0 && sensorValues[3]==1 && sensorValues[4]==0) return 2;
  if (sensorValues[0]==0 && sensorValues[1]==0 && sensorValues[2]==1 && sensorValues[3]==1 && sensorValues[4]==0) return 1;
  if (sensorValues[0]==0 && sensorValues[1]==0 && sensorValues[2]==1 && sensorValues[3]==0 && sensorValues[4]==0) return 0;
  if (sensorValues[0]==0 && sensorValues[1]==1 && sensorValues[2]==1 && sensorValues[3]==0 && sensorValues[4]==0) return -1;
  if (sensorValues[0]==0 && sensorValues[1]==1 && sensorValues[2]==0 && sensorValues[3]==0 && sensorValues[4]==0) return -2;
  if (sensorValues[0]==1 && sensorValues[1]==1 && sensorValues[2]==0 && sensorValues[3]==0 && sensorValues[4]==0) return -3;
  if (sensorValues[0]==1 && sensorValues[1]==0 && sensorValues[2]==0 && sensorValues[3]==0 && sensorValues[4]==0) return -4;
  
  return lastError; 

void moveMotors(int left, int right) {
  analogWrite(motorA1, left);
  digitalWrite(motorA2, LOW);
  analogWrite(motorB1, right);
  digitalWrite(motorB2, LOW);
}