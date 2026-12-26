// Two linked painted sleeves and a wrist. Positive angles point away from
// the body on both sides. Tip angles lag the elbow on the way past centre.
static double wristX[2],wristY[2],wristA[2],armH[2],grilleX,grilleY,grilleA;
static double palmX[2],palmY[2],palmA[2],palmH[2];
static int handArt[2],handFlip[2],hasMic;
static void shoulderPose(int i,int k,double x,double y,double s,double en){
 int n=k?7:5,side=k?1:-1;
 double u=rad(dk[n]),f=rad(dk[n+1]);
 double sx=x+side*shape(i,8),sy=shape(i,9)+y+side*.059*sine(rad(dk[3]))+.006;
 double len=shape(i,11)*.89;
 double h=i==0?.173:i==1?.187:i==2?.179:.177;
 double ex=sx+side*len*sine(u),ey=sy+len*cosr(u);
 double heart=scene==18?1-gate(.226,.376,s):0;
 double sing=scene==17&&!k?gate(4.783,4.895,s):0;
 double salute=scene==18&&!k?gate(13.995,14.375,s):0;
 double open=dk[k?14:13];
 int v=open<.23?0:open<.68?1:2;
 double q=phraseTime(s);
 int low=scene==18&&q<2.33&&s<11.72&&dk[n+1]<128;
 if(low&&open>.65)v=3;
 double flex=rad((low?24*open:0)+7*sine(en-.58+k*1.7));
 if(scene==18&&s>11.72){
  double hip=gate(11.72,11.89,s)*(k?1:1-gate(13.63,13.918,s));
  // Elbows frame the pleats. The fist meets the waistband.
  ex=ease(ex,x+side*.186,hip);ey=ease(ey,shape(i,2)+y+.01,hip);
  f=ease(f,rad(258),hip);u=ease(u,rad(49),hip);
 }
 if(heart>0){
  f=ease(f,rad(243),heart);
  ex=ease(ex,x+side*.129,heart);ey=ease(ey,sy+.081,heart);
  u=ease(u,.33,heart);v=heart>.55?4:1;
 }
 if(sing>0){
  double tx=grilleX-.094*cosr(grilleA),ty=grilleY-.094*sine(grilleA);
  f=ease(f,rad(213),sing);flex*=1-sing;
  ex=ease(ex,tx-side*(.50*h+.027)*sine(f),sing);
  ey=ease(ey,ty-(.50*h+.027)*cosr(f),sing);
  u=ease(u,1.37,sing);v=0;
 }
 if(salute>0){
  f=ease(f,rad(178),salute);u=ease(u,.755,salute);
  ex=ease(ex,sx+side*.049,salute);ey=ease(ey,sy+.071,salute);
  h*=1-.18*salute;
  if(salute>.34)v=5;
 }
 double a=f+flex;
 double hand=(i==1?.111:.115)+.012*salute;
 double cx=ex+side*(.5*h*sine(f)+.31*hand*sine(a));
 double cy=ey+.5*h*cosr(f)+.31*hand*cosr(a);
 if(sing==0&&heart==0){
  double nearFace=1-gate(.198,.251,ab(cx-grilleX-.024));
  double limit=grilleY-.001+(cx-grilleX-.024)*sine(rad(dk[4])*.83);
  ey+=nearFace*mx(0,limit-cy);
 }
 sprite(SLEEVE+i,(ex+sx)*.5,(ey+sy)*.5,len+.035,k,-side*u);
 wristX[k]=ex+side*.30*h*sine(f);wristY[k]=ey+.30*h*cosr(f);
 wristA[k]=-side*f;armH[k]=h;
 palmX[k]=ex+side*(.50*h*sine(f)+.237*hand*sine(a));
 palmY[k]=ey+.50*h*cosr(f)+.237*hand*cosr(a);
 palmA[k]=-side*a;palmH[k]=hand;
 if(v==4){
  palmX[k]=x+side*(.021+.012*(1-heart));palmY[k]=sy+.029;
  palmA[k]=0;palmH[k]=.109;
 }
 handArt[k]=HAND+v;handFlip[k]=k;
 if(scene==19){
  // Elbow out: back of closed fist. Cheek-side wrist shows thumb edge.
  handArt[k]=KNUCKLE+(dk[n]>68?0:1);
 }else if(scene==18&&v!=4){
  if(v==0)handArt[k]=KNUCKLE+((s>=11.75||dk[n+1]<197)?0:1);
  if(v==1)handArt[k]=KNUCKLE+2;
  if(v==2){
   // On a cross the high hand faces the camera, the other is edge-on.
   double turn=gate(2.71,2.88,q)*(1-gate(3.23,3.45,q));
   if((k==0&&turn<.5)||(k==1&&turn>=.5))handArt[k]=KNUCKLE+3;
   else handFlip[k]=1-k;
  }
  // Keep the offering palm of the slow sway and heart unchanged.
  if(v==5)handArt[k]=KNUCKLE;
 }
 if(sing>0){
  grilleX=palmX[k]+.094*cosr(grilleA);
  grilleY=palmY[k]+.094*sine(grilleA);
 }
}
static void finishArms(void){
 for(int k=1;k>=0;k--){
  sprite(FOREARM+dkOwner,wristX[k],wristY[k],armH[k],k,wristA[k]);
  if(k==0&&hasMic){
   double distance=.066*1.675;
   sprite(DKARAOKE,grilleX-distance*cosr(grilleA),grilleY-distance*sine(grilleA),.066,0,grilleA);
  }
  sprite(handArt[k],palmX[k],palmY[k],palmH[k],handFlip[k],palmA[k]);
 }
}
