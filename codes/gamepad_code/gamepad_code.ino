// ***** RADIO *****
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

//Declaremos los pines CE y el CSN
#define CE_PIN 9
#define CSN_PIN 10

bool ok = false;
   
//Variable con la dirección del canal por donde se va a transmitir
byte direccion[5] ={'h', 'a', 'n', '0', '1'}; 

//creamos el objeto radio (NRF24L01)
RF24 radio(CE_PIN, CSN_PIN);

//vector con los datos a enviar
float datos[4];

// ***** LEDs *****
const int greenManual = 3;
const int yellowAuto = 4;

// ***** JOYSTICK MOVEMENT *****
int X_INPUT = A0;
int Y_INPUT = A1;
int SW = 7;

// ***** JOYSTICK BRAKES *****
int BR_SW = 8;

void setup() {
  //inicializamos el NRF24L01 
  radio.begin();
  //inicializamos el puerto serie
  Serial.begin(9600); 
  //Abrimos un canal de escritura
  radio.openWritingPipe(direccion);

  pinMode(greenManual, OUTPUT);
  pinMode(yellowAuto, OUTPUT);
  digitalWrite(greenManual, LOW);
  digitalWrite(yellowAuto, LOW);
  pinMode(X_INPUT, INPUT);
  pinMode(Y_INPUT, INPUT);
  pinMode(SW, INPUT_PULLUP);
  pinMode(BR_SW, INPUT_PULLUP);
}
 
void loop() { 
  //cargamos los datos de movimiento en la variable datos[]
  datos[0] = analogRead(X_INPUT);
  datos[0] = map(datos[0], 0, 1023, -255, 255);
  datos[1] = analogRead (Y_INPUT);
  datos[1] = map(datos[1], 0, 1023, 255, -255);
  datos[2] = digitalRead(SW); //1 = auto, 0 = manual
  //cargamos los datos de frenado en la variable también
  datos[3] = digitalRead(BR_SW);
  //enviamos los datos
  bool ok = radio.write(datos, sizeof(datos));
  //reportamos por el puerto serial los datos enviados 
  if(ok) {
     Serial.print("Datos enviados: X: "); 
     Serial.print(datos[0]); 
     Serial.print(" , Y: "); 
     Serial.print(datos[1]); 
     Serial.print(" , Modo: ");
     if (digitalRead(SW)) {
       Serial.print("Auto");
       digitalWrite(yellowAuto, HIGH);
       digitalWrite(greenManual, LOW);
     }
     else {
       Serial.print("Manual");
       digitalWrite(greenManual, HIGH);
       digitalWrite(yellowAuto, LOW);
     }
     Serial.print(datos[2]);
     Serial.print(", BR_SW: "); 
     Serial.println(datos[3]); 
  }
  delay(100);
}
 