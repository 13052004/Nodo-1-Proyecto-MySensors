#define MY_NODE_ID 121
#define MY_RADIO_RF24 
#define MY_DEBUG 

#define MY_RF24_CHANNEL 115
#define MY_RF24_CS_PIN 9 //Arduino Nano RF 
#define MY_RF24_CE_PIN 10 //Arduino Nano RF

#include <MySensors.h> 
 
//variables especificas del nodo 
#define PIN_SWITCH 6
#define PIN_LED 3 

#define ID_SWITCH 1
#define ID_LED 2

//canal de comunicacion 
//(1. Sensor vinculado, 2.Que valores se comunican por el canal) 
MyMessage canal_com_switch(ID_SWITCH, V_STATUS); 
MyMessage canal_com_led(ID_LED, V_STATUS); 

bool estadoAnteriorSwitch = LOW; 
 
void presentation() { 
  sendSketchInfo("Nodo1MySensors","1.0");

  //Tengo 3 nodos. alarma, id_azul, id_verde. 
  present(ID_LED, S_BINARY) ; 
  present(ID_SWITCH, S_BINARY); 
} 
 
void setup() { 
  // put your setup code here, to run once: 
  pinMode(PIN_LED, OUTPUT); 
  pinMode(PIN_SWITCH, INPUT_PULLUP);

  canal_com_switch.set(LOW);
  send(canal_com_switch); 

  canal_com_led.set(LOW);
  send(canal_com_led);
 
} 
 
void loop() { 
  // put your main code here, to run repeatedly: 
 
  //Leemos estado actual switch: 
  bool estadoActualSwitch = digitalRead(PIN_SWITCH); 
 
  if (estadoActualSwitch == HIGH && estadoAnteriorSwitch == LOW) { 
    // Cambiar el estado del LED 
    digitalWrite(PIN_LED, HIGH); 
     
    // Enviar mensaje de estado del LED encendido 
    canal_com_led.set(HIGH); 
    send(canal_com_led); 
  }  
 
  // Si el interruptor se suelta, apagar el LED y enviar mensaje 
  if (estadoActualSwitch == LOW && estadoAnteriorSwitch == HIGH) { 
    digitalWrite(PIN_LED, LOW); 
 
    // Enviar mensaje de estado del LED apagado
    canal_com_led.set(LOW);
     send(canal_com_led); 
    //wait(1000);
  }

  // Actualizar el estado anterior del interruptor 
  estadoAnteriorSwitch = estadoActualSwitch; 
 
  // Esperar 1000ms antes de la siguiente lectura 
  wait(1000); 
 
} 

void receive(const MyMessage &message) { 
   int sensor_destino = message.getSensor();
   //Que tipo de valor  
   int tipo_valor = message.getType(); 
   if(sensor_destino != ID_LED) { 
    return;          
   }
   if(tipo_valor != V_STATUS) {
     return;  
   }
   //modificar el valor
   int nuevo_valor = message.getInt();
   digitalWrite(PIN_LED,nuevo_valor);
}

