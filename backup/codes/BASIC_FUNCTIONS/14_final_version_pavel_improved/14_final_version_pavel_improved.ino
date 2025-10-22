// ***** RADIO *****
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
float datos[4];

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
int X_VALUE;
int Y_VALUE;
int BRAKE_ON_OFF;
bool SWValue = 0;
bool battleMode = 0; //0 = manual, 1 = auto
bool turningAuto = 0;
//-------------------------------------------

// Brakes LED
int BRK_LED = 3;

//-------------------------------------------

// Ultrasonic sensor
int echoPin = 4;
int trigPin = 2;
int echoPin2 = 7;
int trigPin2 = 8;
long duration, cm;
long duration2, cm2;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  // Habilita el módulo TB6612
  digitalWrite(STBY, LOW);
  // LED Frenos
  pinMode(BRK_LED, OUTPUT);

  // Pines del sensor ultrasónico 1
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Pines del sensor ultrasónico 2
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  //inicializamos el puerto serie
  Serial.begin(9600); 

  //inicializamos el NRF24L01 
  radio.begin();
  
  //Abrimos el canal de Lectura
  radio.openReadingPipe(1, direccion);
  
  //empezamos a escuchar por el canal
  radio.startListening();
}

void loop() {
  uint8_t numero_canal;
  if ( radio.available() ){    
    //Leemos los datos y los guardamos en la variable datos[]
    radio.read(datos,sizeof(datos));
    SWValue = datos[2];
  }
  lectura();
  if (battleMode)
    manual();
  else
    automatic();
}

void manual() {
  // Value reading
  X_VALUE = datos[0];
  Y_VALUE = datos[1];
  BRAKE_ON_OFF = datos[3];

  // Value displaying
  Serial.print("X: ");
  Serial.print(X_VALUE);
  Serial.print(", Y: ");
  Serial.print(Y_VALUE);
  Serial.print(", BRAKES: ");
  // ***** FRENO ACTIVADO *****
  if (BRAKE_ON_OFF == 0) {
    Serial.print("ON, LEVEL: ");
    Serial.print(BRK_LEVEL(X_VALUE, Y_VALUE));
    Serial.println("/255");
  }
  else {
    Serial.println("OFF");
  }

  if (BRAKE_ON_OFF == 0) {
    movement(BRK_LEVEL(X_VALUE, Y_VALUE), BRK_LEVEL(X_VALUE, Y_VALUE), HIGH, HIGH, HIGH, HIGH);
    analogWrite(BRK_LED, BRK_LEVEL(X_VALUE, Y_VALUE));
  }
  else {
    analogWrite(BRK_LED, 0);
    //Conditional controls
    // ***** NORTE / SUR *****
    if ((X_VALUE >= -75 && X_VALUE <= 75) && (Y_VALUE <= -75 || Y_VALUE >= 75)) {
      if (Y_VALUE > 0) {
        movement(Y_VALUE, Y_VALUE, LOW, HIGH, HIGH, LOW);
      }
      else {
        Y_VALUE *= -1;
        movement(Y_VALUE, Y_VALUE, HIGH, LOW, LOW, HIGH);
      }
    }
    // ***** ESTE / OESTE *****
    else if ((X_VALUE <= -75 || X_VALUE >= 75) && (Y_VALUE >= -75 && Y_VALUE <= 75)) {
      if (X_VALUE > 0) {
        movement(X_VALUE, X_VALUE, HIGH, LOW, HIGH, LOW);
      }
      else {
        X_VALUE *= -1;
        movement(X_VALUE, X_VALUE, LOW, HIGH, LOW, HIGH);
      }
    }
    // ***** NORESTE / NOROESTE *****
    else if ((X_VALUE <= -53 || X_VALUE >= 53) && Y_VALUE >= 53) {
      if (X_VALUE > 0) {
        movement(X_VALUE, X_VALUE, LOW, LOW, HIGH, LOW);
      }
      else {
        X_VALUE *= -1;
        movement(X_VALUE, X_VALUE, LOW, HIGH, LOW, LOW);
      }
    }
    // ***** SURESTE / SUROESTE *****
    else if ((X_VALUE <= -53 || X_VALUE >= 53) && Y_VALUE <= -53) {
      if (X_VALUE > 0) {
        movement(X_VALUE, X_VALUE, LOW, LOW, LOW, HIGH);
      }
      else {
        X_VALUE *= -1;
        movement(X_VALUE, X_VALUE, HIGH, LOW, LOW, LOW);
      }
    }
    // ***** APAGADO *****
    else {
        movement(0, 0, LOW, LOW, LOW, LOW);
        digitalWrite(STBY, LOW);
    }
    delay(1);
  }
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
    turningAuto = 0;
    movement(100, 100, HIGH, LOW, HIGH, LOW);
    Serial.println("0  |  1");
  }
  else if (cm > 29 && cm2 < 30) {
    turningAuto = 1;
    movement(100, 100, LOW, HIGH, LOW, HIGH);
    Serial.println("1  |  0");
  }
  else if (cm < 30 && cm2 < 30) {
    movement(220, 220, LOW, HIGH, HIGH, LOW);
    Serial.println("1  |  1");
  }
  else {
    if (turningAuto == 0) {
      movement(75, 75, HIGH, LOW, HIGH, LOW);
      Serial.println("0  |  0");
    }
    else {
      movement(75, 75, LOW, HIGH, LOW, HIGH);
      Serial.println("0  |  0");
    }
  }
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

int BRK_LEVEL(int x, int y) {
  if (x > y)
    return abs(x);
  else {
    return abs(y);
  }
}

void lectura() {
  // cambia el estado de 'SW'
  if (!SWValue) {
    delay(10);
    if (!SWValue) {
      battleMode = !battleMode;
      while(!SWValue) {
        uint8_t numero_canal;
        if ( radio.available() ){    
          //Leemos los datos y los guardamos en la variable datos[]
          radio.read(datos,sizeof(datos));
          SWValue = datos[2];
        }
      }
    }
  }
}