// 小伙伴的动作编排。坐标单位为像素，y 为脚底。C 和本地预览共用此源文件。
// 画面后端实现 draw(id, x, y, height, flip, angle, alpha, hitTarget) 和 sine(t)。
static double W,H,S,center,ground,t,now,rest,autoDelay;
static int standStill=0,scene,previous,actor,friendId,helper1,helper2,grabbed=-1;
static int autoPlay=1,showNames=1,showWords=1,rounds=0,quiet=0;
static double pos[4],base[4],speed[4],toX[4],wave[4],jump[4],kick[4];
static double tapTime[4],extra[4],heldX,heldY,iniX,iniY,lastX,lastY,preX,preY;
static int facing[4],pose[4],phase[4],order[4],counter[4];
static int bubbleId=-1,speaker=0;
static double bubbleUntil,bubbleSince;
static double seed=98;
static double sizeFX[4],lean[4],spring[4],tilt[4],popAge[4],hoverTime[4],hoverUntil=0;
static double tossX,tossY,dragClock,throwAge,flingVX,flingVY;
static int thrown=-1,bumps,focus=-1,deckIndex=20;
static int deck[20],repeatLove=0,danceAll=0,performanceNo=0;
static double stageX[4],stageY[4];
static double mn(double a,double b){return a<b?a:b;}
static double mx(double a,double b){return a>b?a:b;}
static double clip(double a,double b,double c){return mx(b,mn(a,c));}
static double ab(double a){return a<0?-a:a;}
static int floorInt(double v){return (int)v;}
static double frac(double v){return v-floorInt(v);}
static double prng(void){seed=(floorInt(seed)*109+89)%65521;return seed/65521.0;}
static double soft(double u){u=clip(u,0,1);return u*u*(3-2*u);}
static double arc(double v){v=clip(v,0,1);return 4*v*(1-v);}
static double home(int i){return center+S*(i-1.5)*1.12;}
static void arrange(double x,double y){
 center=clip(x,2.31*S,W-2.31*S);ground=clip(y,2.34*S,H-0.27*S);
}
static void resetRoom(double w,double h,double size,double x,double y){
 W=w;H=h;S=mn(size,mn(W/4.83,H/2.68));arrange(x,y);
 grabbed=-1;thrown=-1;scene=0;standStill=0;danceAll=0;repeatLove=0;t=0;rest=0;autoDelay=0.68;bubbleId=-1;
 for(int i=0;i<4;i++){
  pos[i]=home(i);base[i]=ground;speed[i]=0;phase[i]=0;wave[i]=0;
  facing[i]=i>1;counter[i]=0;tapTime[i]=-8;extra[i]=0;
  spring[i]=1;tilt[i]=0;popAge[i]=2;hoverTime[i]=-9;
 }
}
static void say(int i,int id,double duration){
 speaker=i;bubbleId=id;bubbleSince=now;bubbleUntil=now+duration;
}
static void cast(int a,int b){
 actor=a;friendId=(a==b)?(a+1)%4:b;
 helper1=-1;helper2=-1;
 for(int j=0;j<4;j++){if(j!=actor&&j!=friendId){
  if(helper1==-1)helper1=j;else helper2=j;
 }}
 if(prng()<0.5){int tmp=helper1;helper1=helper2;helper2=tmp;}
 order[0]=actor;order[1]=friendId;order[2]=helper1;order[3]=helper2;
}
static void startGame(int id,int a,int b){
 if(grabbed!=-1)return;
 performanceNo++;danceAll=0;repeatLove=0;standStill=0;
 for(int i=0;i<4;i++){stageX[i]=(pos[i]-center)/S;stageY[i]=(base[i]-ground)/S;}
 scene=id;thrown=-1;t=0;rest=0;bubbleId=-1;rounds++;
 autoDelay=3.2+prng()*3.3;
 if(id>0)previous=id;
 if(a<0)a=floorInt(prng()*4);
 if(b<0)b=(a+1+floorInt(prng()*3))%4;
 cast(a,b);
 for(int i=0;i<4;i++){phase[i]=0;extra[i]=0;tapTime[i]=now-8;}
}
static void play(int id,int who,int other){
 quiet=0;startGame(id,who,other);
}
static void medley(void){play(17,0,1);danceAll=1;}
static void loopLove(void){play(20,0,1);repeatLove=1;}
static void pat(int id){
 if(id<0||id>3)return;
 if(scene==6){startGame(0,id,-1);say(id,LINE_WAKE,1.6);}
 else say(id,LINE_TOUCH+id*3+counter[id]%3,1.6);
 tapTime[id]=now;counter[id]++;rest=0;
}
static void greet(int id){
 if(id<0||id>3||id==focus||grabbed!=-1||scene||quiet||now<hoverUntil||thrown!=-1){focus=id;return;}
 focus=id;hoverTime[id]=now;hoverUntil=now+2.3;
 if(prng()<0.39)say(id,LINE_HELLO,1.04);
}
static void dragStart(int id,double x,double y){
 if(grabbed!=-1)return;
 if(id<4){startGame(0,id,-1);heldX=pos[id]-x;heldY=base[id]-y;}
 else {heldX=center-x;heldY=ground-y;}
 dragClock=now;tossX=0;tossY=0;grabbed=id;iniX=x;iniY=y;lastX=x;lastY=y;preX=x;preY=y;
}
static void dragging(double x,double y){
 if(grabbed<0)return;
 double age=now-dragClock;
 if(age>0.09){tossX=0;tossY=0;}
 if(age>=0.009){
  tossX=0.38*tossX+0.62*(x-preX)/age;
  tossY=0.38*tossY+0.62*(y-preY)/age;
  preX=x;preY=y;dragClock=now;
 }
 lastX=x;lastY=y;
 if(grabbed>=4){
  double cx=center,cy=ground;arrange(x+heldX,y+heldY);
  for(int k=0;k<4;k++){pos[k]+=center-cx;base[k]+=ground-cy;}
 }else{
  pos[grabbed]=clip(x+heldX,0.49*S,W-0.49*S);
  base[grabbed]=clip(y+heldY,S,H-0.22*S);
 }
}
static void releaseDrag(void){
 int i=grabbed;grabbed=-1;if(i<0||i>=4)return;
 double best=0.72*S;int other=-1;
 for(int j=0;j<4;j++){if(j!=i){
  double d=ab(pos[i]-pos[j])+ab(base[i]-base[j])*0.63;
  if(d<best){best=d;other=j;}
 }}
 if(other>=0){play(4,i,other);}
 else if(!quiet&&now-dragClock<0.11&&ab(tossX)+ab(tossY)>S*2.75){
  thrown=i;throwAge=0;bumps=0;rest=0;speed[i]=0;
  flingVX=clip(tossX*0.74,-8*S,8*S);
  flingVY=clip(tossY*0.72-1.36*S,-5.5*S,2.6*S);
  say(i,LINE_FLY,0.82);
 }
 else {popAge[i]=0;extra[i]=clip(pos[i]-home(i),-0.55*S,0.55*S);rest=0;say(i,LINE_LAND,1.25);}
}
static void stageQuiet(int on){
 quiet=on;startGame(0,0,1);
}
static void choose(void){
 // Shuffle a complete set instead of repeatedly drawing the same scene.
 if(deckIndex>=20){
  for(int i=0;i<20;i++)deck[i]=i+1;
  for(int j=19;j>0;j--){
   int k=floorInt(prng()*(j+1)),hold=deck[j];deck[j]=deck[k];deck[k]=hold;
  }
  deckIndex=0;
 }
 if(deck[deckIndex]==previous&&deckIndex<19){
  int h=deck[deckIndex];deck[deckIndex]=deck[deckIndex+1];deck[deckIndex+1]=h;
 }
 int id=deck[deckIndex];deckIndex++;
 startGame(id,-1,-1);
}
static void lineAt(double u,int person,int id,double sec){
 if(t>=u&&t-u<sec&&now-t+u>bubbleSince+0.0001)say(person,id,sec-(t-u));
}
static int look(int a,int b){return pos[b]<pos[a]?1:0;}
static void air(int i,double u,double h){
 if(u>=0&&u<=1){jump[i]+=S*h*arc(u);pose[i]=2;}
}
static void mark(int i,int type,double u){
 if(u<0||u>1)return;
 for(int k=0;k<6;k++){
  double a=k*1.047198+i*0.93;
  double dx=sine(a)*(0.12+0.53*u);
  double dy=sine(a+1.570796)*u*0.42+u*0.76-0.83*u*u;
  double h=(0.12+0.04*sine(k+3))*(1-u*0.36);
  draw(type==0?(k%2?STAR:FLUFF):HEART,pos[i]+S*dx,base[i]-S*(0.62+dy)-jump[i],S*h,0,(k%2?-1:1)*u*2,1-soft((u-0.56)/0.44),-1);
 }
}
static void pillow(int a,int b,double offset,int pass){
 double u=t-offset;
 if(u>=0&&u<0.94){facing[a]=look(a,b);pose[a]=5;kick[a]=(facing[a]?1:-1)*S*0.065*sine(u*3.34);}
 if(u>=0.94&&u<1.64){
  facing[a]=look(a,b);pose[a]=10;kick[a]=(facing[a]?-1:1)*S*0.08;
  if(u<1.26)jump[a]+=S*0.08*arc((u-0.94)/0.32);
 }
 if(u>0.54&&u<1.66){pose[b]=u<1.47?0:8;facing[b]=look(b,a);}
 if(u>=1.66&&u<2.57){
  double r=(u-1.66)/0.91;
  facing[b]=look(b,a);pose[b]=6;
  kick[b]=(facing[b]?1:-1)*S*0.16*arc(mn(1,r*1.44));
  jump[b]=S*0.12*arc(r*2.8);
 }
 if(!pass&&u>=1.66&&u<2.70){pose[a]=11;}
}
static void flight(int a,int b,double offset){
 double u=t-offset;
 if(u>=0.94&&u<1.66){
  double p=(u-0.94)/0.72,dir=pos[a]<pos[b]?1:-1;
  double x=pos[a]+dir*S*0.31+(pos[b]-pos[a]-dir*S*0.44)*p;
  double y=base[a]+(base[b]-base[a])*p-S*(0.36+0.08*p+0.77*arc(p));
  draw(PILLOW,x,y,0.235*S,0,dir*(p*5.5-0.3),1,-1);
 }
 if(u>=1.66&&u<2.56){
  double p=(u-1.66)/0.9;
  mark(b,0,p);
  for(int k=0;k<3;k++)draw(STAR,pos[b]+S*0.23*sine(k*2.0944+p*7),base[b]-S*(0.91+0.054*sine(k*2.0944+p*7+1.57))-jump[b],S*0.11,0,p*3,1-soft(3*p-2),-1);
 }
}
static void volley(double u,int pass){
 if(u<0||u>=6.4)return;
 int k=floorInt(u/0.8),a=order[k%4],b=order[(k+1)%4];
 double p=frac(u/0.8);
 if(!pass){
  facing[a]=look(a,b);facing[b]=look(b,a);
  if(p<0.5){pose[a]=10;jump[a]=S*0.11*arc(2*p);}
  else pose[a]=11;
  if(p>0.5)pose[b]=10;
  if(k>0&&p<0.25)kick[a]=(facing[a]?1:-1)*S*0.05*arc(4*p);
 }else{
  double dir=pos[a]<pos[b]?1:-1;
  double span=ab(pos[a]-pos[b])/S;
  double y1=base[a]-S*0.37,y2=base[b]-S*0.37;
  for(int j=3;j>=0;j--){
   double r=mx(0,p-j*0.045);
   double x=pos[a]+dir*S*0.29+(pos[b]-pos[a]-dir*S*0.58)*r;
   double y=y1+(y2-y1)*r-S*(0.64+0.088*span)*arc(r);
   draw(j==0?BALL:SPARK,x,y,(j==0?0.26:(0.13-j*0.025))*S,0,u*6.7,j==0?1:0.74-j*0.14,-1);
  }
 }
}
// Winter round. Both pairs roll snow, stack two balls, dress the snowman, then start throwing.
static void snowShot(int a,int b,double begin,int pass){
 double u=t-begin,dir=a<b?1:-1;
 if(u<0||u>=2.08)return;
 if(!pass){
  if(u<0.23)pose[a]=12;
  else if(u<0.72)pose[a]=13;
  else if(u<1.16){pose[a]=14;jump[a]=0.12*S*arc((u-0.72)/0.44);}
  if(u>=1.43){pose[b]=15;kick[b]=dir*S*0.082*arc((u-1.43)/0.65);}
 }else if(u>=0.72&&u<1.43){
  double p=(u-0.72)/0.71;
  for(int i=3;i>=0;i--){
   double r=mx(0,p-0.031*i);
   double x=pos[a]+dir*S*0.34+(pos[b]-pos[a]-dir*S*0.37)*r;
   double y=ground-S*(0.44+0.22*r+0.89*arc(r));
   draw(SNOWBALL,x,y,(0.15-i*0.031)*S,0,r*7,1-i*0.22,-1);
  }
 }else if(u>=1.43){
  double q=(u-1.43)/0.65;
  for(int i=0;i<11;i++){
   double dx=sine(i*16.45)*q*0.46,dy=sine(i*2.513)*q*0.38+q*0.83-1.1*q*q;
   draw(i%3==0?FLAKE:SNOWBALL,pos[b]+dx*S,ground-(0.62+dy)*S,(0.072+(i%4)*0.012)*(1-q*0.68)*S,0,q*i,1-soft(q),-1);
  }
 }
}
static void snowScene(int pass){
 double alpha=soft(t*1.8)*(1-soft((t-15.9)/0.88));
 if(pass==0){
  lineAt(0.12,0,LINE_SNOW,1.9);lineAt(2.1,1,LINE_ROLL,1.48);
  lineAt(3.77,2,LINE_NOSE,1.37);lineAt(5.23,3,LINE_SCARF,1.5);
  lineAt(6.88,2,LINE_READY,1.2);lineAt(8.4,0,LINE_COLD,1.24);
  lineAt(10.2,1,LINE_AIM,1.3);lineAt(12.77,3,LINE_ATTACK,1.18);
  lineAt(14.52,0,LINE_FIVE,1.45);
  for(int i=0;i<4;i++){
   facing[i]=i>1?1:0;
   if(t<2.88&&t>0.51){
    if(i==1||i==2){pose[i]=12;jump[i]=S*(0.012+0.012*sine(t*12));}
    else {pose[i]=10;kick[i]=0.028*S*sine(t*9);}
   }
   if(i==1&&t>=2.88&&t<4.05)pose[i]=10;
   if(i==2&&t>=2.88&&t<4.62){pose[i]=10;air(i,(t-3.02)/0.78,0.18);}
   if(i==3&&t>=4.43&&t<5.46)pose[i]=10;
   air(i,(t-5.52-i*0.09)/0.67,0.19);
   if(t>14.4){pose[i]=11;air(i,(t-14.42-0.12*i)/0.64,0.22);}
  }
 }else if(pass==1){
  draw(DRIFT,center,ground+0.059*S,S*0.235,0,0,alpha,-1);
  for(int i=0;i<35;i++){
   double q=frac(t*(0.23+0.02*(i%6))+i*0.3215);
   double xx=center+S*((frac(i*0.61804)*4.25-2.125)+0.075*sine(t*1.8+i));
   double yy=ground-S*(1-q)*1.99;
   draw(i%5==0?FLAKE:SNOWBALL,xx,yy,S*(0.022+0.013*(i%5)),0,0.66*t+i,alpha*mn(1,mn(q,1-q)*8.0)*0.88,-1);
  }
 }else{
  double p=soft((t-0.48)/2.55),q=soft((t-0.70)/2.38),up=soft((t-3.08)/0.85);
  double ax=center-S*0.94*(1-p),ay=ground-S*0.006;
  double bx=center+S*(1.00-0.485*q)*(1-up),by=ground-S*(0.46*up+0.32*arc(up));
  draw(SNOWBALL,ax,ay,S*(0.105+0.485*p),0,5.18*(p-1),alpha,-1);
  draw(SNOWBALL,bx,by,S*(0.09+0.365*q),0,5.4*(1-q),alpha,-1);
  if(t>3.94)draw(FACE,center,ground-S*0.575,S*0.18,0,0,alpha*soft((t-3.94)/0.23),-1);
  if(t>4.33){
   double u=soft((t-4.33)/0.48);
   draw(CARROT,center+S*(0.071+0.38*(1-u)),ground-S*(0.619+0.045*u+0.16*arc(u)),S*0.078,0,-0.05,alpha,-1);
  }
  if(t>4.79){
   double u=soft((t-4.79)/0.44);
   draw(SCARF,center+S*0.025,ground-S*(0.211+0.61*(1-u)),S*0.351,0,0.18*(1-u),alpha*u,-1);
  }
  if(t>5.09){
   double u=soft((t-5.09)/0.48);
   draw(CAP,center-0.022*S,ground-S*(0.806+0.51*(1-u)),S*0.319,0,-0.11+0.28*(1-u),alpha*u,-1);
  }
 }
 if(pass!=1){
  snowShot(2,0,6.88,pass);snowShot(1,3,7.68,pass);
  snowShot(0,2,9.04,pass);snowShot(3,1,9.75,pass);
  snowShot(1,2,11.05,pass);snowShot(3,0,11.08,pass);
  snowShot(0,3,12.42,pass);snowShot(2,1,12.50,pass);
 }
}
static void festival(int pass){
 double intensity=soft(t*2)*(1-soft(t-13.65));
 double u=t-4.15;
 if(pass==0){
  lineAt(0.1,2,LINE_YEAR,1.43);lineAt(1.87,0,LINE_POP,1.41);
  lineAt(3.98,3,LINE_LION,1.58);lineAt(7.49,0,LINE_SWAP,1.24);
  lineAt(12.23,1,LINE_WISH,2.19);
  for(int i=0;i<4;i++){
   facing[i]=i>1?1:0;
   if(t>0.1&&t<1.34&&i==1)pose[i]=10;
   if(t>1.36&&t<3.82){pose[i]=16;jump[i]=S*0.062*arc(frac(t*3.5+i*0.12));}
   if(u>0&&u<7.65){
    int outer=i==0||i==3;
    int lion=(u<3.85)?!outer:outer;
    double beat=frac(u*1.92+i*0.05);
    if(lion){
     double p=frac(u/1.925+(i<2?0:0.09));
     pose[i]=p<0.22?21:p<0.31?18:p<0.65?22:p<0.86?23:18;
     jump[i]=S*(0.32*arc((p-0.31)/0.34)+0.055*arc((p-0.65)/0.21));
     kick[i]=(i<2?1:-1)*S*0.13*sine(6.283*p-1.8);
    }else{
     pose[i]=beat>0.50?17:20;jump[i]=S*0.018*arc(frac(beat*2));
    }
   }
   if((t>7.44&&t<8.58)||(t>11.32&&t<12.19)){
    int returning=t>11;
    double q=returning?(t-11.32)/0.87:(t-7.44)/1.14;
    int flies=(i==0||i==3)?returning:1-returning;
    facing[i]=returning?1-i%2:i%2;
    if(flies){pose[i]=23;jump[i]=S*0.72*arc(q);}
    else{pose[i]=(q<0.5?17:20);jump[i]=S*0.04*arc(frac(q*2));}
   }else if(t>=12.19){pose[i]=19;jump[i]=0.037*S*arc(frac(t*1.42));}
  }
 }else{
  for(int i=-1;i<=1;i+=2)draw(LIGHT,center+i*S*1.944,ground-S*(1.33+0.055*sine(t*3+i)),S*0.423,0,0.12*sine(3*t),intensity,-1);
  if(t<4.1){
   double y=ground-S*1.39;
   for(int j=0;j<12;j++){
    double when=1.35+(11-j)*0.212;
    double xx=center+(j%2?1:-1)*S*0.071;
    double yy=y+S*(0.14+0.094*j);
    if(t<when)draw(CRACKER,xx,yy,S*0.218,0,j%2?-0.62:0.62,intensity,-1);
    else if(t<when+0.52){
     double r=(t-when)/0.52;
     if(r<0.42)draw(STAR,xx,yy,S*(0.31-r*0.43),0,r*2,1-r,-1);
     for(int k=0;k<9;k++){
      double ang=k*0.6981+j;
      draw(k%2?PAPER:SPARK,xx+S*0.51*r*sine(ang),yy+S*(r*r*0.29-0.4*r*sine(ang+1.571)),0.072*S,0,r*7+ang,1-soft(r),-1);
     }
    }
   }
  }
  if(t>4.4)for(int k=0;k<39;k++){
   double r=frac((t-4.4)*(0.266+0.05*(k%5))+0.413*k);
   double a=soft((t-4.4)*1.17)*intensity*mn(1,mn(r,1-r)*6);
   double x=center+S*(4.22*(frac(k*0.618)-0.5)+0.127*sine(k+t*3));
   draw(k%6==0?COIN:(k%2?PAPER:STAR),x,ground-S*2.1*(1-r),S*(k%6==0?0.112:0.074),0,k+t*4,a,-1);
  }
 }
}
#include "shows.h"

static void flyStep(int i,double dt){
 throwAge+=dt;
 int steps=dt>0.042?4:dt>0.02?2:1;
 double sub=dt/steps;
 for(int k=0;k<steps;k++){
  pos[i]+=flingVX*sub;
  base[i]+=flingVY*sub+5.9*S*sub*sub;
  flingVY+=11.8*S*sub;
  if(pos[i]<0.49*S){pos[i]=0.49*S;flingVX=ab(flingVX)*0.65;}
  if(pos[i]>W-0.49*S){pos[i]=W-0.49*S;flingVX=-ab(flingVX)*0.65;}
  if(base[i]<S){base[i]=S;flingVY=ab(flingVY)*0.48;}
  if(base[i]>=ground&&flingVY>0){
   base[i]=ground;flingVY*=-0.42;flingVX*=0.71;bumps++;popAge[i]=0;
   if(bumps>=3||flingVY>-S*0.84)break;
  }
 }
 pose[i]=bumps?11:6;lean[i]=clip(0.042*flingVX/S,-0.30,0.30);
 if(bumps>=3||(bumps&&base[i]>=ground&&ab(flingVY)<S*0.84)||throwAge>2.8){
  thrown=-1;rest=0;popAge[i]=0;say(i,LINE_BOUNCE,1.12);
 }
}
static void moveTo(int i,double dt){
 if(grabbed==i){pose[i]=6;speed[i]=0;lean[i]=clip(tossX/S*0.04,-0.21,0.21);return;}
 if(i==thrown){flyStep(i,dt);return;}
 double dist=toX[i]-pos[i],limit=dt*S*5.42;
 double target=clip(dist*20.0,-S*5.42,S*5.42);
 double change=dt*S*32;
 speed[i]+=clip(target-speed[i],-change,change);
 double step=speed[i]*dt;
 if(step*dist>=0&&ab(step)>=ab(dist)){step=dist;speed[i]=0;}
 pos[i]=clip(pos[i]+step,S*0.47,W-S*0.47);
 double v=ground-base[i];base[i]+=clip(v,-limit,limit);
 double pace=ab(speed[i])/S;
 if(pace>0.32){
  facing[i]=speed[i]<0?1:0;
  wave[i]+=ab(step)/S*0.51+dt*0.88;
  double phaseRun=frac(wave[i]);
  int frame=floorInt(phaseRun*4);
  pose[i]=24+frame;
  jump[i]=S*(0.007+0.066*arc(frac(phaseRun*2-0.20+1)));
  lean[i]=clip(speed[i]/S,-4,4)*0.014;
 }
 if(ab(v)>S*0.055)pose[i]=2;
}
static void renderPet(int i,double dt){
 int p=pose[i];
 double h=1;
 if(p==3)h=0.86;
 if(p==4||p==9||p==1||p==2)h=0.97;
 if(p==6)h=0.82;
 if(p==7)h=0.91;
 if(p==12)h=0.816;
 if(p==15||p==16)h=0.925;
 if(p==21)h=0.83;
 if(p==18||p==22||p==23)h=1.09;
 if(p>=24&&p<=27)h=(p==25||p==27)?0.905:0.969;
 if(p>=32&&p<=35)h=0.86;
 if(p==36)h=1.12;
 if(p==38)h=0.958;
 // Continue breathing on seated and sleeping poses. Small changes in angle settle over time.
 double beat=now*(p==3?1.89:2.57)+i*1.87;
 double breath=p==0||p==8||p==3||p==33||p==34||p==35||p==38?0.009*sine(beat):0;
 if(p==0||p==8||p==3||p==33||p==34||p==35)lean[i]+=0.019*sine(beat*0.76);
 double x=pos[i]+kick[i],y=base[i]-jump[i];
 popAge[i]+=dt;
 double rebound=popAge[i]<0.4?(-0.078*sine(popAge[i]*20)*soft((0.40-popAge[i])/0.32)):0;
 double tap=now-tapTime[i];
 if(tap>=0&&tap<0.15)rebound-=0.066*arc(tap/0.15);
 double desired=h*(1+breath+rebound)*sizeFX[i];
 spring[i]+=(desired-spring[i])*mn(1,dt*(p>=24&&p<28?41:25));
 tilt[i]+=(lean[i]-tilt[i])*mn(1,dt*20);
 x-=S*0.35*tilt[i];

 // Only turn side-on poses. The cat's eyes and asymmetrical hair ornaments stay consistent in front view.
 int flip=(p==1||p==4||p==5||p==9||p==10||p==12||p==13||p==14||p==17||p==20||p==23||(p>=24&&p<=27)||p==37||p==39)?facing[i]:0;
 draw(i*40+p,x,y,S*spring[i],flip,tilt[i],1,i);
 if(p==3){
  double u=frac(now*0.75+i*0.37);
  draw(SNOOZE,x+S*(0.18+0.11*u),y-S*(0.75+0.28*u),S*(0.11+0.06*u),0,0.15*sine(now*2.3),arc(u),-1);
 }
 if(now-tapTime[i]<0.92)mark(i,1,(now-tapTime[i])/0.92);
}
#include "choreo.h"
static void stepFrame(double delta){
 double dt=clip(delta,0.0,0.07);
 now+=dt;t+=scene>=17?mx(delta,0.0):dt;rest+=dt;
 if(!scene&&autoPlay&&!quiet&&grabbed==-1&&thrown==-1&&rest>autoDelay){
  if(rounds==0)medley();else choose();
 }
 // A name drag may cross a track boundary. Preserve the held handle,
 // carry fractional frame time and let the new performance re-seek audio.
 while(scene>=17&&t+1e-9>=danceLength(scene)){
  double more=mx(0,t-danceLength(scene));
  int handle=grabbed;
  grabbed=-1;
  if(danceAll&&scene<20){
   startGame(scene+1,0,1);danceAll=1;t=more;
  }else if(scene==20&&repeatLove){
   loopLove();t=11.72*frac(more/11.72);
  }else startGame(0,0,1);
  grabbed=handle;
 }
 if(scene>=17){danceStage();return;}
 if(standStill){
  for(int i=0;i<4;i++){
   pos[i]=home(i);base[i]=ground;
   beginDancer(i,pos[i],ground,S);naturalFeet(i);modelPose(i,0,0,0,1);
   if(showNames)draw(NAME+i,pos[i],ground+.222*S,.197*S,0,0,1,i+4);
  }
  return;
 }
 if((scene==8&&t>14.7)||(scene==1&&t>9.45)||(scene==2&&t>8.62)||(scene==3&&t>8.44)||
    (scene==9&&t>12.83)||(scene==10&&t>9.74)||(scene==11&&t>10.33)||(scene==12&&t>9.94)||
    (scene==13&&t>9.4)||(scene==14&&t>10.16)||(scene==15&&t>9.13)||(scene==16&&t>9.19)||
    (scene==4&&t>4.27)||(scene==5&&t>6.8)||(scene==6&&t>12.3)||(scene==7&&t>16.85))startGame(0,0,1);
 int a=actor,b=friendId,c=helper1,d=helper2;
 for(int i=0;i<4;i++){
  pose[i]=(frac(now/(3.17+i*0.296)+0.23*i)>0.949)?8:0;
  lean[i]=0;sizeFX[i]=1;kick[i]=0;jump[i]=0;toX[i]=home(i);
  if(scene==0&&!quiet){
   toX[i]+=extra[i]*(1-soft((rest-0.33)/1.41));
   toX[i]+=S*0.077*sine(now*0.87+i*3.2)*soft(rest*1.2);
   double moment=frac(now/16.8+i*0.235);
   if(moment>0.91)pose[i]=11;
   if(moment>0.49&&moment<0.67)pose[i]=i==0?35:i==1?38:i==2?33:34;
   double hover=now-hoverTime[i];
   if(hover>=0&&hover<0.79&&grabbed<0&&thrown<0){
    pose[i]=11;jump[i]=S*0.095*arc(hover/0.52);
   }
  }
  if(scene==8){
   double swap=soft((t-7.44)/1.14)-soft((t-11.32)/0.87);
   toX[i]=home(i)+(i%2?-1:1)*S*swap*1.12;
  }
  if(scene==7){
   double dir=i<2?-1:1;
   double pad=mn(2.43,mn(center,W-center)/S)-0.49;
   double offset=(i==0||i==3)?pad:1.256-0.54*soft((t-0.55)/2.55)+0.09*soft((t-5.26)/0.63);
   if(t>6.4&&t<14.45)offset+=0.041*sine(t*7.33+i*3.14);
   toX[i]=center+dir*offset*S;
  }
 }
 if(scene==4){
  double gap=0.54-0.175*soft((t-0.87)/0.49)+0.167*soft((t-2.24)/0.49);
  toX[a]=center-(1.13+gap)*S;toX[b]=center-(1.13-gap)*S;
  toX[c]=center+(1.13-gap)*S;toX[d]=center+(1.13+gap)*S;
 }
 if(scene==2&&t<7.65){
  double edge=clip(center,2.25*S,W-2.25*S);
  double wide=mn(3.8,mn(W/S*0.5-0.53,2.16+0.52*mn(center/S-2.24,(W-center)/S-2.24)));
  double mid=clip(edge,(wide+0.5)*S,W-(wide+0.5)*S);
  for(int j=0;j<4;j++){
   int k=order[j];
   double u=(t-0.88)*1.64+1.32-j*1.571;
   toX[k]=mid+wide*S*sine(u);
  }
 }
 for(int i=0;i<4;i++){moveTo(i,dt);}
 if(scene==1){
  pillow(a,b,0.48,0);pillow(b,a,3.05,0);pillow(c,a,5.82,1);pillow(d,b,5.92,1);
  lineAt(0.26,a,LINE_PILLOW,1.39);lineAt(2.13,b,LINE_HIT,1.13);
  lineAt(3.33,b,LINE_BACK,1.24);lineAt(4.72,a,LINE_OOPS,1.2);
  lineAt(6.01,c,LINE_JOIN,1.28);lineAt(8.29,d,LINE_PEACE,1.05);
  for(int i=0;i<4;i++)air(i,(t-8.45-i*0.092)/0.57,0.21);
 }
 if(scene==2){
  lineAt(0.10,a,LINE_RUN,1.06);lineAt(2.34,b,LINE_TAG,1.14);
  lineAt(4.53,c,LINE_FAST,1.2);lineAt(7.72,d,LINE_WIN,0.82);
  if(t>0.80&&t<7.64)for(int j=0;j<4;j++){
   int i=order[j];double u=(t-0.88)*1.64+1.32-j*1.571;
   double v=sine(u+1.570796);
   if(v>0.2){jump[i]+=S*0.69*soft((v-0.2)/0.68);if(v>0.85)pose[i]=2;}
  }
 }
 if(scene==3){
  lineAt(0.23,a,LINE_PASS,1.01);lineAt(2.14,c,LINE_HERE,1.03);
  lineAt(5.27,d,LINE_AGAIN,1.08);lineAt(7.20,a,LINE_GOOD,1.12);
  volley(t-0.68,0);
  for(int i=0;i<4;i++)air(i,(t-7.14-i*0.10)/0.63,0.26);
 }
 if(scene==4){
  lineAt(0.25,a,LINE_HI,1.13);lineAt(1.53,b,LINE_CLAP,1.25);lineAt(2.96,d,LINE_YEAH,1.14);
  if(t>=0.82&&t<2.53){
   for(int i=0;i<4;i++){facing[i]=(i==b||i==d)?1:0;pose[i]=10;jump[i]=0.12*S*arc((t-1.08)/0.64);}
  }
  if(t>2.63)for(int i=0;i<4;i++){pose[i]=11;air(i,(t-2.75-i*0.12)/0.59,0.22);}
 }
 if(scene==5){
  lineAt(0.1,0,LINE_RICE,1.62);lineAt(1.98,3,LINE_SLOW,1.66);lineAt(3.9,0,LINE_MORE,1.55);lineAt(5.57,2,LINE_FULL,1.13);
  for(int i=0;i<4;i++){double u=t-i*0.23;
   if(u>0.2&&u<5.5){pose[i]=7;jump[i]=S*(0.012+0.012*sine(u*9.4));}
   if(u>=5.5)pose[i]=11;
  }
 }
 if(scene==6){
  lineAt(0.22,3,LINE_SLEEP,1.5);lineAt(1.86,0,LINE_DREAM,1.51);
  for(int i=0;i<4;i++){
   if(t>=0.56+i*0.47&&t<10.5+i*0.31){
    pose[i]=3;jump[i]=S*0.006*(1+sine(t*2.52+i));
   }
   air(i,(t-10.5-i*0.31)/0.56,0.12);
  }
 }
 if(scene==7)snowScene(0);
 if(scene==8)festival(0);
 if(scene>=9)performance(0);
 for(int i=0;i<4;i++){
  double u=now-tapTime[i];
  if(u>=0&&u<0.79&&grabbed!=i){
   pose[i]=11;air(i,(u-0.04)/0.45,0.24);
  }
  if(pose[i]==0||pose[i]==8)jump[i]+=S*0.008*(1+sine(now*2.89+i*1.21));
 }
 if(scene==7)snowScene(1);
 if(scene>=9)performance(1);
 for(int i=0;i<4;i++)if(grabbed!=i)
  draw(SHADOW,pos[i],base[i]+S*0.046,0.104*S,0,0,0.82-0.59*clip(jump[i]/S,0,1),-1);
 for(int pass=0;pass<2;pass++)for(int i=0;i<4;i++)if(grabbed!=i&&((jump[i]>0.19*S?1:0)==pass))renderPet(i,dt);
 if(grabbed>=0&&grabbed<4)renderPet(grabbed,dt);
 if(scene==1){flight(a,b,0.48);flight(b,a,3.05);flight(c,a,5.82);flight(d,b,5.92);}
 if(scene==3)volley(t-0.68,1);
 if(scene==4&&t>1.32&&t<2.5){mark(a,1,(t-1.32)/1.18);mark(d,1,(t-1.32)/1.18);}
 if(scene==7)snowScene(2);
 if(scene==8)festival(1);
 if(scene>=9)performance(2);
 if(showNames&&thrown<0&&!(scene==8&&((t>7.42&&t<8.6)||(t>11.3&&t<12.22)))&&!(scene==2&&t<8.1)&&!(scene==4&&t<2.86)){
  for(int i=0;i<4;i++)draw(NAME+i,pos[i],base[i]+0.222*S,S*0.197,0,0,1,i+4);
 }
 if(speaker>=0&&speaker<4&&bubbleId>=0&&now<bubbleUntil&&showWords&&grabbed<0){
  double q=soft((now-bubbleSince)/0.12)*soft((bubbleUntil-now)/0.16);
  double x=clip(pos[speaker],S*0.88,W-S*0.88);
  double y=base[speaker]-jump[speaker]-S*(mx(spring[speaker],0.79)+0.056*q);
  draw(bubbleId,x,mx(0.35*S,y),0.334*S,0,0,q,speaker);
 }
}
