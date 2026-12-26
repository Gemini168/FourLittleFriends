// Windows command-line export. The same engine and BGRA painter as desktop.c.
// Use a binary pipe (e.g. subprocess.Popen), never PowerShell text redirection.
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>
#include "render.h"
static u32 frame[4096*2160];
int main(int argc,char **argv){
 if(argc<8){
  fprintf(stderr,"video SCENE(0=medley,17..20=single) START COUNT FPS WIDTH HEIGHT PET_SIZE [BG_RGB(-=transparent) NAMES FX ONLY_PET(0..3) BASE_Y]\n");
  return 2;
 }
 int kind=atoi(argv[1]),n=atoi(argv[3]),w=atoi(argv[5]),h=atoi(argv[6]),scale=atoi(argv[7]);
 double at=atof(argv[2]),fps=atof(argv[4]);
 if(w<4||h<4||w>4096||h>2160||scale<10||scale>1300||fps<=0||at<0||n<1||(kind&&(kind<17||kind>20)))return 2;
 u32 bg=argc<9?0xfff9f5ef:argv[8][0]=='-'?0:0xff000000u|(u32)strtoul(argv[8],0,16);
 showNames=argc>9&&atoi(argv[9]);danceFX=argc>10&&atoi(argv[10]);
 int single=argc>11?atoi(argv[11]):-1;
 int by=argc>12?atoi(argv[12]):h-rnd((showNames?.26:.095)*scale);
 if(single>3)return 2;
 _setmode(_fileno(stdout),_O_BINARY);
 // Crop after projection, so the pets don't get shrunk by the room limits.
 double roomw=mx(w,scale*5.2),roomh=mx(h,scale*3.2);
 now=0;seed=21;
 resetRoom(roomw,roomh,scale,roomw*.5,roomh-.4*scale);
 autoPlay=0;
 if(!kind)medley();else play(kind,0,2);
 if(at>0){
  if(!kind)return 2;
  t=now=at;
 }
 for(int k=0;k<n;k++){
  clearScene();stepFrame(k?1./fps:0);
  int lx=rnd((single<0?center:pos[single])-w*.5),ly=rnd(ground-by);
  if(single>=0){
   int nitems=0;
   for(int j=0;j<total;j++){
    if(list[j].owner==single||list[j].owner==single+4)list[nitems++]=list[j];
   }
   total=nitems;
  }
  paint(frame,w,h,w,lx,ly);
  if(bg)for(int j=0;j<w*h;j++)frame[j]=0xff000000u|(frame[j]+mul8(bg,256-(frame[j]>>24)));
  if(fwrite(frame,4,w*h,stdout)!=(size_t)w*h)return 3;
 }
 return 0;
}
