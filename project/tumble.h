// Scene 17, storyboard times in seconds. The contact function comes from
// actual opaque outlines, including the tails and the different shoe soles.
#include "../build/roll.h"
static double rollEdge(int id,double angle){
 double bin=72*frac(5+angle/6.283185307179586);
 int k=floorInt(bin);
 double l=rollContact(id,k),r=rollContact(id,(k+1)%72),u=bin-k;
 // For a single touching point the projected radius is sinusoidal.
 // The step is five degrees, so 2*cos(step)=1.9923894. When the crest
 // gives way to the shoulder, the support envelope has a corner.
 // Centre the estimate between the chord and the two tangent bounds.
 double chord=ease(l,r,u)*(1+.00380772*u*(1-u));
 double a=rollContact(id,(k+71)%72)+r-1.9923894*l;
 double b=rollContact(id,(k+2)%72)+l-1.9923894*r;
 return chord-.5*mx(0,mn(a*u,b*(1-u)));
}
// A single opaque view per pose. Keep the visible height continuous across
// views with different transparent margins and pivot on the contact plane.
static void concertCell(int id,double x,double rise,double span,double angle,int mirror){
 double a=mirror?-angle:angle;
 double low=rollEdge(id,a),high=rollEdge(id,a+3.141592653589793);
 double h=span/(low+high);
 double y=1-rise-low*h;
 if(rise<.048){
  double contact=1-gate(.001,.048,rise);
  draw(SHADOW,dsx+x*dscale,dsy+.021*dscale,dscale*(.04+.026*gate(.96,.72,span)),0,0,.66*contact,-1);
 }
 sprite(id,x,y,h,mirror,angle);
}
// Angular Hermite segments. The tuck accelerates into contact, rolls over
// the shoulder, pauses on the back and uncoils on the last beat.
static double rollArc(double sec,double t0,double t1,double a,double b,double v0,double v1){
 double dt=t1-t0,u=clip((sec-t0)/dt,0,1),v=1-u;
 return ease(a,b,soft(u))+u*v*dt*(v*v0-u*v1);
}
static double tumblePitch(double sec){
 if(sec<3.011)return rollArc(sec,2.796,3.011,-.10,2.89,2.4,26);
 if(sec<3.069)return rollArc(sec,3.011,3.069,2.89,4.81,26,22);
 if(sec<3.246)return rollArc(sec,3.069,3.246,4.81,7.47,22,19);
 if(sec<3.358)return rollArc(sec,3.246,3.358,7.47,10.77,19,19);
 if(sec<3.539)return rollArc(sec,3.358,3.539,10.77,12.77,19,14);
 if(sec<3.691)return rollArc(sec,3.539,3.691,12.77,15.18,14,17);
 if(sec<3.847)return rollArc(sec,3.691,3.847,15.18,17.76,17,15);
 return rollArc(sec,3.847,4.036,17.76,19.77,15,0);
}
static int specialPose(int i,double sec,double en){
 int turn=TURN+i*4,roll=ROLLPOSE+i*4,land=LAND+i*4;
 int extra=TUMBLE+i*TUMBLE_STRIDE;
 if(sec>=1.715&&sec<2.335){
  // Quarter left, closed-eye profile, far elbow, back, near elbow, profile,
  // quarter right. Register the shoe pair, not the middle of the hair.
  int frame=sec<1.807?turn:sec<1.867?extra:sec<1.975?turn+1:
            sec<2.066?DRAWING+i*PARTS+PART_BACK:
            sec<2.142?turn+2:sec<2.216?extra+1:extra+2;
  double profile=i==0?.113:i==1?.105:i==2?.097:.083;
  double quarter=i==0?.057:i==1?.024:i==2?.038:.025;
  double front=i==0?.068:i==1?.081:i==2?.068:.057;
  double anchor=frame==turn?quarter:frame==extra?profile:
                frame==turn+1?.087:frame==turn+2?-.064:frame==extra+1?-profile:frame==extra+2?-front:.008;
  double hop=arc((sec-1.802)/.402);
  double wind=pulse(sec,1.715,1.863,2.01);
  double brake=pulse(sec,1.958,2.083,2.302);
  double pitch=-.069*wind+.088*brake-.014*pulse(sec,2.245,2.303,2.335);
  double shift=hop*(-.039*wind+.033*brake);
  // Carry the hair through the turn while the toes are off the desk.
  anchor=ease(anchor,.070*(wind-brake),.36*hop);
  double span=.988-.028*pulse(sec,1.715,1.769,1.861)+.013*hop-.047*pulse(sec,2.173,2.254,2.335);
  concertCell(frame,anchor+.47*sine(pitch)+shift,.086*hop,span,pitch,0);
  return 1;
 }
 if(sec<2.665||sec>=4.795)return 0;
 if(sec<2.804){
  double load=pulse(sec,2.665,2.719,2.792);
  double drive=gate(2.721,2.804,sec);
  double anchor=sec<2.728?(i==0?-.068:i==1?-.081:i==2?-.068:-.057):
               (i==0?-.113:i==1?-.105:i==2?-.097:-.083);
  double pitch=.046*load+.065*drive;
  concertCell(sec<2.728?extra+2:extra+1,anchor+.48*sine(pitch),.041*drive,
              .986-.064*load+.018*drive,pitch,0);
  return 1;
 }
 if(sec<4.036){
  // The opening dive shows both hands, then the knees fold and the heels
  // briefly face the viewer. Only curled views rotate through the floor.
  double pitch=tumblePitch(sec);
  double tuck=gate(2.814,2.958,sec);
  double flight=.218*arc((sec-2.793)/.218);
  double sweep=gate(2.804,2.914,sec);
  double x=-.07*(1-sweep)+.048*sine((sec-2.82)*6.31)*sweep;
  double span=1.004-.331*tuck-.032*pulse(sec,2.981,3.027,3.148);
  span+=.017*pulse(sec,3.198,3.293,3.386)-.034*gate(3.889,4.036,sec);
  int frame=sec<2.844?extra+3:sec<2.886?roll:
            sec<2.943?roll+1:sec<3.031?extra+4:sec<3.119?roll+1:
            sec<3.159?extra+5:sec<3.213?roll+2:sec<3.303?roll+1:
            sec<3.365?extra+4:sec<3.409?extra+5:sec<3.491?roll+2:
            sec<3.525?roll+1:sec<3.622?extra+4:sec<3.674?extra+5:
            sec<3.749?roll+2:sec<3.827?roll+1:sec<3.881?extra+4:
            sec<3.922?extra+5:sec<3.982?roll+2:land+1;
  int mirror=frame==extra+4||frame==land+1;
  concertCell(frame,x,flight,span,pitch,mirror);
  return 1;
 }
 // Knees to chest, seated with the soles forward, hands on the floor.
 // The crown follows the wrists down. It holds while the hair settles.
 double sit=gate(4.108,4.311,sec);
 double fold=gate(4.323,4.539,sec);
 double lift=gate(4.655,4.795,sec);
 double angle=.920444078*(1-sit)-.038*pulse(sec,4.25,4.346,4.459);
 angle+=.012*sine(en-.51)*fold*(1-lift);
 double x=.047-.047*sit;
 double span=.639-.02*pulse(sec,4.036,4.079,4.143)+.167*sit-.119*fold+.298*lift;
 int frame=sec<4.322?land+1:sec<4.38?roll+3:sec<4.419?land+2:
           sec<4.458?extra+6:sec<4.493?extra+7:sec<4.687?extra+8:
           sec<4.708?extra+7:sec<4.726?extra+6:sec<4.744?land+2:
           sec<4.769?extra+9:land+3;
 concertCell(frame,x,0,span,angle,frame==land+1);
 return 1;
}
