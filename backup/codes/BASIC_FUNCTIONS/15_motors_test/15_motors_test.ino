// H Bridge
const int PWMA = 5;
const int AIN2 = A0;
const int AIN1 = A1;
const int STBY = A2;
const int BIN1 = A3;
const int BIN2 = A4;
const int PWMB = 6;

//-------------------------------------------

void setup() {
  // put your setup code here, to run once:
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  // Habilita el módulo TB6612
  digitalWrite(STBY, LOW);
  //inicializamos el puerto serie
  Serial.begin(9600); 
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(STBY, LOW);
  Serial.println("UP");
  movement(200, 200, LOW, HIGH, HIGH, LOW);
  delay(2000);
  Serial.println("DOWN");
  movement(200, 200, HIGH, LOW, LOW, HIGH);
  delay(2000);
  Serial.println("STOP");
  movement(0, 0, LOW, LOW, LOW, LOW);
  digitalWrite(STBY, LOW);
  delay(2000);
}

void movement(int pwma, int pmwb, bool ain1, bool ain2, bool bin1, bool bin2) {
  analogWrite(PWMA, pwma);
  analogWrite(PWMB, pmwb);
  digitalWrite(AIN1, ain1);
  digitalWrite(AIN2, ain2);
  digitalWrite(BIN1, bin1);
  digitalWrite(BIN2, bin2);
  digitalWrite(STBY, HIGH);
}