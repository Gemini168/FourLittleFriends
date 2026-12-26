// Render the runtime layers directly to raw BGRA. One row per call to paint,
// so raised feet and frames seen edge-on keep their true height.
#include <stdio.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#include <stdlib.h>
#include <string.h>
#include "../project/render.h"
static u32 screen[2048*768];
static void row(int width,int height,int dark){
 paint(screen,width,height,width,0,0);
 for(int x=0;x<width*height;x++){
  u32 a=screen[x];screen[x]=a+mul8(dark?0xff202335:0xfff7f5ef,256-(a>>24));
 }
 fwrite(screen,4,width*height,stdout);
}
int main(int argc,char **argv){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 if(argc<5)return 1;
 int scale=atoi(argv[1]),dark=atoi(argv[2]),w=scale+scale/5,h=scale+scale/4;
 resetRoom(1920,1080,118,960,792);showNames=0;danceFX=0;
 for(int j=3;j+1<argc;j+=2){
  int kind=atoi(argv[j]);double sec=atof(argv[j+1]);
  now=t=sec;scene=kind;clearScene();
  for(int i=0;i<4;i++){
   beginDancer(i,(i+.5)*w,h-.051*scale,scale);
   if(kind==0){part(PART_ORIG,0,0,0,0,0);continue;}
   if(kind==1){naturalFeet(i);modelPose(i,0,0,0,1);continue;}
   double rhythm=(sec-(scene==19?.1:.041))*3.14159265*(scene==19?130:128)/60.;
   score(scene-17,sec);feetAt(i,sec,rhythm);
   if(scene==19)entrance(0,sec,rhythm);
   if(scene!=17||!specialPose(i,sec,rhythm))modelPose(i,sec,rhythm,0,0);
  }
  row(w*4,h,dark);
 }
}
