// Regression checks shared with the local Windows capture path.
// Optional argv[1] is a UTF-8 CSV of projected contacts in a 1920 x 1040 room.
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../project/render.h"
#define WIDTH 1920
#define HEIGHT 700
static u32 canvas[WIDTH*HEIGHT],reference[WIDTH*HEIGHT];
static void snapshot(u32*dst){paint(dst,WIDTH,HEIGHT,WIDTH,0,230);}
static void isolation(int size){
 resetRoom(WIDTH,1040,size,960,790);autoPlay=0;
 int who[]={3,0,2,1};double times[]={0,.72,2.21,3.95};
 for(int a=0;a<4;a++){
  showNames=a&1;danceFX=(a>>1)&1;
  play(19,0,1);clearScene();stepFrame(0);snapshot(reference);
  int full=total;
  clearScene();danceCast(0);snapshot(canvas);
  assert(full==total&&memcmp(canvas,reference,sizeof canvas)==0);
  assert(pos[0]==pos[1]&&pos[0]==pos[2]&&pos[2]==pos[3]);
  for(int n=0;n<4;n++){
   t=times[n];clearScene();stepFrame(0);
   unsigned touched=0,head=0;
   for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
    int id=pick(x,y);
    if(id>=0)touched|=1<<(id%4);
   }
   for(int j=0;j<total;j++){
    Item b=list[j];
    if(b.owner<0||b.owner>3)continue;
    int slot=b.id-DRAWING-b.owner*PARTS;
    if(slot>=PART_HEAD&&slot<=PART_SMILE){
     int i=b.owner;
     double eye=shape(i,7)-shape(i,0)-.068;
     double dx=texInfo(b.id-DRAWING,0),dy=texInfo(b.id-DRAWING,1)-shape(i,0);
     for(int sign=-1;sign<=1;sign+=2){
      double x=.088*sign-dx,y=eye-dy;
      int px=rnd(b.cx+S*(x*b.cs-y*b.sn)),py=rnd(b.cy+S*(x*b.sn+y*b.cs));
      assert(pick(px,py)==i);
     }
     head|=1<<i;
    }
   }
   unsigned expected=0;
   for(int k=0;k<=n;k++)expected|=1<<who[k];
   assert(head==expected&&touched==expected);
  }
 }
 printf("Scene 19, %dpx, all 4 names/FX states: opening diff 0 pixels, eye and hit masks 1/2/3/4 correct.\n",size);
}
static void repeatability(void){
 resetRoom(WIDTH,1040,196,960,790);showNames=1;danceFX=1;autoPlay=0;
 int cases=0;
 for(int d=17;d<=20;d++){
  int end=rnd(danceLength(d)*120);
  for(int f=0;f<end;f+=57){
   play(d,0,1);
   clearScene();stepFrame(f/120.);snapshot(reference);
   clearScene();stepFrame(0);snapshot(canvas);
   assert(memcmp(canvas,reference,sizeof canvas)==0);
   play(d,0,1);
   if(f>0){clearScene();stepFrame((f-1)/120.);}
   clearScene();stepFrame(f>0?1./120:0);snapshot(canvas);
   assert(memcmp(canvas,reference,sizeof canvas)==0);cases++;
  }
 }
 printf("%d held and replayed frames, same-time pixel diff 0.\n",cases);
}
static void contacts(FILE*f){
 int order[]={3,0,2,1};int rows=0,plants=0;
 double worst=0;
 if(f)fprintf(f,"scene,actor,frame120,seconds,foot,x_px,y_px,flat,toe_or_heel,pivot_x_px,pivot_y_px\n");
 for(int d=17;d<=20;d++)for(int j=0;j<4;j++){
  scene=d;int i=d==19?order[j]:j;
  int flat[2]={0},roll[2]={0};double prev[2]={0},prevPivot[2]={0};
  double minX[2]={1e6,1e6},maxX[2]={-1e6,-1e6};
  for(int frame=0;frame<(d==19?1500:d==20?1407:rnd(120*danceLength(d)));frame++){
   double sec=frame/120.;
   double st=sec-(d==19?j*.012:(i%2?.016:.004*i));
   if((d==19&&j&&sec<=revealAt(j-1))||(d==17&&((st>=1.715&&st<2.335)||(st>=2.665&&st<4.795)))){
    flat[0]=flat[1]=roll[0]=roll[1]=0;continue;
   }
   if(d==20)st=mx(0,sec-i*.002);
   double x0=center+S*(d==19?formationX(j,sec):(i-1.5)*(d==20?1.12:1.065));
   double en=(st-(d==19?.1:.041))*3.14159265*(d==19?130:128)/60.;
   score(d-17,st);feetAt(i,st,en);
   if(d==19)stageSteps(j,sec);
   for(int k=0;k<2;k++){
    double x=x0+S*footX[k],y=ground+S*(footY[k]-1),r=footTurn[k];
    int touch=ab(y-ground)<1e-10&&!footSwing[k];
    int down=touch&&ab(r)<1e-9,pivot=touch&&!down;
    double toe=x+S*(r>0?1:-1)*(i==2?.046:.031);
    if(down&&flat[k]){worst=mx(worst,ab(x-prev[k]));plants++;}
    if(pivot&&roll[k])worst=mx(worst,ab(toe-prevPivot[k]));
    prev[k]=x;prevPivot[k]=toe;flat[k]=down;roll[k]=pivot;
    if(d==18&&i==0&&sec>.54&&sec<2.3&&down){
     minX[k]=mn(minX[k],x);maxX[k]=mx(maxX[k],x);
    }
    if(f)fprintf(f,"%d,%d,%d,%.6f,%d,%.6f,%.6f,%d,%d,%.6f,%.6f\n",d,i,frame,sec,k,x,y,down,pivot,pivot?toe:x,y);
    rows++;
   }
  }
  if(d==18&&i==0){
   printf("Whale slow phrase, 196 px, left/right planted spans %.3f / %.3f pixels.\n",maxX[0]-minX[0],maxX[1]-minX[1]);
   for(int k=0;k<2;k++)assert(maxX[k]-minX[k]>18);
  }
 }
 printf("Event log %d samples, %d adjacent flat pairs. Flat or pivot slip <= %.10f pixels.\n",rows,plants,worst);
 assert(worst<1e-6);
}
int main(int argc,char**argv){
 isolation(118);isolation(196);isolation(320);
 repeatability();
 FILE *out=argc>1?fopen(argv[1],"wb"):NULL;
 assert(argc<=1||out);
 contacts(out);if(out)fclose(out);
 return 0;
}
