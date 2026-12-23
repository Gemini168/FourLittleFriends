// Render a wordless montage directly from the interactive scenes.
// No movie, soundtrack, screen capture or desktop surface is read.
#include <stdio.h>
#include <stdlib.h>
#include "../project/render.h"
#define WIDTH 1000
#define HEIGHT 412
static u32 room[WIDTH*HEIGHT],actors[WIDTH*HEIGHT],out[WIDTH*HEIGHT];
static void sequence(int kind,int from,int to){
 now=0;seed=71;showNames=0;showWords=0;autoPlay=0;
 resetRoom(WIDTH,640,194,500,350);play(kind,0,2);
 for(int i=0;i<to*5;i++){
  clearScene();stepFrame(1.0/125);
  if(i<from*5||i%5!=4)continue;
  if(scene!=kind||scene>=17)abort();
  paint(actors,WIDTH,HEIGHT,WIDTH,0,104);
  for(int p=0;p<WIDTH*HEIGHT;p++){
   u32 a=actors[p];out[p]=a+mul8(room[p],256-(a>>24));
  }
  if(fwrite(out,sizeof(u32),WIDTH*HEIGHT,stdout)!=WIDTH*HEIGHT)exit(1);
 }
}
int main(void){
 FILE *f=fopen("build/snow.raw","rb");
 if(!f||fread(room,4,WIDTH*HEIGHT,f)!=WIDTH*HEIGHT)return 2;
 fclose(f);
 sequence(7,102,224);  // finish the snowman and begin the snowball fight
 sequence(10,146,231); // jump for the bubbles
 sequence(16,14,75);   // fly a paper plane
 return 0;
}
