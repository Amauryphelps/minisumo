// H Bridge
const int IN1 = 7;
const int IN2 = 6;
const int IN3 = 5;
const int IN4 = 4;

// Joystick
int X_INPUT = A0;
int Y_INPUT = A1;
const int SW = 8;
int X_VALUE;
int Y_VALUE;

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode (X_INPUT, INPUT);
  pinMode (Y_INPUT, INPUT);
  pinMode (SW, INPUT_PULLUP);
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
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, HIGH);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, HIGH);
    }
    else if (X_VALUE >= 650) {
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, HIGH);
    }
    else if (X_VALUE <= 350) {
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, HIGH);
      digitalWrite (IN4, LOW);
    }
  }
    else if (Y_VALUE <= 350) {
      if ((X_VALUE <= 650)  &&  (X_VALUE >= 350)) {
      digitalWrite (IN1, HIGH);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, HIGH);
      digitalWrite (IN4, LOW);
    }
    else if (X_VALUE >= 650) {
      digitalWrite (IN1, HIGH);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, LOW);
    }
    else if (X_VALUE <= 350) {
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, HIGH);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, LOW);
    }
    }
    else if ((Y_VALUE <= 650)  &&  (Y_VALUE >= 350)) {
    if (X_VALUE >= 650) {
      digitalWrite (IN1, HIGH);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, HIGH);
    }
    else if (X_VALUE <= 350) {
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, HIGH);
      digitalWrite (IN3, HIGH);
      digitalWrite (IN4, LOW);
    }
    else if ((X_VALUE <= 650)  &&  (X_VALUE >= 350)) {
      digitalWrite (IN1, LOW);
      digitalWrite (IN2, LOW);
      digitalWrite (IN3, LOW);
      digitalWrite (IN4, LOW);
    }
  }
}
