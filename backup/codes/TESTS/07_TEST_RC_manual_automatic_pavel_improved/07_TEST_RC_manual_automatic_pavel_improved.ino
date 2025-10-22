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
int SWValue = 0;
bool modo = 0;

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
  digitalWrite(STBY, HIGH);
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
  Serial.println(SWValue);
  lectura();
  if (modo)
    digitalWrite(BRK_LED, HIGH);
  else
    digitalWrite(BRK_LED, LOW);
}

void lectura() {
  // cambia el estado de 'SW'
  Serial.print("LECTURA  |");
  if (SWValue == 0) {
    Serial.print("  BOTON PRESIONADO  |");
    delay(10);
    if (SWValue == 0) {
      Serial.print("  BOTON SUPER PRESIONADO  |");
      modo = !modo;
      while(SWValue == 0) {
        uint8_t numero_canal;
        if ( radio.available() ){    
          //Leemos los datos y los guardamos en la variable datos[]
          radio.read(datos,sizeof(datos));
          SWValue = datos[2];
        }
      }
      Serial.println("  BOTON SOLTADO");
    }
  }
}