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
static void feetAt(int i,double s,double rhythm){
 naturalFeet(i);
 if(scene==17){
  if(s<2.74){
   double jump0;
   // Takeoff at the low point of the preceding paw pump.
   jump0=.043*gate(-.2,3.9,dk[2]);
   footY[0]-=jump0;footY[1]-=jump0;
   footTurn[0]=.085*jump0/.043;footTurn[1]=-footTurn[0];
   footDip=-jump0;
  }else{
   double reach=gate(4.743,4.977,s)*(.881+.119*cosr(2*rhythm));
   double release=1-gate(7.605,7.822,s);
   reach*=release;
   double lift=gate(4.72,4.982,s)*release;
   footX[0]-=reach*(i==0?.116:i==1?.143:i==2?.121:.135);
   footY[0]-=lift*((i==2?.108:.058)+.012*cosr(2*rhythm+.61));
   footTurn[0]=.45*reach;
   footSwing[0]=reach;
   footRoll=reach*(i==1?.033:.08);footFront=0;
   if(reach>.048)footView[0]=reach>.49?3:2;
  }
 }else if(scene==18){
  double q=s;
  if(s>=4.32&&s<11.823)q=s-3.75*floorInt((s-.57)/3.75);
  if(s<.645){
   double close=1-gate(.18,.49,s);
   footX[0]+=.061*close;
   footY[0]-=.019*close;footY[1]-=.032*pulse(s,.32,.48,.64);
  }else if(s<11.823){
   double cross1=pulse(q,2.33,2.593,2.792),out=pulse(q,2.775,3.067,3.367);
   double reverse=pulse(q,3.342,3.555,3.82),cross2=pulse(q,3.775,4.068,4.318);
   double leftpath=gate(2.33,2.565,q)*(1-gate(3.09,3.367,q));
   double rightpath=gate(3.342,3.535,q)*(1-gate(4.12,4.318,q));
   swingShoe(i,0,leftpath,out,cross1,0);
   swingShoe(i,1,rightpath,0,cross2,reverse);
   if(q<2.32){
    footY[1]-=.018*pulse(q,.72,1.017,1.314);
    footY[0]-=.018*pulse(q,1.665,1.942,2.29);
   }
  }else{
   double a=pulse(s,11.83,12.093,12.36),b=pulse(s,12.37,12.594,12.867);
   double c=pulse(s,13.276,13.599,13.779),d=pulse(s,13.785,14.052,14.324);
   swingShoe(i,0,b+c+d,.253*b+.28*c+.512*d,0,0);
   swingShoe(i,1,a,.275*a,0,0);
  }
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
  part(k?PART_FOOT1:PART_FOOT0,shape(i,4+k),1,x-shape(i,4+k),y-1,r);
  return;
 }
 double h=i==0?.136:i==1?.142:i==2?.226:.134;
 if(v==3)h=i==2?.174:.119;
 if(v==1||v==2)h*=i==2?.832:.918;
 int sole=v==3&&scene==17;
 if(sole)h=i==2?.161:.113;
 double ux=x+0.5*h*sine(r),uy=y-.5*h*cosr(r);
 sprite(sole?TOE+i:SOCK+i*4+v,ux,uy,h,footCross[k]>.2?!k:k,r);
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
 double under=y-.006;
 part(PART_TRAIN,0,waist,x*.88,under,a*.5);
 lowerLeg(i,1-footFront);
 if(!swing)lowerLeg(i,footFront);
 part(PART_PLEAT0,0,waist,x,under,a+flutter);
 part(PART_PLEAT1,0,waist,x,under,a+flutter*.93);
 part(PART_APRON,0,waist,x,y,a);
 if(swing){
  int who=footFront;
  lowerLeg(i,who);
  if(scene!=17||footView[who]!=3)part(PART_LAP,0,waist,x,y,a);
 }
}
// Endpoints for the bent sleeves are solved in model space. The grip and
// grille follow the tilted mouth instead of using the fixed stage origin.
static double wristX[2],wristY[2],wristA[2],armH[2],grilleX,grilleY,grilleA;
static int handArt[2],hasMic;
static void shoulderPose(int i,int k,double x,double y,double s,double en){
 int n=k?7:5,side=k?1:-1;
 double u=rad(dk[n]*.88),f=rad(dk[n+1]);
 double sx=x+side*shape(i,8),sy=shape(i,9)+y+.007;
 double len=shape(i,11)*.78;
 double h=i==0?.159:i==1?.167:i==2?.157:.164;
 double ex=sx+side*len*sine(u),ey=sy+len*cosr(u);
 int v=dk[k?14:13]>.49?2:1;
 double heart=scene==18?1-gate(.195,.361,s):0;
 double sing=scene==17&&!k?gate(4.666,4.912,s):0;
 if(heart>0){
  // Each half-heart comes from a different wrist.
  f=ease(f,rad(251),heart);
  if(heart>.62)v=3;
  double tx=x+side*.018,ty=sy+.048;
  ex=ease(ex,tx-side*.70*h*sine(f),heart);
  ey=ease(ey,ty-.70*h*cosr(f),heart);
  u=ease(u,.63,heart);
 }
 if(sing>0){
  double tx=grilleX-.093*cosr(grilleA),ty=grilleY-.093*sine(grilleA);
  f=ease(f,rad(214),sing);
  ex=ease(ex,tx-side*.70*h*sine(f),sing);
  ey=ease(ey,ty-.70*h*cosr(f),sing);
  u=ease(u,1.291,sing);
  // Before the microphone reaches the lips it still travels with the fist.
  grilleX=ex+side*.70*h*sine(f)+.093*cosr(grilleA);
  grilleY=ey+.70*h*cosr(f)+.093*sine(grilleA);
  v=1;
 }
 // Keep the closed fist outside the eye line even when the head tilts.
 if(sing==0&&heart==0){
  double xhand=ex+side*.70*h*sine(f),yhand=ey+.70*h*cosr(f);
  double toward=1-gate(.161,.217,ab(xhand-grilleX-.024));
  double under=grilleY-.002+(xhand-grilleX-.024)*sine(rad(dk[4])*.83);
  ey+=toward*mx(0,under-yhand);
 }
 double upperH=i==1?.122:i==0?.111:.116;
 sprite(SLEEVE+i,(ex+sx)*.5,(ey+sy)*.5,upperH,k,-side*u);
 wristX[k]=ex+side*.34*h*sine(f);wristY[k]=ey+.34*h*cosr(f);
 wristA[k]=-side*f;handArt[k]=CUFF+i*4+v;armH[k]=h;
}
static void finishArms(void){
 for(int k=1;k>=0;k--){
  if(k==0&&hasMic){
   double distance=.066*1.675;
   sprite(DKARAOKE,grilleX-distance*cosr(grilleA),grilleY-distance*sine(grilleA),.066,0,grilleA);
  }
  sprite(handArt[k],wristX[k],wristY[k],armH[k],k,wristA[k]);
 }
}
static void modelPose(int i,double sec,double en,double patUp,int restPose){
 double chin=shape(i,0),neck=shape(i,1),waist=shape(i,2);
 double weight=restPose?0:1;
 double body=rad(dk[3])*.66*weight,face=rad(dk[4])*.83*weight;
 double dx=dk[1]*.0074*weight,dy=weight*(-dk[2]*.0043+.005*sine(2*en+.4));
 if(scene==17&&sec<2.74)dy=weight*(footDip+.016*(1-gate(-4,0,dk[2])));
 if(scene==18&&weight>0){
  // Shift over the stance foot slightly before the toe comes off the floor.
  double q=sec;
  if(sec>=4.32&&sec<11.823)q=sec-3.75*floorInt((sec-.57)/3.75);
  dx+=.023*(gate(2.15,2.387,q)*(1-gate(3.048,3.334,q))-gate(3.138,3.421,q)*(1-gate(4.05,4.31,q)));
 }
 double nod=weight*.005*sine(en*2-.67);
 double skirt=rad(dk[15])*.41*weight+footRoll;
 double hx=dx+(waist-chin)*sine(body),hy=dy+nod;
 double hx2=dx+(waist-neck)*sine(body);
 double hair=face*.42-weight*.051*sine(en-.38);
 double tail=weight*.094*sine(en-.79+i*.072);
 part(PART_INNER,0,neck,hx*.78,hy,hair*.62);
 if(!restPose)part(PART_LINING,0,neck,hx*.81,dy,hair*.76);
 part(PART_TAIL,.265,.789,hx*.74-(.789-chin)*sine(hair),dy,i==3?hair*.74:hair+tail*.55);
 part(PART_MANTLE,0,chin,hx*.74,dy,hair);
 part(PART_BODICE,0,waist,dx,dy,body);
 lowerOutfit(i,dx,dy,waist,skirt,.012*weight*sine(en-.572));
 if(restPose){
  part(PART_ARM0,-shape(i,8),neck,hx2,dy,body);
  part(PART_ARM1,shape(i,8),neck,hx2,dy,body);
 }else{
  grilleX=hx+cosr(face)*shape(i,6)-sine(face)*(shape(i,7)-chin)-.024;
  grilleY=hy+chin+sine(face)*shape(i,6)+cosr(face)*(shape(i,7)-chin)+.016;
  grilleA=-.157+.049*sine(en*2+.143);
  hasMic=scene==17&&sec>=4.706;
  shoulderPose(i,0,hx2,dy,sec,en);shoulderPose(i,1,hx2,dy,sec,en);
 }
 int look=restPose?0:dk[16]>1.6?2:dk[16]>.47?1:0;
 if(!restPose&&!look&&(frac((sec+.481*i)/2.57)>.961||patUp>.159))look=1;
 part(look==2?PART_SING:look?PART_JOY:PART_HEAD,0,chin,hx,hy,face);
 if(!restPose)finishArms();
}
// A single complete illustration is visible during each turn or tuck.
// There is no alpha overlap, and the right profile uses original artwork.
static int specialPose(int i,double sec,double en){
 int turn=TURN+4*i,roll=ROLLPOSE+4*i;
 if(sec>=1.728&&sec<2.353){
  double q=clip((sec-1.701)/.684,0,1),a=arc(q);
  double wave=sine(q*6.283185307),h=1-.045*a;
  double x=-.035*wave,y=1-.145*a-.5*h;
  int frame=sec<1.815?turn:sec<1.897?DRAWING+i*PARTS+PART_LEFT:
            sec<1.994?turn+1:sec<2.098?DRAWING+i*PARTS+PART_BACK:sec<2.191?turn+2:
            LAND+4*i;
  if(frame==LAND+4*i){h*=.957;y+=.014;x-=.019;}
  sprite(frame,x,y,h,0,-.064*wave);
  return 1;
 }
 if(sec<2.74||sec>=4.706)return 0;
 double flight=arc((sec-2.716)/.466),hop=arc((sec-3.182)/.437),skip=arc((sec-3.619)/.411);
 double tuck=gate(2.761,2.954,sec);
 double land=gate(4.018,4.191,sec);
 double u=clip((sec-2.824)/1.282,0,1);
 double theta=12.5663706*(.68*u+.32*soft(u));
 double rollX=.075*sine(6.283185*u)*tuck;
 double rise=gate(4.411,4.706,sec);
 double bow=arc((sec-4.169)/.438);
 double h=.958-.208*tuck-.035*land-.025*bow+.252*rise;
 double bob=.237*flight+.116*hop+.068*skip;
 if(sec<2.892){
  sprite(roll,.015-.044*tuck,1-.5*h-bob,h,0,.033+.32*tuck);return 1;
 }
 if(sec<4.075){
  double rocking=.044*sine(theta)*sine(theta);
  double offset=.016*sine(theta);
  int cell=sec>3.32&&sec<3.679?2:1;
  sprite(roll+cell,rollX,1-.5*h-bob-rocking-offset,h,0,theta);
  return 1;
 }
 int code=sec<4.188?LAND+i*4+1:sec<4.395?roll+3:sec<4.549?LAND+i*4+2:LAND+i*4+3;
 // The seated drawing faces the other side of the stage; retain the placement
 // of the asymmetric flower and knot in the front-facing recovery.
 int reverse=sec<4.188?1:0;
 sprite(code,0,1-h*.5-.005*bow,h,reverse,-.035*sine(en-.38)*(1-rise));
 return 1;
}
static double danceLength(int id){return id==17?7.825:id==18?14.60:12.50;}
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
// Stage displacement for a spreading step. Phase zero and one are double
// support. The lead foot changes from one side of the column to the other.
static double phaseAt(int a,double s){
 return clip((s-(a==0?.05:a==1?1.55:3.47))/(a==0?1.41:a==1?1.42:1.49),0,1);
}
static double formationX(int j,double sec){
 double x=(j-1.5)*.532;
 for(int a=0;a<3;a++)x+=(j>a?.244:-.244)*soft(phaseAt(a,sec));
 return x;
}
static double formationLift(int j,double sec){
 double z=0;
 for(int a=0;a<j;a++)z+=.077*(1-soft(phaseAt(a,sec)));
 return z;
}
static void stageSteps(int j,double sec){
 for(int a=0;a<3;a++){
  double v=phaseAt(a,sec);
  if(v<=0||v>=1)continue;
  double travel=j>a?.244:-.244;
  for(int k=0;k<=1;k++){
   int leading=(travel>0?k:1-k);
   double footPhase=0,up=0;
   for(int p=0;p<5;p++){
    if((p%2)==leading)continue;
    double q=clip(5*v-p,0,1);
    double dist=leading?soft(mn(1,(p+1.5)/5))-soft(mx(0,(p-.5)/5)):.5;
    footPhase+=dist*soft(q);
    up+=arc(q);
   }
   // The same lateral curves determine the root and both foot targets.
   double delta=footPhase-soft(v);
   footX[k]+=travel*delta;
   footY[k]+=(j>a?.077:0)*delta-.033*up;
   footTurn[k]+=(k?-.12:.12)*up;
  }
 }
}
static void danceStage(void){
 double beat=scene==19?60.0/130.0:60.0/128.0;
 double sec=t;

 double finish=danceLength(scene)-sec;
 // Street dance in the order of the four corresponding colours in the recording.
 for(int j=3;j>=0;j--){
  int i=scene==19?(j==0?3:j==1?0:j==2?2:1):j;
  double st=sec-(scene==19?j*.012:(i%2?.016:.004*i));
  double en=(st-(scene==19?.1:.041))*3.14159265/beat;
  double off=(i-1.5)*1.065,back=0,depth=1;
  double uncover=1;
  if(scene==19){
   uncover=j==0?1:gate(j==1?.05:j==2?1.55:3.47,j==1?1.46:j==2?2.97:4.96,sec);
   off=formationX(j,sec);back=formationLift(j,sec);
  }
  double x=center+S*off,y=ground-back*S;
  pos[i]=x;base[i]=y;
  double patUp=arc((now-tapTime[i])/.51);
  jump[i]=S*.129*patUp;speed[i]=0;pose[i]=0;tilt[i]=0;spring[i]=1;
  sampleDance(scene-17,st);
  if(scene==19){
   double peek=j==0?0:pulse(sec,j==1?.06:j==2?1.56:3.48,j==1?.673:j==2?2.19:4.09,j==1?1.46:j==2?2.97:4.96);
   dk[4]=dk[4]*(.45+.55*uncover)+2.6*sine(en*.5-j*.22)+8.4*peek;
   dk[1]=dk[1]*(.47+.53*uncover)+5.1*peek;
   dk[2]+=2.14*peek;
   dk[3]+=4.8*peek;
   dk[3]*=1.0-0.077*(j%3);
   dk[15]+=(j-1.5)*1.45;
  }
  double h=scene==17?.034:0;
  double air=mx(0,dk[2]*.01)+h;
  if(scene==17)air+=.29*arc((st-2.716)/.466)+.14*arc((st-1.701)/.717);
  draw(SHADOW,pos[i],base[i]+S*.05,(.115-.047*air)*S,0,0,.89-.74*air,-1);
  beginDancer(i,pos[i],base[i]-jump[i],S*depth);
  feetAt(i,st,en);
  if(scene==19)stageSteps(j,sec);
  if(scene!=17||!specialPose(i,st,en)){
   // Only a grounded shoe produces a crisp contact shadow.
   for(int k=0;k<2;k++){
    double contact=gate(.955,.998,footY[k])*(1-patUp);
    if(contact>0)draw(SHADOW,pos[i]+footX[k]*S,base[i]+.018*S,S*.034,0,0,.78*contact,-1);
   }
   modelPose(i,st,en,patUp,0);
  }
  if(danceFX){
  if(scene==17&&st>4.78&&st<5.31)mark(i,0,(st-4.78)/.53);
  if(scene==18&&st<.61)draw(HEART,pos[i]+.27*S,base[i]-(.95+.19*st)*S,.096*S,0,.09,1-gate(.21,.60,st),-1);
  if(scene==19&&j>0){
   double a=j==1?.89:j==2?2.39:4.26;
   if(st>a&&st<a+.61)mark(i,1,(st-a)/.61);
  }
  if(now-tapTime[i]<.92)mark(i,1,(now-tapTime[i])/.92);
  }
  if(showNames){
   double names=scene==19?gate(4.08,4.8,sec):1;
   draw(NAME+i,pos[i],base[i]+.222*S,.197*S,0,0,names,i+4);
  }
  if(danceFX&&(scene!=17||sec<2.74||sec>4.93)&&uncover>.9)
   noteTrail(i,st,beat,gate(0,.4,sec)*gate(0,.32,finish));
 }
}
