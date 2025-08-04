const int LED1 = 2;
const int LED2 = 3;
const int button = 4;
int value = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
}

void ledRED() {
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, HIGH);
  delay(70);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  delay(70);
}
void ledBLUE() {
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, LOW);
  delay(70);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  delay(70);
}

void loop() {
  Serial.println("MANUAL");
  do {
    ledBLUE();
  } while (digitalRead(button) == HIGH);
  value = 1;
  while (digitalRead(button) == LOW);

  Serial.println("AUTOMATIC");
  do {
    ledRED();
  } while (digitalRead(button) == HIGH);
  value = 0;
  while (digitalRead(button) == LOW);
}
