// H Bridge
const int PWMA = 3;
const int AIN2 = 6;
const int AIN1 = 7;
const int STBY = 2;
const int BIN1 = 5;
const int BIN2 = 4;
const int PWMB = 9;

//-------------------------------------------

// Joystick
int X_INPUT = A0;
int Y_INPUT = A1;
const int SW = 8;
int SWValue;
int X_VALUE;
int Y_VALUE;

//-------------------------------------------

// Ultrasonic sensor
int trigPin = 10;
int echoPin = 11;
int trigPin2 = 12;
int echoPin2 = 13;

long duration, cm;
long duration2, cm2;

//-------------------------------------------

// Battle modes
int battleMode = 0; // 0 = automatic, 1 = RC

void setup() {
  Serial.begin(9600);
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

void manual() {
  // Value reading
  X_VALUE = analogRead (X_INPUT);
  Y_VALUE = analogRead (Y_INPUT);

  // Value displaying
  Serial.print("X: ");
  Serial.print(X_VALUE);
  Serial.print(", Y: ");
  Serial.println(Y_VALUE);

  //Conditional controls
  if (Y_VALUE >= 650) {
    if ((X_VALUE <= 650)  &&  (X_VALUE >= 350)) {
      movement(200, 200, LOW, HIGH, LOW, HIGH);
    }
    else if (X_VALUE >= 650) {
      movement(200, 200, LOW, LOW, LOW, HIGH);
    }
    else if (X_VALUE <= 350) {
      movement(200, 200, LOW, LOW, HIGH, LOW);
    }
  }
  else if (Y_VALUE <= 350) {
    if ((X_VALUE <= 650)  &&  (X_VALUE >= 350)) {
      movement(200, 200, HIGH, LOW, HIGH, LOW);
    }
    else if (X_VALUE >= 650) {
      movement(200, 200, HIGH, LOW, LOW, LOW);
    }
    else if (X_VALUE <= 350) {
      movement(200, 200, LOW, HIGH, LOW, LOW);
    }
  }
  else if ((Y_VALUE <= 650)  &&  (Y_VALUE >= 350)) {
    if (X_VALUE >= 650) {
      movement(200, 200, HIGH, LOW, LOW, HIGH);
    }
    else if (X_VALUE <= 350) {
      movement(200, 200, LOW, HIGH, HIGH, LOW);
    }
    else if ((X_VALUE <= 650)  &&  (X_VALUE >= 350)) {
      movement(200, 200, LOW, LOW, LOW, LOW);
    }
  }
}

void automatic() {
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

void movement(int pwma, int pmwb, bool ain1, bool ain2, bool bin1, bool bin2) {
  analogWrite(PWMA, pwma);
  analogWrite(PWMB, pmwb);
  digitalWrite (AIN1, ain1);
  digitalWrite (AIN2, ain2);
  digitalWrite (BIN1, bin1);
  digitalWrite (BIN2, bin2);
}

void lectura() {
  // cambia el estado de 'SWValue'
  if (!digitalRead(SW)) {
    delay(10);
    if (!digitalRead(SW)) {
      while(!digitalRead(SW));
      SWValue = !SWValue;
      Serial.print("CAMBIO a: ");
      Serial.println(SWValue);
    }
  }
}

void loop() {
  lectura();
  if (SW)
    manual();
  else
    automatic();
}