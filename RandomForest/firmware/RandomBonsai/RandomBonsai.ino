#include "bonsai_model.h"
// Sensor on A0, same divider and placement as during training.
// Send R from serial monitor to start a 3-second measurement.
void setup(){ Serial.begin(115200); Serial.println(F("Send R to record a 3 s trial")); }
void loop(){
 if(!Serial.available()) return;
 char c=Serial.read(); if(c!='R' && c!='r') return;
 uint16_t lo=1023,hi=0,prev=0,step=0,n=0;
 uint32_t sum=0,var=0;
 Serial.println(F("MOVE NOW"));
 unsigned long start=millis();
 while(millis()-start<3000){
   unsigned long tick=millis();
   uint16_t a=analogRead(A0);
   if(a<lo)lo=a; if(a>hi)hi=a;
   if(n){uint16_t d=a>prev?a-prev:prev-a; var+=d; if(d>step)step=d;}
   prev=a;sum+=a;n++;
   while(millis()-tick<10){}
 }
 if(!n)return;
 uint32_t x[6]={lo,hi,(uint32_t)(hi-lo),sum/n,var,step};
 Serial.print(F("Prediccion: "));
 switch(predictBonsai(x)){
 case 0:Serial.println(F("ANULAR"));break;
 case 1:Serial.println(F("INDICE"));break;
 case 2:Serial.println(F("MEDIO"));break;
 case 3:Serial.println(F("MENIQUE"));break;
 default:Serial.println(F("REPOSO"));break;
 }
 Serial.println(F("Send R for next trial"));
}
