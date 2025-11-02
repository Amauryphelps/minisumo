/*
  
  FORWARD RIGHT SENSOR
  digitalWrite (IN1, HIGH);
  digitalWrite (IN2, LOW);

  FORWARD LEFT SENSOR
  digitalWrite (IN3, LOW);
  digitalWrite (IN4, HIGH);

  BACKWARDS LEFT SENSOR
  digitalWrite (IN3, HIGH);
  digitalWrite (IN4, LOW);
*/

/**********************
******* H Bridge ******
***********************/
const int PWMA = 5;
const int AIN2 = A0;
const int AIN1 = A1;
const int STBY = A2;
const int BIN1 = A3;
const int BIN2 = A4;
const int PWMB = 6;

/*************************************/

void setup() {
  Serial.begin(19200);

// pines del motor
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);

// Habilita el módulo TB6612
  digitalWrite(STBY, HIGH);
}

void loop() {
  // analogWrite(3, 125);
  // analogWrite(9, 125);
  
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, HIGH);
  digitalWrite (BIN1, LOW);
  digitalWrite (BIN2, HIGH);
  delay(3000);
  digitalWrite (AIN1, HIGH);
  digitalWrite (AIN2, LOW);
  digitalWrite (BIN1, HIGH);
  digitalWrite (BIN2, LOW);
  delay(3000);
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, HIGH);
  digitalWrite (BIN1, HIGH);
  digitalWrite (BIN2, LOW);
  delay(3000);
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, LOW);
  digitalWrite (BIN1, LOW);
  digitalWrite (BIN2, LOW);
  delay(1000);

  // analogWrite(3, 255);
  // analogWrite(9, 255);
  
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, HIGH);
  digitalWrite (BIN1, LOW);
  digitalWrite (BIN2, HIGH);
  delay(3000);
  digitalWrite (AIN1, HIGH);
  digitalWrite (AIN2, LOW);
  digitalWrite (BIN1, HIGH);
  digitalWrite (BIN2, LOW);
  delay(3000);
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, HIGH);
  digitalWrite (BIN1, HIGH);
  digitalWrite (BIN2, LOW);
  delay(3000);
  digitalWrite (AIN1, LOW);
  digitalWrite (AIN2, LOW);
  digitalWrite (BIN1, LOW);
  digitalWrite (BIN2, LOW);
  delay(1000);
}