#include <Arduino.h>
#include <avr/pgmspace.h>
#include <math.h>
// LDA: 34 features, trained on 120 trials from session c25a8a73.
const float W[4][34] PROGMEM = {
{-4.503104910e+00f,7.769093813e+00f,-7.480456885e-01f,1.338846874e+00f,-1.795633121e+02f,-1.070026617e-01f,7.207903423e-01f,-2.775207121e+00f,1.809913371e+00f,5.302416791e+00f,-2.179419231e-01f,2.591654173e+00f,1.061508349e+00f,-3.329284091e+00f,-6.387431877e-01f,3.434115499e+00f,2.509789007e+01f,3.697223290e+02f,4.909389615e+00f,5.450006027e+00f,-1.516632845e+00f,-4.668001515e-01f,-5.086846079e+00f,-1.371161340e+00f,1.526824596e+00f,1.234174640e+00f,1.814896002e+00f,2.133542030e+00f,-1.050038907e+01f,-4.529703742e+00f,-5.781850841e+00f,3.728577375e+01f,-1.330272290e+01f,9.051279641e-02f},
{7.951061317e+00f,-2.879467499e+01f,-3.519454809e+00f,7.585494074e-01f,1.931534952e+02f,5.954101235e+00f,-5.298836066e-01f,2.730722006e+00f,-1.089168272e+01f,-1.060957762e+01f,4.410468639e-01f,5.342975373e+00f,-3.656273973e+00f,3.446715277e-01f,-4.205473708e+00f,2.530917470e+00f,-3.146169214e+01f,-1.040818539e+03f,-2.230045316e-01f,-1.477331456e+00f,6.590500865e-01f,2.316992685e+00f,4.099190964e+00f,-1.641924150e+00f,-5.006035797e+00f,-8.280743338e+00f,-1.201743988e+01f,-1.318083533e+01f,8.147951682e+00f,-1.013693050e+01f,-1.133616615e+01f,-1.180392836e+02f,-1.379250590e+00f,-5.263484383e-02f},
{1.037917495e+01f,7.277630271e+01f,2.767509298e+00f,-1.146083305e+01f,4.554891612e+02f,-4.333312251e-01f,1.452173762e+00f,3.208961263e+00f,-1.187404233e-01f,-4.720053719e+00f,-5.116795568e-01f,-3.457144680e+00f,5.289257101e+00f,4.444596358e+00f,1.407264696e+00f,-9.589410183e+00f,-2.503620740e+00f,-1.292053422e+03f,2.973406193e+00f,8.725123877e-01f,1.476219608e+00f,-2.946436684e+00f,3.143095752e+00f,8.659190348e+00f,4.384453144e+00f,2.196868435e+00f,4.274323205e-01f,-5.712071744e+00f,2.193807957e+00f,2.621243481e+01f,-1.471143857e+00f,4.672257040e+01f,3.397594976e+00f,9.631775663e-01f},
{-1.382713136e+01f,-5.175072153e+01f,1.499991200e+00f,9.363436767e+00f,-4.690793443e+02f,-5.413767349e+00f,-1.643080498e+00f,-3.164476148e+00f,9.200509777e+00f,1.002721455e+01f,2.885746160e-01f,-4.477484866e+00f,-2.694491477e+00f,-1.459983795e+00f,3.436952200e+00f,3.624377213e+00f,8.867422814e+00f,1.963149632e+03f,-7.659791276e+00f,-4.845186958e+00f,-6.186368494e-01f,1.096244150e+00f,-2.155440637e+00f,-5.646104859e+00f,-9.052419429e-01f,4.849700262e+00f,9.775111558e+00f,1.675936504e+01f,1.586294295e-01f,-1.154580057e+01f,1.858916084e+01f,3.403093947e+01f,1.128437852e+01f,-1.001055519e+00f}
};
const float B[4] PROGMEM = {-1.721818735e+01f,5.544864025e+00f,-1.128587298e+02f,1.082405893e+02f};

const uint16_t N=300;
uint16_t samples[N]; // reused for baseline and movement; 600 bytes
const char* labels[]={"ANULAR","INDICE","MEDIO","MENIQUE"};
void capture(uint16_t n){
  unsigned long start=millis();
  for(uint16_t i=0;i<n;i++){
    while(millis()-start < (unsigned long)i*10UL){}
    samples[i]=analogRead(A0);
  }
}
void sortSamples(uint16_t n){
  for(uint16_t i=1;i<n;i++){
    uint16_t v=samples[i]; int16_t j=i-1;
    while(j>=0 && samples[j]>v){samples[j+1]=samples[j];j--;}
    samples[j+1]=v;
  }
}
float norm(uint16_t v,float b){return (v-b)/b;}
void stats(uint16_t start,uint16_t n,float b,float &mean,float &sd){
  float sum=0,sq=0;
  for(uint16_t i=start;i<start+n;i++){float a=norm(samples[i],b);sum+=a;sq+=a*a;}
  mean=sum/n; float v=sq/n-mean*mean;sd=sqrt(v>0?v:0);
}
// Matches numpy.array_split, including unequal segment lengths.
void segment(uint8_t k,uint8_t groups,uint16_t &start,uint16_t &len){
  uint16_t q=N/groups,r=N%groups;
  start=k*q+(k<r?k:r);len=q+(k<r?1:0);
}
float quantile(float q,float b){
  float pos=q*(N-1);uint16_t i=(uint16_t)pos;
  float a=norm(samples[i],b),c=norm(samples[i+1],b);
  return a+(pos-i)*(c-a);
}
void features(float b,float *x){
  uint16_t imin=0,imax=0;float sumd=0,sqd=0,maxd=0;
  for(uint16_t i=0;i<N;i++){
    if(samples[i]<samples[imin])imin=i;
    if(samples[i]>samples[imax])imax=i;
    if(i){float d=norm(samples[i],b)-norm(samples[i-1],b);float ad=fabs(d);sumd+=ad;sqd+=d*d;if(ad>maxd)maxd=ad;}
  }
  x[0]=norm(samples[imin],b);x[1]=norm(samples[imax],b);
  stats(0,N,b,x[2],x[3]);x[4]=sumd/(N-1);x[5]=imin/(float)N;
  uint16_t start,len;float mean,sd;
  for(uint8_t k=0;k<3;k++){segment(k,3,start,len);stats(start,len,b,mean,sd);x[6+k]=mean;}
  x[9]=x[1]-x[0];x[10]=imax/(float)N;
  x[16]=maxd;x[17]=sqrt(sqd/(N-1));
  for(uint8_t k=0;k<10;k++){segment(k,10,start,len);stats(start,len,b,mean,sd);x[18+k]=mean;}
  for(uint8_t k=0;k<5;k++){segment(k,5,start,len);stats(start,len,b,mean,sd);x[28+k]=sd;}
  sortSamples(N);
  const float qs[]={.1f,.25f,.5f,.75f,.9f};
  for(uint8_t k=0;k<5;k++)x[11+k]=quantile(qs[k],b);
  x[33]=b;
}
void setup(){Serial.begin(115200);Serial.println(F("Random Bonsai V5 LDA"));Serial.println(F("R: nuevo ensayo"));}
void loop(){
  if(!Serial.available())return;char c=Serial.read();if(c!='R'&&c!='r')return;
  Serial.println(F("Mantenga el dedo recto"));delay(1000);
  capture(100);sortSamples(100);float b=(samples[49]+samples[50])/2.0f;
  if(b<=0){Serial.println(F("Baseline invalida"));return;}
  for(int i=3;i>0;i--){Serial.println(i);delay(1000);}
  Serial.println(F("FLEXIONA AHORA"));capture(N);
  float x[34],scores[4];unsigned long t=micros();features(b,x);unsigned long tf=micros()-t;
  t=micros();uint8_t best=0;
  for(uint8_t k=0;k<4;k++){
    scores[k]=pgm_read_float(&B[k]);
    for(uint8_t j=0;j<34;j++)scores[k]+=pgm_read_float(&W[k][j])*x[j];
    if(scores[k]>scores[best])best=k;
  }
  unsigned long ti=micros()-t;
  Serial.print(F("Prediccion: "));Serial.println(labels[best]);
  float sum=0,p[4];for(uint8_t k=0;k<4;k++){p[k]=exp(scores[k]-scores[best]);sum+=p[k];}
  for(uint8_t k=0;k<4;k++){Serial.print(labels[k]);Serial.print(F(": "));Serial.println(100*p[k]/sum,1);}
  Serial.print(F("ADC inicial: "));Serial.println(b);
  Serial.print(F("Extraccion (us): "));Serial.println(tf);
  Serial.print(F("Inferencia (us): "));Serial.println(ti);
  Serial.println(F("R: nuevo ensayo"));
}
