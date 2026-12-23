#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../project/render.h"
#define WW 1280
#define HH 720
static u32 fg[HH*WW],bg[HH*WW],mixed[HH*WW];
static void show(double fade){
 int l=maxInt(0,left),r=minInt(WW,right),u=maxInt(0,top),d=minInt(HH,bottom);
 for(int i=0;i<WW*HH;i++)mixed[i]=bg[i];
 if(r<=l||u>=d)return;
 paint(fg,WW,d-u,r-l,l,u);
 for(int y=u;y<d;y++)for(int x=l;x<r;x++){
  u32 a=fg[(y-u)*WW+x-l];if(fade<1)a=mul8(a,(int)(256*fade));
  mixed[y*WW+x]=a+mul8(bg[y*WW+x],256-(a>>24));
 }
}
static void take(int kind,double sec){
 now=0;seed=12;
 resetRoom(WW,HH,222,640,551);play(kind,0,2);
 for(int j=0;j<rnd(sec*120);j++){clearScene();stepFrame(1./120);}
 show(1);char path[100];
 sprintf(path,"build/sample-%02d.raw",kind);
 FILE* f=fopen(path,"wb");fwrite(mixed,4,WW*HH,f);fclose(f);
}
int main(int argc,char**argv){
 FILE* f=fopen("build/wall.raw","rb");if(!f||fread(bg,4,WW*HH,f)!=WW*HH)abort();fclose(f);
 if(argc<2){
  double timings[]={0,2.32,4.5,5.22,1.5,3.12,4.22,5.75,5.18,9.38,6.36,8.12,4.02,6.5,4.56,5.05,2.01};
  for(int i=1;i<=16;i++)take(i,timings[i]);
  return 0;
 }
 int inspect=argc>2;
 showNames=0;danceFX=0;
 now=0;seed=21;resetRoom(WW,HH,264,640,530);medley();autoPlay=0;
 for(int k=0;k<3;k++){
  if(inspect&&k+17!=atoi(argv[1]))continue;
  char name[50];sprintf(name,"build/title%d.raw",k);
  FILE* page=fopen(name,"rb");
  if(page){if(fread(bg,4,WW*HH,page)!=WW*HH)abort();fclose(page);}
  if(inspect)play(k+17,0,2);
  int n=inspect?argc-2:rnd(danceLength(k+17)*120);
  for(int j=0;j<n;j++){
   clearScene();
   if(inspect){now=t=atof(argv[j+2]);stepFrame(0);}
   else stepFrame((k||j)?1./120:0);
   if(!inspect&&j>=1&&scene!=k+17)abort();
   show(1);
   if(fwrite(mixed,4,WW*HH,stdout)!=WW*HH)return 1;
  }
 }
 return 0;
}
