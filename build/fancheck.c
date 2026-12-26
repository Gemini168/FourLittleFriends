// Native, off-screen checks against the projected display list and packed RGBA coverage.
// Link the same pixels.obj as dancecheck.c. Optional argv[1] is build/music4.wav.
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "../project/render.h"
#include "music.h"

enum { Hz=120 };
typedef struct {double x,y;} Point;
static int errors;
#define CHECK(expr) do {if(!(expr)){if(errors++<12)fprintf(stderr,"fancheck:%d scene %d @ %.6fs: %s\n",__LINE__,scene,t,#expr);}} while(0)
static Point project(const Item *b,double x,double y){
 if(b->flip)x=-x;
 return (Point){b->cx+b->cs*x-b->sn*y,b->cy+b->sn*x+b->cs*y};
}
static Point markOn(const Item *b,double x,double y){
 int n=b->id-DRAWING;
 return project(b,(x-texInfo(n,0))*S,(y-texInfo(n,1))*S);
}
static double distance(Point a,Point b){return hypot(a.x-b.x,a.y-b.y);}
static double relativeX(const Item *b,Point p,Point centerPoint){
 return (p.x-centerPoint.x)*b->cs+(p.y-centerPoint.y)*b->sn;
}
// Follow render.h's mip selection and subpixel bilinear filter, including the
// output pixel centre, mirror and reveal edge. Check the actual occluding layer,
// since owner-only hit testing cannot distinguish a palm over its own eye.
static int coverage(const Item *b,Point p){
 int x=(int)floor(p.x),y=(int)floor(p.y);
 if(x<b->l||x>=b->r||y<b->t||y>=b->b)return 0;
 const u32 *a=atlas[b->id];
 for(unsigned l=mipBase[b->id];l<mipBase[b->id+1]&&a[2]>1.96*b->h;l++)a=mip[l];
 double dx=x+.5-b->cx,dy=y+.5-b->cy;
 double u=(.5+(dx*b->cs+dy*b->sn)*(b->flip?-1:1)/b->w)*a[1]-.5;
 double v=(.5+(dy*b->cs-dx*b->sn)/b->h)*a[2]-.5;
 if(u<0||v<0||u>=a[1]-1||v>=a[2]-1)return 0;
 int ix=(int)u,iy=(int)v;
 const u32 *q=pixels+a[0]+iy*a[1]+ix;
 int tx=(int)((u-ix)*256),ty=(int)((v-iy)*256);
 return (mix8(mix8(q[0],q[1],tx),mix8(q[a[1]],q[a[1]+1],tx),ty)>>24)*b->alpha/255;
}
static const Item *visible(Point p){
 for(int n=total-1;n>=0;n--)if(coverage(list+n,p)>18)return list+n;
 return NULL;
}
static const Item *findLayer(int i,int lo,int hi,int mirror){
 for(int n=total-1;n>=0;n--){
  const Item *b=list+n;
  if(b->owner==i&&b->id>=lo&&b->id<=hi&&(mirror<0||b->flip==mirror))return b;
 }
 return NULL;
}
static void room(int size){
 resetRoom(1920,1040,size,960,790);showNames=0;autoPlay=0;danceFX=1;
}
static void at(double sec){t=sec;clearScene();stepFrame(0);}
typedef struct {
 int closed,cycles,passes,phase,swings[2],lastSwing,changes,flat[2],flatPairs;
 unsigned poses;
 double low,high,wristLo,wristHi,prev[2],slip,peakLift;
} Metrics;
// Raw pupil centres, horizontal origin, crown and full height from models.cjs.
static const int eyes[4][7]={
 {207,505,336,494,274,185,640},{215,445,330,431,272,184,666},
 {231,461,344,460,286,204,637},{199,446,319,427,265,194,635}
};
static void fan(int size){
 room(size);play(20,0,1);
 Metrics m[4]={0};
 for(int i=0;i<4;i++){m[i].lastSwing=-1;m[i].low=m[i].wristLo=100;m[i].high=m[i].wristHi=-100;}
 double nose=0,gap=0,slip=0;int pupils=0,blocked=0,air=0,hiddenPin=0,broken=0,decor=0;
 int frames=0;
 for(int f=0;f<Hz*danceLength(20);f++){
  at((double)f/Hz);frames++;
  for(int n=0;n<total;n++){
   const Item *b=list+n;
   int i=b->owner,id=b->id;
   if(id==SHADOW&&i<0)continue;
   if(i<0||i>3||!((id>=DRAWING+i*PARTS&&id<DRAWING+(i+1)*PARTS)||
       (id>=JOINT+i*29&&id<JOINT+(i+1)*29)||id==SLEEVE+i||id==FOREARM+i||id==COVER+i||
       (id>=FAN+i*FAN_STEPS&&id<FAN+(i+1)*FAN_STEPS)))decor++;
  }
  for(int i=0;i<4;i++){
   Metrics *r=m+i;
   int baseId=DRAWING+i*PARTS,first=FAN+i*FAN_STEPS;
   const Item *head=findLayer(i,baseId+PART_HEAD,baseId+PART_SMILE,0);
   const Item *palm[2]={findLayer(i,COVER+i,COVER+i,-1),findLayer(i,first,first+FAN_STEPS-1,-1)};
   if(!head||!palm[0]||!palm[1]){CHECK(0&&"head or hand missing");continue;}
   CHECK(!palm[0]->flip&&!palm[1]->flip);
   for(int k=0;k<2;k++){
    const int *e=eyes[i];
    Point p=markOn(head,(e[k*2]-e[4])/(double)e[6],(e[k*2+1]-e[5])/(double)e[6]);
    pupils++;
    if(visible(p)!=head||pick((int)p.x,(int)p.y)!=i)blocked++;
   }
   Point lip=markOn(head,shape(i,6),shape(i,7));
   Point pin=markOn(head,shape(i,6),shape(i,7)-.024);
   Point touch=project(palm[0],18*palm[0]->w/128,-21*palm[0]->h/128);
   nose=mx(nose,distance(touch,pin));
   if(visible(pin)!=palm[0]||coverage(head,pin)<128)hiddenPin++;
   Point grip[2]={project(palm[0],-40*palm[0]->w/128,25*palm[0]->h/128),project(palm[1],0,.25*palm[1]->h)};
   for(int k=0;k<2;k++){
    const Item *arm=findLayer(i,FOREARM+i,FOREARM+i,k);
    if(!arm){CHECK(0&&"forearm missing");continue;}
    Point socket=project(arm,0,.164*arm->h);
    gap=mx(gap,distance(socket,grip[k]));
    if(coverage(arm,grip[k])<32||coverage(palm[k],grip[k])<32)broken++;
    CHECK((k?1:-1)*relativeX(head,grip[k],lip)>0);
    if(k){
     double roll=atan2(arm->sn*palm[k]->cs-arm->cs*palm[k]->sn,
                       -arm->cs*palm[k]->cs-arm->sn*palm[k]->sn);
     r->wristLo=mn(r->wristLo,roll);r->wristHi=mx(r->wristHi,roll);
    }
   }
   int poseId=palm[1]->id-first;
   r->poses|=1u<<poseId;
   // Count a full out-in-out stroke with hysteresis (ignore one-cel jitter).
   if(poseId<=3)r->closed=1;
   if(poseId>=9&&r->closed){r->closed=0;r->cycles++;}
   double shift=(lip.x-pos[i])/S;
   r->low=mn(r->low,shift);r->high=mx(r->high,shift);
   if(shift>.055)r->phase=1;
   if(shift<-.055&&r->phase){r->phase=0;r->passes++;}
   int support=0;
   for(int k=0;k<2;k++){
    int id=baseId+(k?PART_FOOT1:PART_FOOT0);
    const Item *shoe=findLayer(i,id,id,0);
    if(!shoe){CHECK(0&&"shoe missing");continue;}
    Point sole=markOn(shoe,shape(i,4+k),1);
    int flat=ab(shoe->sn)<1e-9&&ab(sole.y-ground)<1e-5 /* sine polynomial projection roundoff */;
    if(flat){
     support++;
     if(r->flat[k]){r->slip=mx(r->slip,ab(sole.x-r->prev[k]));r->flatPairs++;}
    }else if(r->flat[k]){
     r->swings[k]++;
     if(r->lastSwing>=0&&r->lastSwing!=k)r->changes++;
     r->lastSwing=k;
    }
    r->peakLift=mx(r->peakLift,ground-sole.y);
    r->flat[k]=flat;r->prev[k]=sole.x;
   }
   if(!support)air++;
  }
 }
 for(int i=0;i<4;i++){
  Metrics *r=m+i;
  slip=mx(slip,r->slip);
  printf("  %d: fan cycles %d, palm states %04x, relative roll span %.2f deg, shifts %d (%.3f H), lifts %d/%d, switches %d, adjacent flats %d, peak lift %.2f px\n",
     i,r->cycles,r->poses,(r->wristHi-r->wristLo)/rad(1),r->passes,r->high-r->low,r->swings[0],r->swings[1],r->changes,r->flatPairs,r->peakLift);
  CHECK(r->cycles>=64&&r->passes==8&&r->poses==((1u<<FAN_STEPS)-1)&&r->wristHi-r->wristLo>rad(35));
  CHECK(r->swings[0]>=16&&r->swings[1]>=16&&r->changes>=24&&r->flatPairs>700);
 }
 printf("20 @ %d px: %d frames, %d pupil probes (%d blocked), nose error %.9g px (%d uncovered), socket gap %.9g px (%d alpha disconnects), slip %.9g px, %d unsupported, %d decorations\n",
     size,frames,pupils,blocked,nose,hiddenPin,gap,broken,slip,air,decor);
 CHECK(blocked==0&&hiddenPin==0&&nose<1e-6);
 CHECK(gap<1e-6&&broken==0);CHECK(slip<1e-6&&air==0);CHECK(decor==0);
}
static void peek(void){
 room(196);play(19,0,1);
 int ids[]={3,0,2,1};
 for(int f=0;f<1500;f++){
  at(f/120.);
  for(int j=0;j<4;j++){
   int i=ids[j];
   CHECK(ab(pos[i]-center-S*formationX(j,t))<1e-6);
   if(j&&t<=revealAt(j-1)) for(int n=0;n<total;n++)CHECK(list[n].owner!=i);
  }
 }
 clearScene();stepFrame(1./120);CHECK(scene==0);
 for(int n=0;n<240;n++){clearScene();stepFrame(1./120);}
 for(int i=0;i<4;i++)CHECK(ab(pos[i]-home(i))<.1*S);
}
static void seam(const char *wav){
 room(196);loopLove();at(0);
 Item start[256];int count=total;memcpy(start,list,count*sizeof(Item));
 double length=danceLength(20),maxShift=0;
 at(length-1./48000);
 CHECK(count==total);
 for(int n=0;n<minInt(count,total);n++){
  const Item *a=list+n,*b=start+n;
  CHECK(a->id==b->id&&a->owner==b->owner);
  maxShift=mx(maxShift,hypot(a->cx-b->cx,a->cy-b->cy));
 }
 int samples=rnd(length*48000),restarts=0,worst=0;
 if(HAVE_TRACKS)CHECK(wavData[3]==4*samples&&wavData[2]==12.5*192000);
 int strides[]={400,800,1600,1739};
 for(int j=0;j<4;j++){
  loopLove();
  for(int n=strides[j];n<samples*4+strides[j];n+=strides[j]){
   int token=performanceNo;
   clearScene();stepFrame(strides[j]/48000.);
   CHECK(scene==20&&repeatLove);
   int cursor=n%samples;
   int restart=cursor<strides[j];
   CHECK(performanceNo==token+restart);
   if(restart)restarts++;
   // Same truncation to stereo sample frames as soundForFrame().
   int skip=(int)(t*48000);
   worst=maxInt(worst,abs(skip-cursor));
  }
 }
 printf("20 loop: %d samples, %d restarts, cursor error <= %d sample(s), largest layer-centre delta %.5f px\n",samples,restarts,worst,maxShift);
 CHECK(worst<=1&&restarts==16&&maxShift<.02*S);
 if(wav&&HAVE_TRACKS){
  FILE *in=fopen(wav,"rb");
  if(!in){CHECK(0&&"missing WAV");return;}
  short begin[2]={0},end[2]={0};
  CHECK(fseek(in,wavHeaders[3],SEEK_SET)==0&&fread(begin,sizeof(begin),1,in)==1);
  CHECK(fseek(in,wavHeaders[3]+wavData[3]-4,SEEK_SET)==0&&fread(end,sizeof(end),1,in)==1);
  fclose(in);
  printf("  WAV last-to-first signed PCM step L/R: %d / %d\n",begin[0]-end[0],begin[1]-end[1]);
 }
}
int main(int argc,char **argv){
 fan(118);fan(196);fan(320);peek();seam(argc>1?argv[1]:NULL);
 printf("fancheck: %d failures\n",errors);return errors?1:0;
}



