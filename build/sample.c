#include <stdio.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#include <stdlib.h>
#include <string.h>
#include "../project/render.h"
static u32 stage[2048*1152],mat[2048*1152];
static void snapshot(int w,int h,int dark){
 paint(stage,w,h,w,0,0);
 for(int x=0;x<w*h;x++){
  u32 a=stage[x];mat[x]=a+mul8(dark?0xff202233:0xfff6f2ed,256-(a>>24));
 }
 fwrite(mat,4,w*h,stdout);
}
int main(int argc,char **argv){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 int fps=120;
 for(int j=0;j<fps*2;j++){
  double a=(double)j/fps;
  double sec=2.264+a*.556;
  double beat=(sec-.041)*3.14159265*128/60.;
  clearScene();
  for(int k=0;k<2;k++){
   for(int i=0;i<2;i++){
    int size=350;
    beginDancer(i,i*400+200,365+k*392,size);
    scene=18;t=sec;
    score(1,sec);
    if(k==0)naturalFeet(i);else feetAt(i,sec,beat);
    modelPose(i,sec,beat,0,!k);
   }
  }
  snapshot(800,784,1);
 }
}
