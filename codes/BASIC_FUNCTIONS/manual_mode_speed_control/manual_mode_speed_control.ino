// H Bridge
const int PWMA = 3;
const int AIN2 = 6;
const int AIN1 = 7;
const int STBY = 2;
const int BIN1 = 5;
const int BIN2 = 4;
const int PWMB = 9;

// Joystick
int X_INPUT = A0;
int Y_INPUT = A1;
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

int mapX350() {
  return map(X_VALUE, 350, 0, 0, 255);
}
int mapY350() {
  return map(Y_VALUE, 350, 0, 0, 255);
}
int mapX650() {
  return map(X_VALUE, 650, 1023, 0, 255);
}
int mapY650() {
  return map(Y_VALUE, 650, 1023, 0, 255);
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
  // ***** NORTE *****
  if ((X_VALUE <= 350) && (Y_VALUE >= 350) && (Y_VALUE <= 650)) {
    movement(mapX350(), mapX350(), LOW, HIGH, HIGH, LOW);
  }
  // ***** NOROESTE *****
  else if ((X_VALUE <= 350) && (Y_VALUE <= 350)) {
    movement((mapX350() + mapY350())/2, (mapX350() + mapY350())/2, LOW, LOW, HIGH, LOW);
  }
  // ***** ESTE *****
  else if ((Y_VALUE <= 350) &&  (X_VALUE >= 350) && (X_VALUE <= 650) ) {
    movement(mapY350(), mapY350(), HIGH, LOW, HIGH, LOW);
  }
  // ***** SURESTE *****
  else if ((X_VALUE >= 650) && (Y_VALUE <= 350)) {
    movement((mapX650() + mapY350())/2, (mapX650() + mapY350())/2, LOW, LOW, LOW, HIGH);
  }
  // ***** SUR *****
  else if ((X_VALUE >= 650) && (Y_VALUE >= 350)&& (Y_VALUE <= 650) ) {
    movement(mapX650(), mapX650(), HIGH, LOW, LOW, HIGH);
  }
    // ***** SUROESTE *****
  else if ((X_VALUE >= 650) && (Y_VALUE >= 650)) {
    movement((mapX650() + mapY650())/2, (mapX650() + mapY650())/2, HIGH, LOW, LOW, LOW);
  }
  // ***** OESTE *****
  else if ((X_VALUE >= 350) && (X_VALUE <= 650) && (Y_VALUE >= 650)) {
    movement(mapY650(), mapY650(), LOW, HIGH, LOW, HIGH);
  }
  // ***** NOROESTE *****
  else if ((X_VALUE <= 350) && (Y_VALUE >= 650)) {
    movement((mapX350() + mapY650())/2, (mapX350() + mapY650())/2, LOW, HIGH, LOW, LOW);
  }
  else if ((X_VALUE >= 350) && (X_VALUE <= 650) && (Y_VALUE >= 350) && (Y_VALUE <= 650)) {
      movement(0, 0, LOW, LOW, LOW, LOW);
  }
}