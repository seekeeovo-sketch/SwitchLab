#define HOST_TEST
#include "SwitchLab.ino"
#include <cstdio>
int main(){
 for(int a=20;a<=100;a++){
  State p=awake;
  for(int n=0;n<=400;n++){
   printf("%d,%d,%.15f,%.15f\n",a,n,p.w,p.s);
   p=stepRK(p,a*.01);
  }
 }
}
