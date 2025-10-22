/**********************
******* H Bridge ******
***********************/
const int AIN1 = 7;
const int AIN2 = 6;
const int BIN1 = 5;
const int BIN2 = 4;
const int PWMA = 3;
const int PWMB = 9;
const int STBY = 2;

/******************************
******* Ultrasonic sensor******
******************************/
int trigPin = 10;
int echoPin = 11;
int trigPin2 = 12;
int echoPin2 = 13;

long duration, cm; // Left sensor
long duration2, cm2; // Right sensor

void setup() {
  Serial.begin(9600);

// pines del motor
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  analogWrite(PWMA, 100);
  analogWrite(PWMB, 100);

// Habilita el módulo TB6612
  digitalWrite(STBY, HIGH);

// Pines del sensor ultrasónico 1
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
// Pines del sensor ultrasónico 2
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
}

void movement(int pwma, int pmwb, bool ain1, bool ain2, bool bin1, bool bin2) {
  analogWrite(PWMA, pwma);
  analogWrite(PWMB, pmwb);
  digitalWrite (AIN1, ain1);
  digitalWrite (AIN2, ain2);
  digitalWrite (BIN1, bin1);
  digitalWrite (BIN2, bin2);
}
void loop() {
 /***************************************
Envío de onda sonora para detectar objeto
*****************************************/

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
  
  if (cm < 30 && cm2 > 29) {
    movement(100, 100, LOW, HIGH, LOW, HIGH);
    Serial.println("0  |  1");
  }
  else if (cm > 29 && cm2 < 30) {
    movement(100, 100, HIGH, LOW, HIGH, LOW);
    Serial.println("1  |  0");
  }
  else if (cm < 30 && cm2 < 30) {
    movement(220, 220, LOW, HIGH, HIGH, LOW);
    Serial.println("1  |  1");
  }
  else {
    movement(75, 75, LOW, HIGH, LOW, HIGH);
    Serial.println("0  |  0");
  }
}