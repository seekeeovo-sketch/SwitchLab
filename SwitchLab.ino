// SwitchLab, ESP32 DevKitC V4. 10 ms per model step. No actuation beyond two LEDs.
#include <math.h>
struct State { double w,s; };
const State awake={0.9787520120572336,0.02124798794276638};
double sigmoid(double x){return 1/(1+exp(-8*x));}
State drift(State p,double a){return {sigmoid(.5-p.s)-p.w,sigmoid(.5-p.w+a)-p.s};}
State shift(State p,State k,double h){return {p.w+h*k.w,p.s+h*k.s};}
State stepRK(State p,double a){
 State k=drift(p,a),l=drift(shift(p,k,.005),a),m=drift(shift(p,l,.005),a),n=drift(shift(p,m,.01),a);
 return {p.w+.01*(k.w+2*l.w+2*m.w+n.w)/6,p.s+.01*(k.s+2*l.s+2*m.s+n.s)/6};
}
#ifndef HOST_TEST
State p=awake;
unsigned long tick=0,changed=0;
bool raw=false,held=false,running=false;
int strength=60,ticks=0;
void setup(){
 Serial.begin(115200);pinMode(25,OUTPUT);pinMode(26,OUTPUT);pinMode(27,INPUT_PULLUP);
 analogReadResolution(12);tick=millis();
}
void loop(){
 unsigned long now=millis();
 bool down=digitalRead(27)==LOW;
 if(down!=raw){raw=down;changed=now;}
 while(now-tick>=10){
  tick+=10;
  if(raw!=held && now-changed>=25){
   held=raw;
   if(held){
    long total=0;for(int i=0;i<16;i++)total+=analogRead(34);
    strength=20+int(round(80.0*total/(4095*16)));
    running=true;p=awake;ticks=0;
   }
  }
  if(running && (!held || ticks>=400)){
   Serial.printf("SL1,%d,%d,%.10f,%.10f\n",strength,ticks,p.w,p.s);
   running=false;
  }
  p=stepRK(p,running?strength*.01:0);
  if(running)ticks++;
  digitalWrite(25,p.w>=p.s);digitalWrite(26,p.s>p.w);
 }
}
#endif
