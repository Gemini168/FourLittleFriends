// Angles start at down, positive away from the centre on either side.
// Each clip is sampled in seconds. There is no dependence on the number of frames.
#include "../build/keys.h"
static double dk[17],dsx,dsy,dscale;
static int dkOwner,danceFX=1;
static double rad(double deg){return deg*0.017453292519943295;}
static double cosr(double a){return sine(1.5707963267948966+a);}
static double ease(double a,double b,double u){return a+(b-a)*u;}
static double gate(double a,double b,double u){return soft((u-a)/(b-a));}
static double secant(double v1,double v2){
 if(v1*v2<=0)return 0;
 return 2*v1*v2/(v1+v2);
}
// Monotone cubic tangents: smooth joints with no overshoot at a reversal.
static void sampleDance(int sheet,double sec){
 int last=lastKey(sheet),lo=0,hi=last;
 while(hi-lo>1){int m=floorInt((lo+hi)*0.5);if(param(sheet,m,0)<=sec)lo=m;else hi=m;}
 double t0=param(sheet,lo,0),t1=param(sheet,hi,0),span=t1-t0;
 double v=clip((sec-t0)/span,0,1),u=1-v;
 for(int k=1;k<=16;k++){
  double a=param(sheet,lo,k),b=param(sheet,hi,k),d=(b-a)/span;
  double m0=lo?secant(d,(a-param(sheet,lo-1,k))/(t0-param(sheet,lo-1,0))):0;
  double m1=hi<last?secant(d,(param(sheet,hi+1,k)-b)/(param(sheet,hi+1,0)-t1)):0;
  dk[k]=a+(b-a)*v*v*(3-2*v)+span*u*v*(m0*u-m1*v);
 }
}
#include "../build/model.h"
// Normalized local coordinates, y=0 crown, y=1 shoe contact. Rotation about
// the registered pivot never changes the texture's size or the length of a limb.
static void sprite(int id,double x,double y,double h,int mirror,double a){
 draw(id,dsx+x*dscale,dsy+(y-1+h*.5)*dscale,h*dscale,mirror,a,1,dkOwner);
}
static void part(int slot,double px,double py,double tx,double ty,double a){
 int k=dkOwner*PARTS+slot;
 double x=texInfo(k,0)-px,y=texInfo(k,1)-py,c=cosr(a),s=sine(a);
 sprite(DRAWING+k,tx+px+c*x-s*y,ty+py+s*x+c*y,texInfo(k,2),0,a);
}
static double pulse(double s,double a,double b,double c){
 return gate(a,b,s)*(1-gate(b,c,s));
}
static void beginDancer(int i,double x,double y,double size){
 dsx=x;dsy=y;dkOwner=i;dscale=size;
}
// The sole paths are authored in stage space. During double support the
// dancer changes weight without translating either contact point.
static double footX[2],footY[2],footTurn[2],footSwing[2],footCross[2];
static int footView[2],footFront;
static double footRoll,footDip;
static void naturalFeet(int i){
 footFront=0;footRoll=0;footDip=0;
 for(int k=0;k<2;k++){
  footX[k]=shape(i,4+k);footY[k]=1;footSwing[k]=0;footTurn[k]=0;
  footView[k]=-1;footCross[k]=0;
 }
}
static void swingShoe(int i,int k,double curve,double side,double forward,double rear){
 double sign=k?1:-1;
 double reach=i==0?.131:i==1?.145:i==2?.149:.139;
 double up=i==0?.047:i==1?.035:i==2?.09:.049;
 double lift=mx(side,mx(forward,rear));
 footX[k]+=sign*(reach*side-(.166+(i==2?.023:0))*forward+.084*rear);
 footY[k]-=up*(.93*side+.64*forward+1.04*rear)+.007*curve;
 footTurn[k]=-sign*(.74*side+.47*rear-.31*forward);
 footSwing[k]=lift;footCross[k]=forward;
 footRoll-=sign*(side*(i==2?.039:i==1?.052:.097)+rear*.081);
 if(soft(lift)>.008){
  footView[k]=forward>.52?3:rear>.37?1:side>.64?2:0;
 }
 if(lift>.0)footFront=k;
}
#include "steps.h"
#include "entrance.h"
static void fanFeet(int i);
static void feetAt(int i,double s,double rhythm){
 naturalFeet(i);
 if(scene==17){
  if(s<2.665){
   double pump=gate(-3,4,dk[2]);
   double each=pulse(s,0,.15,.31)+pulse(s,.759,.946,1.172)+pulse(s,2.351,2.464,2.631);
   double other=pulse(s,.301,.475,.705)+pulse(s,1.184,1.409,1.666);
   footY[0]-=.032*each;footY[1]-=.032*other;
   footTurn[0]=.13*each;footTurn[1]=-.13*other;
   footDip=-.009*pump+.009*(1-pump);
  }else{
   double lift=gate(4.964,5.154,s);
   double reach=lift*(.946+.054*cosr(2*rhythm));
   footX[0]-=reach*(i==0?.121:i==1?.143:i==2?.132:.135);
   footY[0]-=lift*((i==2?.108:.068)+.009*cosr(2*rhythm+.61));
   footTurn[0]=.51*reach;
   footSwing[0]=reach;
   footRoll=reach*(i==1?.033:.08);footFront=0;
   if(reach>.048)footView[0]=reach>.49?3:2;
  }
 }else if(scene==18){
  shuffle(i,s);
 }else if(scene==20){fanFeet(i);
 }else if(scene==19){
  double wide=gate(.18,.8,s);
  double spread=i==0?.017:i==1?.013:i==2?.031:.015;
  for(int k=0;k<2;k++)footX[k]+=(k?1:-1)*spread;
  footRoll=.031*sine(rhythm-1.1)*wide;
 }
}
static void lowerLeg(int i,int k){
 double x=footX[k],y=footY[k],r=footTurn[k];
 int v=footView[k];
 if(v<0){
  // Rotate around the planted corner of the sole during toe/heel roll.
  double pivot=(r>0?1:-1)*(i==2?.046:.031);
  part(k?PART_FOOT1:PART_FOOT0,shape(i,4+k)+pivot,1,x-shape(i,4+k),y-1,r);
  return;
 }
 double h=i==0?.136:i==1?.142:i==2?.226:.134;
 if(v==3)h=i==2?.174:.119;
 if(v==1||v==2)h*=i==2?.832:.918;
 int sole=v==3;
 if(sole)h=i==2?.161:.113;
 double ux=x+0.5*h*sine(r),uy=y-.5*h*cosr(r);
 sprite(sole?TOE+i:SOCK+i*4+v,ux,uy,h,footCross[k]>.2?!k:k,r);
}
// The skirt rotates about the waist; the shoe rotates about the sole.
// Attach the proximal leg inside the moving hem to the actual knee in
// the projected shoe pose. The hem masks the top, the sock masks the knee.
static void joinLeg(int i,int k,double dx,double dy,double waist,double angle){
 double r=footTurn[k],x=footX[k],y=footY[k],top=shape(i,3)-waist-.051;
 int v=footView[k];
 double pivot=(r>0?1:-1)*(i==2?.046:.031);
 double rise=i==2?.191:i==3?.081:.094;
 if(v>=0){
  rise=i==2?.18:i==1?.125:.115;
  if(v==1||v==2)rise*=i==2?.83:.91;
  if(v==3)rise=i==2?.085:.058;
  pivot=0;
 }
 double kneeX=x+pivot*(1-cosr(r))+rise*sine(r);
 double kneeY=y-pivot*sine(r)-rise*cosr(r);
 double side=shape(i,4+k);
 double hipX=dx+side*cosr(angle)-top*sine(angle);
 double hipY=waist+dy+side*sine(angle)+top*cosr(angle);
 double vx=kneeX-hipX,vy=kneeY-hipY;
 double dist=.1;
 for(int n=0;n<5;n++)dist=.5*(dist+(vx*vx+vy*vy)/dist);
 double q=mn(ab(vx),ab(vy))/(mx(ab(vx),ab(vy))+.0000001);
 double a=q*(.785398+.273*(1-q));
 if(ab(vx)>ab(vy))a=1.5707963-a;
 if(vy<0)a=3.14159265-a;
 int index=floorInt(clip(dist*100+.5,0,28));
 double h=(i==2?.074:i==0?.062:i==1?.061:.064)+.01*index;
 sprite(JOINT+i*29+index,(hipX+kneeX)*.5,(hipY+kneeY)*.5,h,0,vx>0?-a:a);
}
static void lowerOutfit(int i,double x,double y,double waist,double a,double flutter){
 // The long train is suspended from the waist. Limit how far the outside
 // pleats can dip below the ankle, independently of the height of a step.
 double swing=mx(footSwing[0],footSwing[1]);
 footFront=footSwing[1]>footSwing[0]?1:0;
 if(i==1||i==2){
  a=clip(a,-.099,.099);
  y-=ab(a)*(i==1?.165:.12);
 }else a=clip(a,-.18,.18);
 if(scene==18)y-=.012+.017*swing;
 if(scene==19)y-=.009;
 if(scene==20)y-=i==2?.005:.010;
 double under=y-.006;
 part(PART_TRAIN,0,waist,x*.88,under,a*.5);
 joinLeg(i,0,x,y,waist,a);joinLeg(i,1,x,y,waist,a);
 lowerLeg(i,1-footFront);
 if(!swing)lowerLeg(i,footFront);
 part(PART_PLEAT0,0,waist,x,under,a+flutter);
 part(PART_PLEAT1,0,waist,x,under,a+flutter*.93);
 part(PART_APRON,0,waist,x,y,a);
 if(swing){
  int who=footFront;
  lowerLeg(i,who);
  if(footView[who]!=3)part(PART_LAP,0,waist,x,y,a);
 }
}
#include "sleeves.h"
#include "fan.h"
static void headTip(int slot,double x,double y,double chin,double hx,double hy,double face,double lag){
 double tx=hx+x*(cosr(face)-1)-(y-chin)*sine(face);
 double ty=hy+x*sine(face)+(y-chin)*(cosr(face)-1);
 part(slot,x,y,tx,ty,face+lag);
}
static void modelPose(int i,double sec,double en,double patUp,int restPose){
 double chin=shape(i,0),neck=shape(i,1),waist=shape(i,2);
 double weight=restPose?0:1;
 double body=rad(dk[3])*.66*weight,face=rad(dk[4])*.83*weight;
 double dx=dk[1]*.0074*weight,dy=weight*(-dk[2]*.0043+.005*sine(2*en+.4));
 if(scene==17&&sec<2.74)dy=weight*(footDip+.016*(1-gate(-4,0,dk[2])));
 if(scene==18&&weight>0){
  dx+=swayWeight(sec);
  dy+=.007*pulse(phraseTime(sec),.53,.73,1.082);
 }
 if(scene==19&&weight>0){
  dx+=.013*sine(en-.26);
  dy+=.008*sine(2*en+.4);
 }
 if(scene==20&&weight>0){
  face=rad(dk[4]);body=rad(dk[3]);
  dx=.055*dk[1];dy=.008*dk[2];
 }
 double nod=weight*.005*sine(en*2-.67);
 double skirt=rad(dk[15])*.41*weight+footRoll;
 double hx=dx+(waist-chin)*sine(body),hy=dy+nod;
 double hx2=dx+(waist-neck)*sine(body);
 if(scene==19&&!restPose){hx+=lookOut-.246*tuckBack;hx2+=shoulderOut-.179*lagBack;
  hy+=.40*ab(lookOut)+.104*tuckBack;
  dx-=.167*lagBack;dy+=.021*lagBack;}
 if(scene==20&&!restPose){
  // Compensate for rotation about the chin to preserve the measured eye path.
  hx=.086*dk[1]-.098*sine(face);
  hy=dy+.0025*sine(2*en-.22);
  hx2=.84*hx+.16*dx;
 }
 double hair=face*.42-weight*.051*sine(en-.38);
 double tail=weight*(.094*sine(en-.79+i*.072)+.018*sine(en*2-1.39));
 if(scene==19)curtain(veilShoes);
 part(PART_INNER,0,neck,hx*.78,hy,hair*.62);
 if(!restPose)part(PART_LINING,0,neck,hx*.81,dy,hair*.76);
 double tuckTail=scene==19?.185*lagBack:0;
 part(PART_TAIL,.265,.789,hx*.74-tuckTail-(.789-chin)*sine(hair),dy,i==3?hair*.74:hair+tail*.55);
 part(PART_MANTLE,0,chin,hx*.74-tuckTail*.72,dy,hair);
 if(scene==19)curtain(veil);
 part(PART_BODICE,0,waist,dx,dy,body);
 if(scene==19)curtain(veilShoes);
 lowerOutfit(i,dx,dy,waist,skirt,.012*weight*sine(en-.572));
 if(scene==19)curtain(veil);
 if(restPose){
  part(PART_ARM0,-shape(i,8),neck,hx2,dy,body);
  part(PART_ARM1,shape(i,8),neck,hx2,dy,body);
 }else{
  if(scene==20)fanArms(i,hx,hy,face,hx2,dy,en);
  else{
  grilleX=hx+cosr(face)*shape(i,6)-sine(face)*(shape(i,7)-chin)-.024;
  grilleY=hy+chin+sine(face)*shape(i,6)+cosr(face)*(shape(i,7)-chin)+.016;
  grilleA=-.157+.049*sine(en*2+.143);
  hasMic=scene==17&&sec>=4.795;
  shoulderPose(i,0,hx2,dy,sec,en);shoulderPose(i,1,hx2,dy,sec,en);
  }
 }
 int look=PART_HEAD;
 if(!restPose){
  if(i==1||i==3)look=PART_SMILE;
  if(scene==18){
   if(sec<.268)look=PART_WINK;
   else if(dk[16]>.62)look=sec<11.72?PART_SOFT:PART_JOY;
   else if(dk[16]>.24)look=PART_BLINK;
  }
  if(scene==17){
   double q=frac((sec+.008)/.46875);
   look=sec>=4.831?PART_SING:sec<2.65&&q>.313&&q<.624?PART_HUM:PART_JOY;
  }
  if(scene==20){
   double blink=frac((sec+i*.91+.76)/4.937);
   if(blink>.973)look=blink>.981&&blink<.993?PART_SOFT:PART_BLINK;
  }
  if(scene==19){
   double blink=frac((sec+i*.39)/3.694);
   if(sec>4.48&&blink>.947)look=blink>.961&&blink<.988?PART_JOY:PART_BLINK;
   if(lookOut>.06&&i!=3)look=PART_SMILE;
  }
 }
 part(look,0,chin,hx,hy,face);
 double tuft=weight*(.061*sine(en-1.3)+.022*sine(en*2-.6)-.24*face);
 if(i==0)headTip(PART_TIP0,.001,.096,chin,hx,hy,face,tuft);
 if(i==2){
  double flick=weight*.065*pulse(frac((sec+.21)/1.875),.72,.8,.96);
  headTip(PART_TIP0,-.192,.121,chin,hx,hy,face,tuft*.68-flick);
  headTip(PART_TIP1,.196,.119,chin,hx,hy,face,tuft*.59+flick);
 }
 if(!restPose){if(scene==20)showFan();else finishArms();}
}
#include "tumble.h"
static double danceLength(int id){return id==17?7.825:id==18?14.55:id==19?12.5:11.72;}
static void noteTrail(int i,double u,double beat,double depth){
 double f=frac((u+5*beat)/(beat*2.0)+i*0.257);
 double sign=i%2?-1:1;
 if(f<0||f>1)return;
 double xx=pos[i]+sign*S*(0.29+0.095*sine(3.14*f)+0.05*f);
 double yy=base[i]-S*(0.79+0.51*f+jump[i]/S);
 double over=arc(f)*depth;
 draw(i%2?NOTE:DSOUND,xx,yy,S*(.083+.042*arc(f)),i%2,sign*(-.22+.51*f),.94*over,-1);
 draw(SPARK,xx+sign*.067*S,yy+.079*S,S*.067,0,4*f,.78*over,-1);
}
// Use samples at different times, never integrator history. A seek, repeat
// or single-step resolves the exact same secondary motion.
static void score(int sheet,double s){
 if(sheet==3){
  sampleDance(3,s-.081);
  double pleat=dk[15];
  sampleDance(3,s-.033);
  double arm=dk[5],chest=dk[3];
  sampleDance(3,s);
  dk[15]=pleat;dk[3]=chest;
  dk[5]=.84*dk[5]+.16*arm;
  return;
 }
 sampleDance(sheet,s-.069);
 double head=dk[4],drape=dk[15];
 sampleDance(sheet,s-.038);
 double la=dk[6],ra=dk[8],lean=dk[3],le=dk[13],re=dk[14];
 sampleDance(sheet,s);
 dk[4]=.83*head+.17*dk[4];dk[15]=drape;dk[3]=lean;
 dk[6]=la;dk[8]=ra;dk[13]=le;dk[14]=re;
}

static void danceCast(int lastDancer){

 double beat=scene==19?60.0/130.0:60.0/128.0;
 double sec=t;

 double finish=(scene==19?12.5:danceLength(scene))-sec;
 // Street dance in the order of the four corresponding colours in the recording.
 for(int j=lastDancer;j>=0;j--){
  int i=scene==19?(j==0?3:j==1?0:j==2?2:1):j;
  double st=sec-(scene==19?j*.012:(i%2?.016:.004*i));
  if(scene==20)st=mx(0,sec-i*.002);
  double en=(st-(scene==19?.1:.041))*3.14159265/beat;
  double off=(i-1.5)*1.065,back=0,depth=1;
  double uncover=1;
  curtain(-100000);
  if(scene==19){
   double age=j?sec-revealAt(j-1):10;
   uncover=gate(.03,.93,age);
   if(age<=0){
    pos[i]=center+S*formationX(j,sec);base[i]=ground;
    jump[i]=0;speed[i]=0;pose[i]=0;tilt[i]=0;spring[i]=1;
    continue;
   }
   off=formationX(j,sec);back=formationLift(j,sec);
  }
  if(scene==20)off=(i-1.5)*1.12;
  double x=center+S*off,y=ground-back*S;
  pos[i]=x;base[i]=y;
  double patUp=arc((now-tapTime[i])/.51);
  jump[i]=S*.129*patUp;speed[i]=0;pose[i]=0;tilt[i]=0;spring[i]=1;
  score(scene-17,st);
  if(scene==20)en=6.28318530718*dk[7]/25;
  if(scene==19){entrance(j,sec,en);curtain(veilShoes);}
  double h=scene==17?.034:0;
  double air=mx(0,dk[2]*.01)+h;
  if(scene==17)air+=.218*arc((st-2.793)/.218)+.086*arc((st-1.802)/.402);
  if(uncover>.36)draw(SHADOW,pos[i],base[i]+S*.05,(.115-.047*air)*S,0,0,.89-.74*air,-1);
  beginDancer(i,pos[i],base[i]-jump[i],S*depth);
  feetAt(i,st,en);
  if(scene==19)stageSteps(j,sec);
  if(scene!=17||!specialPose(i,st,en)){
   // Only a grounded shoe produces a crisp contact shadow.
   for(int k=0;k<2;k++){
    double contact=gate(.955,.998,footY[k])*(1-patUp);
    if(contact>0&&uncover>.16)draw(SHADOW,pos[i]+footX[k]*S,base[i]+.018*S,S*.034,0,0,.78*contact,-1);
   }
   modelPose(i,st,en,patUp,0);
  }
  curtain(-100000);
  if(danceFX&&scene!=20){
  if(scene==17&&st>4.93&&st<5.46)mark(i,0,(st-4.93)/.53);
  if(scene==18&&st<.61)draw(HEART,pos[i]+.27*S,base[i]-(.95+.19*st)*S,.096*S,0,.09,1-gate(.21,.60,st),-1);
  if(scene==19&&j>0){
   double a=j==1?.89:j==2?2.39:4.26;
   if(st>a&&st<a+.61)mark(i,1,(st-a)/.61);
  }
  if(uncover>.8&&now-tapTime[i]<.92)mark(i,1,(now-tapTime[i])/.92);
  }
  if(showNames){
   double names=scene==19?gate(4.08,4.8,sec):1;
   draw(NAME+i,pos[i],base[i]+.222*S,.197*S,0,0,names,i+4);
  }
  if(danceFX&&scene!=20&&(scene!=17||sec<2.74||sec>4.93)&&uncover>.9)
   noteTrail(i,st,beat,gate(0,.4,sec)*gate(0,.32,finish));
 }
}

static void danceStage(void){danceCast(3);}
