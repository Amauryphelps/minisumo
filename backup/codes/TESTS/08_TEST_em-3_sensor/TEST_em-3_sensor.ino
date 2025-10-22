int Sensor = 2; // Sensor conectado al pin D2
int led = 4;
int value; // Variable para guardar el valor del sensor
void setup() {
  pinMode(Sensor, INPUT); // Se declara el sensor como una entrada
  pinMode(led, OUTPUT);
  Serial.begin(9600); // Comunicación serial
}
void loop() {
  value=digitalRead(Sensor); // El sensor es leído como digital
  Serial.print("Sensor: "); //El valor se mostrara en el monitor serial
  Serial.println(value); // Anotara el valor 0 si el sensor no detecta y 1 cuando detecta al oponente
  delay(1);
  if (value) {
    digitalWrite(led, HIGH);
    }
  else {
    digitalWrite(led, LOW);
  }
}
