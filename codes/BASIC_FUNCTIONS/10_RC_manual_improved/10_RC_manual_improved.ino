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

//-------------------------------------------

int BRK_LED = 3;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  // Habilita el módulo TB6612
  digitalWrite(STBY, HIGH);

  //inicializamos el puerto serie
  Serial.begin(9600); 

  //inicializamos el NRF24L01 
  radio.begin();
  
  //Abrimos el canal de Lectura
  radio.openReadingPipe(1, direccion);
  
  //empezamos a escuchar por el canal
  radio.startListening();

  pinMode(BRK_LED, OUTPUT);
}

void loop() {
  uint8_t numero_canal;
  if ( radio.available() ) {    
    //Leemos los datos y los guardamos en la variable datos[]
    radio.read(datos,sizeof(datos));
    //reportamos por el puerto serial los datos recibidos
    Serial.print("X = " );
    Serial.print(datos[0]);
    Serial.print(", " );
    Serial.print("Y = " );
    Serial.println(datos[1]);
  }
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
    }
    delay(1);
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
int BRK_LEVEL(int x, int y) {
  if (x > y)
    return abs(x);
  else {
    return abs(y);
  }
}