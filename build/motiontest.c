// Native off-screen timing and contact audit. No compositor or audio driver.
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include "../project/render.h"
#define N 5592
static u32 stage[1920*1080];
static unsigned long long ns(void){
 struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec*1000000000ull+ts.tv_nsec;
}
static double elapsed[N];
static int cmp(const void *a,const void *b){return (*(double*)a>*(double*)b)-(*(double*)a<*(double*)b);}
static void playback(int size){
 resetRoom(1920,1040,size,1300,780);autoPlay=0;showNames=0;danceFX=0;medley();
 int count[4]={0},late=0;
 double sum=0;
 for(int j=0;j<N;j++){
  u64 a=ns();
  clearScene();stepFrame(j?1./120:0);
  int w=right-left,h=bottom-top;
  assert(w>10&&h>10&&w<=1920&&h<1080);
  paint(stage,w,h,w,left,top);
  double dt=(ns()-a)/1e6;
  sum+=dt;elapsed[j]=dt;late+=(dt>1000./120);
  int whole[4]={0},face[4]={0},shoes[4]={0};
  assert(scene>=17&&scene<=20);count[scene-17]++;
  for(int k=0;k<total;k++){
   Item e=list[k];int i=e.owner;if(i<0)continue;
   assert(i<4&&e.alpha==255);
   int id=e.id,slot=id-DRAWING-i*PARTS;
   if((id>=TUMBLE&&id<TUMBLE_END)||(id>=TURN&&id<LAND+16)||slot==PART_LEFT||slot==PART_BACK)whole[i]++;
   if(slot>=PART_HEAD&&slot<=PART_SMILE)face[i]++;
   if((id>=SOCK&&id<SOCK+16)||(id>=TOE&&id<TOE+4)||slot==PART_FOOT0||slot==PART_FOOT1)shoes[i]++;
  }
  for(int i=0;i<4;i++){
   int j=i==0?1:i==1?3:i==2?2:0;
   if(scene==19&&j&&t<=revealAt(j-1)){assert(!whole[i]&&!face[i]&&!shoes[i]);continue;}
   assert(whole[i]+face[i]==1);
   assert(whole[i]||shoes[i]==2);
  }
 }
 assert(count[0]==939&&count[1]==1746&&count[2]==1500&&count[3]==1407);
 qsort(elapsed,N,sizeof(double),cmp);
 printf("%d px, frames %d + %d + %d + %d. Mean %.3f ms, 95th %.3f ms, 99th %.3f ms, >8.33ms %d / %d.\n",size,count[0],count[1],count[2],count[3],sum/N,elapsed[(int)(N*.95)],elapsed[(int)(N*.99)],late,N);
}
static void contacts(void){
 double maxMove=0,step=0;
 int pairs=0,beats=0;
 for(int j=0;j<4;j++){
  int i=j==0?3:j==1?0:j==2?2:1;
  for(int d=17;d<=20;d++){
   scene=d;double px[2]={0},py[2]={0};int prev[2]={0};
   for(int f=0;f<(d==19?12.5:danceLength(scene))*120;f++){
    double s=f/120.,beat=(s-(d==19?.1:.041))*3.14159265*(d==19?130:128)/60.;
    score(d-17,s);feetAt(i,s,beat);
    if(d==19)stageSteps(j,s);
    for(int k=0;k<2;k++){
     double x=footX[k]+(d==19?formationX(j,s):0),y=footY[k]-(d==19?formationLift(j,s):0);
     int contact=0;
     if(d==19)contact=ab(footTurn[k])<1e-9;
     if(d==20)contact=footY[k]==1&&ab(footTurn[k])<1e-9;
     if(d==18)contact=footY[k]==1&&footSwing[k]==0&&ab(footTurn[k])<1e-9;
     if(d==17)contact=(s>=4.795&&k==1)||(s<1.715&&footY[k]==1);
     if(contact&&prev[k]){
      maxMove=mx(maxMove,ab(px[k]-x));maxMove=mx(maxMove,ab(py[k]-y));pairs++;
     }
     if(d==18&&f>0){beats++;step=mx(step,ab(px[k]-x));}
     px[k]=x;py[k]=y;prev[k]=contact;
    }
   }
  }
 }
 printf("Support anchors: %d consecutive point pairs, max drift %.9f px at 320 px. Dance 2 peak lateral travel %.2f px per step at 118 px.\n",pairs,maxMove*320,step*118);
 assert(maxMove<.000001&&beats>0);
}
int main(void){contacts();playback(118);playback(196);return 0;}
