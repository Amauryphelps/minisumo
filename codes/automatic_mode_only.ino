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
const int AIN1 = 7;
const int AIN2 = 6;
const int BIN1 = 5;
const int BIN2 = 4;
const int PWMA = 3;
const int PWMB = 9;
const int STBY = 4;


/**********************
******* Joystick ******
***********************/
// Pines de conexión
const int X_INPUT = A0;
const int Y_INPUT = A1;
const int SW = 8;
// Lectura de valores
bool SWValue;
int X_VALUE;
int Y_VALUE;

/******************************
******* Ultrasonic sensor******
******************************/
int trigPin = 10;
int echoPin = 11;
int trigPin2 = 12;
int echoPin2 = 13;

long duration, cm; // Left sensor
long duration2, cm2; // Right sensor

*************************************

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

// pines del Joystick  
  pinMode (X_INPUT, INPUT);
  pinMode (Y_INPUT, INPUT);
  pinMode (SW, INPUT_PULLUP);

// Pines del sensor ultrasónico 1
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
// Pines del sensor ultrasónico 2
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
}

void loop() {
 /******************************
Envío de onda sonora para deteectar objeto
******************************/
/*
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  pinMode(echoPin, INPUT);
  duration = pulseIn(echoPin, HIGH);
  cm = (duration/2) / 29.1;
  Serial.print("LEFT: ");
  Serial.print(cm);
  Serial.print("cm   |   RIGHT: ");
  delayMicroseconds(5);
  
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  pinMode(echoPin2, INPUT);
  duration2 = pulseIn(echoPin2, HIGH);
  cm2 = (duration2/2) / 29.1;
  Serial.println(cm2);
  delayMicroseconds(5);
*/
  analogWrite(3, 125);
  analogWrite(9, 125);
  
  if (cm < 20 && cm2 > 19) {
    digitalWrite (AIN1, LOW);
    digitalWrite (AIN2, HIGH);
    digitalWrite (BIN1, LOW);
    digitalWrite (BIN2, HIGH);
  }
  else if (cm > 19 && cm2 < 20) {
    digitalWrite (AIN1, HIGH);
    digitalWrite (AIN2, LOW);
    digitalWrite (BIN1, HIGH);
    digitalWrite (BIN2, LOW);
  }
  else if (cm < 20 && cm2 < 20) {
    digitalWrite (AIN1, HIGH);
    digitalWrite (AIN2, LOW);
    digitalWrite (BIN1, LOW);
    digitalWrite (BIN2, HIGH);
  }
  else {
    digitalWrite (AIN1, LOW);
    digitalWrite (AIN2, HIGH);
    digitalWrite (BIN1, LOW);
    digitalWrite (BIN2, HIGH);
  }
  delay(1000);
}
