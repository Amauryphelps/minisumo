#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

//Declaremos los pines CE y el CSN
#define CE_PIN 9
#define CSN_PIN 10

const int ENA = 3;
const int IN1 = 4;
const int IN2 = 5;
const int ENB = 8;
const int IN3 = 6;
const int IN4 = 7;

int X_MAP;
int Y_MAP;
int X_VALUE;
int Y_VALUE;

//Variable con la dirección del canal que se va a leer
byte direccion[5] ={'c','a','n','a','l'}; 

//creamos el objeto radio (NRF24L01)
RF24 radio(CE_PIN, CSN_PIN);

//vector para los datos recibidos
int datos[2];

void setup() {
  pinMode (ENA, OUTPUT);
  pinMode (IN1, OUTPUT);
  pinMode (IN2, OUTPUT);
  pinMode (ENB, OUTPUT);
  pinMode (IN3, OUTPUT);
  pinMode (IN4, OUTPUT);
  
  //inicializamos el NRF24L01 
  radio.begin();
  
  //inicializamos el puerto serie
  Serial.begin(9600); 
  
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
    //reportamos por el puerto serial los datos recibidos
    Serial.print("Dato X original= " );
    Serial.print(datos[0]);
    Serial.print(", " );
    Serial.print("Dato Y original= " );
    Serial.println(datos[1]);
  }
  if (datos[0] >= 158) {
        digitalWrite (IN1, HIGH);
        digitalWrite (IN2, LOW);
        digitalWrite (IN3, LOW);
        digitalWrite (IN4, HIGH);
        digitalWrite (ENA, HIGH);
        digitalWrite (ENB, HIGH);
  }
      else if (datos[0] <= 98) {
        digitalWrite (IN1, LOW);
        digitalWrite (IN2, HIGH);
        digitalWrite (IN3, HIGH);
        digitalWrite (IN4, LOW);
        digitalWrite (ENA, HIGH);
        digitalWrite (ENB, HIGH);
  }
  // else if (datos[0] >= 98  &&  datos[0] <= 158) {
  //     digitalWrite (IN1, LOW);
  //     digitalWrite (IN2, LOW);
  //     digitalWrite (IN3, LOW);
  //     digitalWrite (IN4, LOW);
  //     digitalWrite (ENA, LOW);
  //     digitalWrite (ENB, LOW);
  // }
}
 