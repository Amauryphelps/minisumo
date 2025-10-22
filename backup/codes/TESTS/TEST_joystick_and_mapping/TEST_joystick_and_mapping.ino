// ***** JOYSTICK *****
int X_INPUT = A0;
int Y_INPUT = A1;
int SWPin = 8;

// Variables
int x, y;

void setup() {
  Serial.begin(9600);
  pinMode(X_INPUT, INPUT);
  pinMode(Y_INPUT, INPUT);
  pinMode(SWPin, INPUT_PULLUP);
}

void loop() {
  x = analogRead(X_INPUT);
  x = map(x, 0, 1023, -512, 512);
  y = analogRead(Y_INPUT);
  y = map(y, 0, 1023, 512, -512);
  Serial.print("X: ");
  Serial.print(x);
  Serial.print(", Y: ");
  Serial.print(y);
  Serial.print(", SW: ");
  Serial.println(digitalRead(SWPin));
}
