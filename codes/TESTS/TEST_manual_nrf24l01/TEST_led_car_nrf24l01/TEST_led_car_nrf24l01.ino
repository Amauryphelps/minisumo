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

//led de prueba para uso de datos recibidos
const int LED = 3;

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
  //declaración led
  pinMode(LED, OUTPUT);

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
    //reportamos por el puerto serial los datos recibidos
     Serial.print("Dato0= " );
     Serial.print(datos[0]);
     Serial.print(", ");
     Serial.print("Dato1= " );
     Serial.print(datos[1]);
     Serial.print(" ms, ");
     Serial.print("Dato2= " );
     Serial.println(datos[2]);
  }
  else {
    Serial.println("NO RADIO FOUND");
  }
  analogWrite(LED, (map(datos[0], 0, 1023, 0, 255)));
  delay(1);
}