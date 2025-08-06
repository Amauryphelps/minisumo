//LED
int LED1 = 12;
int LED2 = 13;

// Ultrasonic sensor
int trigPin = 2;
int echoPin = 3;
int trigPin2 = 5;
int echoPin2 = 4;

long duration, cm; // Left sensor
long duration2, cm2; // Right sensor

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
}

void loop() {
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
  delayMicroseconds(5);
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  pinMode(echoPin2, INPUT);
  duration2 = pulseIn(echoPin2, HIGH);
  cm2 = (duration2/2) / 29.1;
  Serial.println(cm2);
  delayMicroseconds(5);

  if (cm < 20 && cm2 > 19) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
    Serial.println("1  |  0");
  }
  else if (cm > 19 && cm2 < 20) {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, HIGH);
    Serial.println("0  |  1");
  }
  else if (cm < 20 && cm2 < 20) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    Serial.println("1  |  1");
  }
  else {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    Serial.println("0  |  0");
  }
}
