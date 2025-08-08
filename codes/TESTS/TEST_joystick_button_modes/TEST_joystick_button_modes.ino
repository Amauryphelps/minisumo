bool modo = 0;
const int boton = 2;
const int LED_ROJO = 3;
const int LED_AZUL = 4;

void setup() {
  Serial.begin(9600);
  pinMode(boton, INPUT_PULLUP);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
}

void lectura() {
  // cambia el estado de 'modo'
  if (!digitalRead(boton)) {
    Serial.print("Alguien apretó el botón.");
    delay(10);
    if (!digitalRead(boton)) {
      Serial.print(" Parece que insiste.");
      Serial.println("Cambiaré el estado de modo a: ");
      modo = !modo;
      Serial.println("Ahora esperaré hasta que lo suelte.");
      while(!digitalRead(boton));
      Serial.println(modo);
    }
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

void loop() {
  lectura();
  if (modo)
    led_rojo();
  else
    led_azul();
}