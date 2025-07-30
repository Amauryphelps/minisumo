// H Bridge
const int IN1 = 7;
const int IN2 = 6;
const int IN3 = 5;
const int IN4 = 4;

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
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode (X_INPUT, INPUT);
  pinMode (Y_INPUT, INPUT);
  pinMode (SW, INPUT_PULLUP);
  digitalWrite(SW, HIGH);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
}

void attack(int value) {
  do {
    if (battleMode == 0) {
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
      digitalWrite(trigPin2, LOW);
      delayMicroseconds(5);
      digitalWrite(trigPin2, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin2, LOW);
      pinMode(echoPin2, INPUT);
      duration2 = pulseIn(echoPin2, HIGH);
      cm2 = (duration2/2) / 29.1;
      Serial.println(cm2);

      if (cm < 20 && cm2 > 19) {
        digitalWrite (IN1, HIGH);
        digitalWrite (IN2, LOW);
        digitalWrite (IN3, LOW);
        digitalWrite (IN4, HIGH);
      }
      else if (cm > 19 && cm2 < 20) {
        digitalWrite (IN1, LOW);
        digitalWrite (IN2, HIGH);
        digitalWrite (IN3, HIGH);
        digitalWrite (IN4, LOW);
      }
      else if (cm < 20 && cm2 < 20) {
        digitalWrite (IN1, LOW);
        digitalWrite (IN2, HIGH);
        digitalWrite (IN3, LOW);
        digitalWrite (IN4, HIGH);
      }
      else {
        digitalWrite (IN1, HIGH);
        digitalWrite (IN2, LOW);
        digitalWrite (IN3, LOW);
        digitalWrite (IN4, HIGH);
      }
    }
    else {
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
  } while (digitalRead(SW) == value);
}
void loop() {
  // Look for near objects
  Serial.print("Valor del pulsador: ");
  Serial.println(SWValue);
  attack(SWValue);
  !SWValue;
}
