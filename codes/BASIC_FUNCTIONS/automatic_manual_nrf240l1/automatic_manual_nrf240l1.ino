#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

//Declaremos los pines CE y el CSN
#define CE_PIN 9
#define CSN_PIN 10

//Variable con la dirección del canal que se va a leer
byte direccion[5] ={'c','a','n','a','l'}; 

//creamos el objeto radio (NRF24L01)
RF24 radio(CE_PIN, CSN_PIN);

//vector para los datos recibidos
int datos[2];

// H Bridge
const int PWMA = 5;
const int AIN2 = A0;
const int AIN1 = A1;
const int STBY = A2;
const int BIN1 = A3;
const int BIN2 = A4;
const int PWMB = 6;

//-------------------------------------------

// Joystick
int X_INPUT = A4;
int Y_INPUT = A5;
const int SW = 8;
bool SWValue = 0;
int X_VALUE;
int Y_VALUE;

//-------------------------------------------

// Ultrasonic sensor
int trigPin = 3;
int echoPin = 4;
int trigPin2 = 7;
int echoPin2 = 8;

long duration, cm;
long duration2, cm2;

//-------------------------------------------

// Battle modes
int battleMode = 0; // 0 = automatic, 1 = RC

void setup() {
  Serial.begin(9600);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  // Habilita el módulo TB6612
  digitalWrite(STBY, HIGH);

// pines del Joystick  
  pinMode (X_INPUT, INPUT);
  pinMode (Y_INPUT, INPUT);
  pinMode (SW, INPUT_PULLUP);

// Pines del sensor ultrasónico 1
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Pines del sensor ultrasónico 2
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  //inicializamos el NRF24L01 
  radio.begin();
  
  //inicializamos el puerto serie
  Serial.begin(9600); 
  
  //Abrimos el canal de Lectura
  radio.openReadingPipe(1, direccion);
  
  //empezamos a escuchar por el canal
  radio.startListening();
}

void manual() {
  Serial.print("MANUAL");
  // Value reading
  X_VALUE = analogRead (X_INPUT);
  Y_VALUE = analogRead (Y_INPUT);

  // Value displaying
  Serial.print("X: ");
  Serial.print(X_VALUE);
  Serial.print(", Y: ");
  Serial.println(Y_VALUE);

  //Conditional controls
  // ***** NORTE *****
  if ((X_VALUE <= 350) && (Y_VALUE >= 350) && (Y_VALUE <= 650)) {
    movement(mapX350(), mapX350(), LOW, HIGH, HIGH, LOW);
  }
  // ***** NOROESTE *****
  else if ((X_VALUE <= 350) && (Y_VALUE <= 350)) {
    movement((mapX350() + mapY350())/2, (mapX350() + mapY350())/2, LOW, LOW, HIGH, LOW);
  }
  // ***** ESTE *****
  else if ((Y_VALUE <= 350) &&  (X_VALUE >= 350) && (X_VALUE <= 650) ) {
    movement(mapY350(), mapY350(), HIGH, LOW, HIGH, LOW);
  }
  // ***** SURESTE *****
  else if ((X_VALUE >= 650) && (Y_VALUE <= 350)) {
    movement((mapX650() + mapY350())/2, (mapX650() + mapY350())/2, LOW, LOW, LOW, HIGH);
  }
  // ***** SUR *****
  else if ((X_VALUE >= 650) && (Y_VALUE >= 350)&& (Y_VALUE <= 650) ) {
    movement(mapX650(), mapX650(), HIGH, LOW, LOW, HIGH);
  }
    // ***** SUROESTE *****
  else if ((X_VALUE >= 650) && (Y_VALUE >= 650)) {
    movement((mapX650() + mapY650())/2, (mapX650() + mapY650())/2, HIGH, LOW, LOW, LOW);
  }
  // ***** OESTE *****
  else if ((X_VALUE >= 350) && (X_VALUE <= 650) && (Y_VALUE >= 650)) {
    movement(mapY650(), mapY650(), LOW, HIGH, LOW, HIGH);
  }
  // ***** NOROESTE *****
  else if ((X_VALUE <= 350) && (Y_VALUE >= 650)) {
    movement((mapX350() + mapY650())/2, (mapX350() + mapY650())/2, LOW, HIGH, LOW, LOW);
  }
  // ***** APAGADO *****
  else if ((X_VALUE >= 350) && (X_VALUE <= 650) && (Y_VALUE >= 350) && (Y_VALUE <= 650)) {
      movement(0, 0, LOW, LOW, LOW, LOW);
  }
}

int mapX350() {
  return map(X_VALUE, 350, 0, 0, 255);
}
int mapY350() {
  return map(Y_VALUE, 350, 0, 0, 255);
}
int mapX650() {
  return map(X_VALUE, 650, 1023, 0, 255);
}
int mapY650() {
  return map(Y_VALUE, 650, 1023, 0, 255);
}

void automatic() {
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
  
  if (cm < 30 && cm2 > 29) {
    movement(100, 100, LOW, HIGH, LOW, HIGH);
    Serial.println("0  |  1");
  }
  else if (cm > 29 && cm2 < 30) {
    movement(100, 100, HIGH, LOW, HIGH, LOW);
    Serial.println("1  |  0");
  }
  else if (cm < 30 && cm2 < 30) {
    movement(220, 220, LOW, HIGH, HIGH, LOW);
    Serial.println("1  |  1");
  }
  else {
    movement(75, 75, LOW, HIGH, LOW, HIGH);
    Serial.println("0  |  0");
  }
}

void movement(int pwma, int pmwb, bool ain1, bool ain2, bool bin1, bool bin2) {
  analogWrite(PWMA, pwma);
  analogWrite(PWMB, pmwb);
  digitalWrite (AIN1, ain1);
  digitalWrite (AIN2, ain2);
  digitalWrite (BIN1, bin1);
  digitalWrite (BIN2, bin2);
}

void lectura() {
  // cambia el estado de 'SW'
  if (!digitalRead(SW)) {
    delay(10);
    if (!digitalRead(SW)) {
      SWValue = !SWValue;
      while(!digitalRead(SW));
    }
  }
}

void loop() {
  uint8_t numero_canal;
  if ( radio.available() ){    
    //Leemos los datos y los guardamos en la variable datos[]
    radio.read(datos,sizeof(datos));
    //reportamos por el puerto serial los datos recibidos
    Serial.print("X = " );
    Serial.print(datos[0]);
    Serial.print(", " );
    Serial.print("Y = " );
    Serial.println(datos[1]);
    SWValue = datos[2];
  }
  lectura();
  if (SWValue)
    automatic();
  else
    manual();
}
