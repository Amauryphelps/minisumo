int sensor1 = 3; // Sensor conectado al pin D2
int sensor2 = 7;
int value1, value2; // Variables para guardar los valores de los sensores
void setup() {
  pinMode(sensor1, INPUT); // Se declara el sensor como una entrada
  pinMode(sensor2, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600); // Comunicación serial
}
void loop() {
  value1=digitalRead(sensor1); // El sensor es leído como digital
  Serial.print("Sensor 1: "); //El valor se mostrara en el monitor serial
  Serial.print(value1); // Anotara el valor 0 si el sensor no detecta y 1 cuando detecta al oponente
  value2=digitalRead(sensor2); // El sensor es leído como digital
  Serial.print("   |    Sensor 2: "); //El valor se mostrara en el monitor serial
  Serial.println(value2); // Anotara el valor 0 si el sensor no detecta y 1 cuando detecta al oponente
  delay(1);
  if (value1 == 1 || value2 == 1) {
    digitalWrite(LED_BUILTIN, HIGH);
    }
  else {
    digitalWrite(LED_BUILTIN, LOW);
  }
}
