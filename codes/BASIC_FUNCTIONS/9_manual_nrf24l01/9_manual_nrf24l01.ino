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
float datos[3];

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

//-------------------------------------------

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
  delay(1);
}

void movement(int pwma, int pmwb, bool ain1, bool ain2, bool bin1, bool bin2) {
  analogWrite(PWMA, pwma);
  analogWrite(PWMB, pmwb);
  digitalWrite (AIN1, ain1);
  digitalWrite (AIN2, ain2);
  digitalWrite (BIN1, bin1);
  digitalWrite (BIN2, bin2);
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