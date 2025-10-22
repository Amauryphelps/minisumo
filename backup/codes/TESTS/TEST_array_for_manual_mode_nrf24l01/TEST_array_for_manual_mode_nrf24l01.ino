// H Bridge
const int PWMA = 5;
const int AIN2 = A0;
const int AIN1 = A1;
const int STBY = A2;
const int BIN1 = A3;
const int BIN2 = 4;
const int PWMB = 6;

// Joystick
int X_INPUT = A4;
int Y_INPUT = A5;
const int SW = 8;
int X_VALUE;
int Y_VALUE;

void setup() {
  Serial.begin(9600);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  analogWrite(PWMA, 200);
  analogWrite(PWMB, 200);

  pinMode (X_INPUT, INPUT);
  pinMode (Y_INPUT, INPUT);
  pinMode (SW, INPUT_PULLUP);
  digitalWrite(STBY, HIGH);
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