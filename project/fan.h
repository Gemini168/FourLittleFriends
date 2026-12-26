// Scene 20. 25 irregularly timed poses in a full right-left transfer.
// Separated foot contacts. The leading shoe moves first, the trailing shoe
// gathers on the downbeat, with double support around the transfer.
static double fanClock(double tick){return 25*frac(tick/25);}
static void fanFeet(int i){
 double q=fanClock(dk[7]);
 double lift=i==2?.038:i==1?.026:.029;
 double span=i==2?.047:.043;
 brush(1,q,.07,2.59,span,lift*.83);
 brush(0,q,2.67,5.86,span*1.29,lift);
 brush(0,q,7.17,11.63,-span*2.29,lift*.97);
 brush(1,q,11.77,15.12,-span,lift*.74);
 brush(1,q,15.91,18.99,-span*1.29,lift);
 brush(1,q,20.35,22.75,span*1.29,lift*.78);
 brush(0,q,22.83,24.95,span,lift*.81);
 footRoll=.019*dk[1];
}
// The forearm atlas has a soft ruff at 0.664 of its height. Pin the
// wrist there. The elbow can tuck behind the moving forearm but the
// distance to the wrist does not change as the hand turns.
static double facePinX,facePinY,fanGripX,fanGripY;
static void fanSleeve(int i,int k,double sx,double sy,double wx,double wy,double rot){
 double h=i==0?.171:i==1?.188:i==2?.178:.176;
 double rx=-sine(rot),ry=cosr(rot);
 double ex=wx-.49*h*rx,ey=wy-.49*h*ry;
 double len=shape(i,11)*.89;
 double ux=ex-sx,uy=ey-sy;
 // Unit length of the projected upper arm determines foreshortening.
 double length=.075;
 for(int n=0;n<4;n++)length=.5*(length+(ux*ux+uy*uy)/length);
 double nx=ux/(length+.00001),ny=uy/(length+.00001);
 double angle=nx*(1.007+.126*nx*nx+.337*nx*nx*nx*nx);
 if(ny<0)angle=(nx<0?-3.141593:3.141593)-angle;
 sprite(SLEEVE+i,(ex+sx)*.5,(ey+sy)*.5,clip(length+.044,len*.97,len*1.41),k,-angle);
 wristX[k]=wx-.164*h*rx;wristY[k]=wy-.164*h*ry;
 wristA[k]=rot;armH[k]=h;
}
static void fanArms(int i,double hx,double hy,double face,double hx2,double dy,double en){
 double ch=shape(i,0),mouthX=shape(i,6),mouthY=shape(i,7)-ch;
 double c=cosr(face),s=sine(face);
 double mouth=hx+c*mouthX-s*mouthY,lip=hy+ch+s*mouthX+c*mouthY;
 double sx=shape(i,8),sy=shape(i,9)+dy;
 double open=dk[5],across=dk[6];
 hasMic=0;
 // Right hand. Finger pads stay on the same spot in head space.
 facePinX=mouth+.024*s;facePinY=lip-.024*c;
 double a=face+.025*sine(en-.3);
 double size=i==0?.104:i==1?.097:i==2?.100:.101;
 double ca=cosr(a)*size/128,sa=sine(a)*size/128;
 palmX[0]=facePinX-18*ca-21*sa;palmY[0]=facePinY-18*sa+21*ca;
 palmA[0]=a;palmH[0]=size;handArt[0]=COVER+i;
 double rightX=facePinX-58*ca-46*sa,rightY=facePinY-58*sa+46*ca;
 fanSleeve(i,0,hx2-sx,sy,rightX,rightY,face-2.31+.038*sine(en-.21));
 // Nearly stationary forearm. The fingers travel in the picture plane
 // about a fixed wrist. The palm faces the dancer's right (screen left).
 double wx=.164-.008*across+.004*(open-.5);
 double wy=.061+.003*across-.002*open;
 fanGripX=mouth+c*wx-s*wy;fanGripY=lip+s*wx+c*wy;
 double elbow=face+3.031-.063*across+.031*(open-.5);
 fanSleeve(i,1,hx2+sx,sy,fanGripX,fanGripY,elbow);
 double flip=face-.568-.095*across+open*(1.135-.035*across);
 double hand=i==1?.110:.116;
 palmX[1]=fanGripX+.25*hand*sine(flip);palmY[1]=fanGripY-.25*hand*cosr(flip);
 palmA[1]=flip;palmH[1]=hand;
 handArt[1]=FAN+i*FAN_STEPS+floorInt(.5+12*open);
}
static void showFan(){
 for(int k=1;k>=0;k--){
  sprite(FOREARM+dkOwner,wristX[k],wristY[k],armH[k],k,wristA[k]);
  sprite(handArt[k],palmX[k],palmY[k],palmH[k],0,palmA[k]);
 }
}



