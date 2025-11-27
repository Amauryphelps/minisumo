int buttonStatus = 0;
void setup() {
	pinMode(7, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  Serial.println(digitalRead(7));
  delay(10);
}
