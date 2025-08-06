volatile bool modo = LOW;
unsigned long lastInterruptTime = 0;
const int debounceDelay = 100;  // milisegundos
const int button = 2;
const int LED_ROJO = 3;
const int LED_AZUL = 4;

void setup() {
  Serial.begin(9600);
  pinMode(button, INPUT_PULLUP); // botón entre pin 2 y GND
  attachInterrupt(digitalPinToInterrupt(button), handleButtonPress, FALLING);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
}

void loop() {
  if (modo)
    led_rojo();
  else
    led_azul();
}

void handleButtonPress() {
  unsigned long currentTime = millis();
  if (currentTime - lastInterruptTime > debounceDelay) {
    modo = !modo;
    lastInterruptTime = currentTime;
  }
}

void led_rojo() {
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_ROJO, HIGH);
}
void led_azul() {
  digitalWrite(LED_AZUL, HIGH);
  digitalWrite(LED_ROJO, LOW);
}