// A compact display list for premultiplied BGRA, shared by Win32 and the offline playback tests.
typedef unsigned char byte;
typedef unsigned int u32;
typedef unsigned long long u64;
#include "../build/pack.h"
extern const u32 pixels[];
static double sine(double x){
 const double pi=3.141592653589793;
 x-=(long long)(x/(2*pi))*2*pi;
 if(x>pi)x-=2*pi;
 if(x< -pi)x+=2*pi;
 if(x>pi/2)x=pi-x;
 if(x< -pi/2)x= -pi-x;
 double q=x*x;
 return x*(1+q*(-0.16666666666666666+q*(0.008333333333333333+q*(-0.0001984126984126984+q*(0.0000027557319223985893-q*0.00000002505210838544172)))));
}
typedef struct {int id,l,t,b,r,flip,alpha,owner;double cx,cy,w,h,sn,cs;} Item;
static Item list[256];
static int total,left,top,right,bottom;
static int rnd(double q){return (int)(q<0?q-0.5:q+0.5);}
static int minInt(int x,int y){return x<y?x:y;}
static int maxInt(int x,int y){return x>y?x:y;}
static void clearScene(void){total=0;left=top=100000;right=bottom=-100000;}
// A dancer's reveal edge is captured on each projected layer, including hit bounds.
static double cutX=-100000;
static void curtain(double x){cutX=x;}
static void draw(int id,double x,double y,double height,int flip,double angle,double alpha,int who){
 if(alpha<0.01||height<0.6||total>=256||id<0||id>=(int)(sizeof atlas/sizeof atlas[0]))return;
 Item *e=&list[total++];
 // Preserve a fractional anchor through sampling. Only the window edges are rounded.
 e->id=id;e->cx=x;e->cy=y-height*0.5;e->h=height;e->w=height*atlas[id][1]/atlas[id][2];
 e->flip=flip;e->alpha=minInt(255,rnd(alpha*255));e->owner=who;
 e->cs=angle==0?1:sine(angle+1.5707963267948966);e->sn=angle==0?0:sine(angle);
 double ac=e->cs<0?-e->cs:e->cs,as=e->sn<0?-e->sn:e->sn;
 double rx=(ac*e->w+as*e->h)*0.5,ry=(as*e->w+ac*e->h)*0.5;
 e->l=maxInt(rnd(cutX),rnd(e->cx-rx)-1);e->r=rnd(e->cx+rx)+1;e->t=rnd(e->cy-ry)-1;e->b=rnd(e->cy+ry)+1;
 left=minInt(left,e->l);top=minInt(top,e->t);right=maxInt(right,e->r);bottom=maxInt(bottom,e->b);
}
#include "engine.h"
static int pick(int x,int y){
 for(int j=total-1;j>=0;j--){
  const Item *e=&list[j];
  if(e->owner<0||x<e->l||x>=e->r||y<e->t||y>=e->b)continue;
  const u32 *a=atlas[e->id];
  double dx=x+0.5-e->cx,dy=y+0.5-e->cy;
  double u=0.5+(dx*e->cs+dy*e->sn)/e->w,v=0.5+(dy*e->cs-dx*e->sn)/e->h;
  if(u<0||v<0||u>=1||v>=1)continue;
  int i=(int)(u*a[1]); if(e->flip)i=(int)a[1]-1-i;
  if(pixels[a[0]+a[1]*(int)(v*a[2])+i]>>24>18)return e->owner;
 }
 return -1;
}
static unsigned mul8(unsigned src,unsigned a){
 unsigned lo=(((src&0x00ff00ffu)*a)>>8)&0x00ff00ffu;
 unsigned hi=(((src>>8)&0x00ff00ffu)*a)&0xff00ff00u;
 return lo|hi;
}
static unsigned mix8(unsigned a,unsigned b,unsigned t){
 unsigned lo=((a&0xff00ffu)*(256-t)+(b&0xff00ffu)*t)&0xff00ff00u;
 unsigned hi=(((a>>8)&0xff00ffu)*(256-t)+((b>>8)&0xff00ffu)*t)&0xff00ff00u;
 return (lo>>8)|hi;
}
static void paint(u32 *frame,int stride,int highest,int widest,int lx,int ty){
 for(int y=0;y<highest;y++)for(int x=0;x<widest;x++)frame[y*stride+x]=0;
 for(int j=0;j<total;j++){
  const Item *e=&list[j];
  const u32* row=atlas[e->id];
  for(unsigned level=mipBase[e->id];level<mipBase[e->id+1]&&row[2]>1.96*e->h;level++)row=mip[level];
  int iw=row[1],ih=row[2];const u32 *src=pixels+row[0];
  double cs=e->cs,sn=e->sn;
  double sx=(e->flip?-1.0:1.0)*iw/e->w,sy=ih/e->h;
  int il=maxInt(0,e->l-lx),ir=minInt(widest,e->r-lx);
  int du=rnd(cs*sx*65536),dv=rnd(-sn*sy*65536);
  for(int py=maxInt(0,e->t-ty);py<minInt(highest,e->b-ty);py++){
   double rx=il+0.5+lx-e->cx,ry=py+0.5+ty-e->cy;
   int u=rnd(((rx*cs+ry*sn)*sx+0.5*iw-0.5)*65536);
   int v=rnd(((ry*cs-rx*sn)*sy+0.5*ih-0.5)*65536);
   for(int px=il;px<ir;px++,u+=du,v+=dv){
    int ix=u>>16,iy=v>>16;
    if(ix<0||iy<0||ix>=iw-1||iy>=ih-1)continue;
    const u32 *p=src+iy*iw+ix;
    int tx=(u>>8)&255,tsy=(v>>8)&255;
    u32 pixel=mix8(mix8(p[0],p[1],tx),mix8(p[iw],p[iw+1],tx),tsy);
    if(!(pixel>>24))continue;
    if(e->alpha<255)pixel=mul8(pixel,e->alpha+1);
    u32 *dst=frame+py*stride+px;
    unsigned op=pixel>>24;*dst=op==255?pixel:pixel+mul8(*dst,256-op);
   }
  }
 }
}
