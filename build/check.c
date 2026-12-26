#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "pack.h"
static double sine(double x){return sin(x);}
int calls,maxcalls;
void draw(int id,double x,double y,double h,int flip,double angle,double alpha,int who){
 ++calls;
 if(id<0||id>=(int)(sizeof atlas/sizeof atlas[0])||!isfinite(x)||!isfinite(y)||!isfinite(h)||h<0||h>640||alpha < -0.001||alpha > 1.001||who>7||who< -1)abort();
}
static void curtain(double x){assert(isfinite(x));}
#include "../project/engine.h"
int main(){
 autoPlay=0;
 for(int i=0;i<4;i++){
  resetRoom(i==0?1920:i==1?600:3840,i==0?1080:i==1?410:2160,66*(i+1),1800,1280);
  for(int j=1;j<=20;j++){
   play(j,j%4,-1);
   for(int k=0;k<1150;k++){
    calls=0;stepFrame(1./60);
    for(int n=0;n<4;n++){
     assert(pose[n]>=0&&pose[n]<40&&spring[n]>0.3&&spring[n]<1.4);
     assert(pos[n]>0&&pos[n]<W&&isfinite(tilt[n]));
    }
    if(calls>maxcalls)maxcalls=calls;
    assert(calls<256);
   }
   assert(!scene);
  }
  unsigned seen=0;for(int j=0;j<20;j++){choose();seen|=1<<(scene-1);}
  assert(seen==1048575);
 }
 for(int hz=60;hz<=240;hz+=60){
  resetRoom(1920,1040,118,1400,870);
  medley();int change=0,v=scene;double elapsed=0;
  while(scene){
   calls=0;stepFrame(1.0/hz);elapsed+=1.0/hz;assert(elapsed<48.7&&calls<256);
   if(scene!=v){change++;v=scene;}
  }
  assert(change==4&&fabs(elapsed-46.595)<.034);
 }
 printf("20 scenes on 4 layouts, 92000 frames, max %d draws.\n",maxcalls);
}
