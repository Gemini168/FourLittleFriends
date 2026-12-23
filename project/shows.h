// The back layer is placed behind the cast, then a front layer draws the hand props.
static double windowFade(double u,double end){
 return soft(u*3)*soft((end-u)*3);
}
static void concert(int pass){
 double u=t-0.4,fade=windowFade(u,11.65);
 int solo=floorInt(mx(0,u)/2);
 int lead=solo==0?3:solo==1?1:solo==2?2:0;
 if(pass==0){
  lineAt(0.1,3,LINE_BAND,1.36);lineAt(2.5,1,LINE_SOLO,1.04);
  lineAt(5.86,2,LINE_TUNE,1.13);lineAt(11.4,0,LINE_ENDSONG,1.25);
 }
 if(u<0||u>11.65)return;
 for(int i=0;i<4;i++){
  double beat=u*2+0.09*i,v=frac(beat);
  int own=lead==i||solo>=4;
  if(pass==0){
   int frame=floorInt(beat+0.10)%4;
   if(i==3)frame=floorInt(4*u)%4;
   if(!own)frame=frame%2;
   pose[i]=28+frame;
   if(u>10.85)pose[i]=31;
   kick[i]=S*(own?0.053:0.025)*sine(3.1415926*beat)*fade;
   jump[i]=S*(own?0.092:0.027)*arc(v)*fade;
   if(u>10.9)jump[i]=S*0.33*arc((u-10.9)/0.72);
   lean[i]=0.057*sine(beat*3.1415926)*fade;
  }else if(pass==2){
   for(int j=0;j<2;j++){
    double r=frac(0.5*beat+j*0.5);
    double xx=pos[i]+(j?1:-1)*S*(0.32+0.17*r+0.07*sine(r*6.28));
    double yy=ground-S*(0.69+r*0.97);
    draw(NOTE+(i+j)%3,xx,yy,S*(own?0.19:0.116),0,sine(r*5)*0.48,fade*arc(r),-1);
   }
   if(own&&v<0.62)draw(SPARK,pos[i]+S*0.35,ground-S*(0.3+v*0.55),S*0.126,0,v*3,fade*arc(v/0.62),-1);
  }else if(own){
   double a=fade*(solo>=4?1:soft(frac(u*0.5)*6)*soft((1-frac(u*0.5))*6));
   draw(MAGICRING,pos[i],ground-0.005*S,1.03*S,0,u*0.9,0.57*a,-1);
  }
 }
}
static void soapShow(int pass){
 if(pass==0){
  lineAt(0.16,0,LINE_BLUB,1.45);lineAt(4.72,3,LINE_BIGSOAP,1.45);lineAt(8.18,2,LINE_BURST,1.3);
  for(int i=0;i<4;i++){
   double u=t-i*0.36;
   facing[i]=i>1;
   if(u>0.28&&t<6.33){
    pose[i]=37;lean[i]=(i<2?1:-1)*0.047*sine(u*4.4);kick[i]=S*0.028*sine(u*4.4);
   }else if(t>6.33&&t<8.1){
    pose[i]=10;
    air(i,(t-6.47-0.29*i)/0.72,0.33);
   }else if(t>=8.1&&t<8.62){pose[i]=16;}
   else if(t>=8.62){pose[i]=11;air(i,(t-8.68-0.09*i)/0.64,0.21);}
  }
 }
 if(pass==1||pass==2){
  for(int n=0;n<32;n++){
   int i=n%4;
   double u=t-0.51-i*0.36-floorInt(n/4)*0.63;
   if(u<0||u>2.65)continue;
   double p=u/2.65;
   double x=home(i)+S*((i>1?-1:1)*(0.34+0.88*p)+0.092*sine(p*9+n));
   double y=ground-S*(0.49+p*(1.46+0.19*sine(n)));
   double size=0.14+0.147*(1+sine(n*9))*0.5;
   if(pass==1&&n%3==0)draw(SOAP,x,y,size*S*soft(p*8),0,0,windowFade(u,2.61),-1);
   if(pass==2&&n%3!=0)draw(SOAP,x,y,size*S*soft(p*8),0,0,windowFade(u,2.61),-1);
  }
  if(pass==2&&t>4.58&&t<8.12){
   double p=soft((t-4.58)/2.57);
   draw(SOAP,center+S*0.31*sine(t*2.1),ground-S*(0.5+0.53*p+0.08*sine(t*5)),S*(0.12+0.92*p),0,0,soft((t-4.58)*3),-1);
  }
  if(pass==2&&t>=8.12&&t<9.05){
   double p=(t-8.12)/0.93;
   for(int k=0;k<22;k++){
    double an=k*0.285599;
    draw(k%3?SOAP:SPARK,center+S*(-0.302+(0.46+1.04*p)*sine(an)),ground-S*(1.45+(0.41+0.49*p)*sine(an+1.57)-0.81*p*p),S*(0.055+0.085*(k%3)),0,0,1-soft(p),-1);
   }
  }
 }
}
static void rainbowShow(int pass){
 double cloud=windowFade(t,7.2),rain=windowFade(t-0.81,5.43);
 if(pass==0){
  lineAt(0.15,2,LINE_RAIN,1.23);lineAt(2.56,0,LINE_COVER,1.54);
  lineAt(7.07,1,LINE_ARC,1.69);
  for(int i=0;i<4;i++){
   if(t>0.81+0.28*i&&t<6.6+0.24*i){
    pose[i]=36;lean[i]=0.077*sine(2.9*t+i);jump[i]=0.022*S*arc(frac(t*1.31+i*0.3));
   }
   if(t>7.54){pose[i]=11;air(i,(t-7.73-i*0.14)/0.86,0.31);}
  }
 }else if(pass==1){
  for(int i=0;i<3;i++){
   double x=center+S*((i-1)*1.36+0.22*sine(t*1.3+i));
   draw(CLOUD,x,ground-S*(1.51+0.045*sine(t*3+i)),S*0.51,0,0,cloud,-1);
  }
  for(int i=0;i<59;i++){
   double p=frac(t*(1.14+0.057*(i%6))+0.71*i);
   double x=center+S*(4.37*(frac(i*0.618)-0.5)-0.12*p);
   draw(DROP,x,ground-(1-p)*1.72*S,S*(0.068+0.03*(i%3)),0,-0.1,mn(1,6*p)*rain,-1);
   if(i%3==0&&p<0.35)draw(RIPPLE,x-S*0.12,ground+S*0.021,S*(0.027+0.15*p),0,0,rain*(1-p/0.35),-1);
  }
  double q=soft((t-6.02)/1.69);
  if(q>0)draw(RAINBOW,center,ground-S*0.42,S*1.77*q,0,0,q*soft((10.1-t)*1.4),-1);
 }else if(t>7.2){
  for(int i=0;i<10;i++)draw(SPARK,center+S*(i-4.5)*0.402,ground-S*(1.74-0.043*(i-4.5)*(i-4.5)),S*0.111,0,2*t,windowFade(t-7.21,2.82)*arc(frac(t+i*0.27)),-1);
 }
}
static void wishes(int pass){
 if(pass==0){
  lineAt(0.15,1,LINE_COMETS,1.61);lineAt(2.2,2,LINE_PRAY,1.45);lineAt(7.69,3,LINE_SECRET,1.69);
  for(int j=0;j<4;j++){
   if(t>1.41+0.36*j&&t<7.45+0.26*j){pose[j]=38;lean[j]=0.031*sine(t*2+j);}
   if(t>7.65+0.26*j){pose[j]=11;air(j,(t-7.65-j*0.26)/0.61,0.15);}
  }
 }else if(pass==1){
  for(int i=0;i<27;i++){
   double p=frac(t*0.71+i*0.31831);
   draw(i%4==2?STAR:SPARK,center+S*4.28*(frac(i*0.61804)-0.5),ground-S*(1.11+1.12*frac(i*0.7689)),(i%3+1)*0.037*S,0,p*0.38,windowFade(t,9.6)*arc(p),-1);
  }
  for(int j=0;j<10;j++){
   double u=(t-0.6-0.74*j)/1.56;
   if(u>0&&u<1)draw(COMET,center+S*3.64*(u-0.54),ground-S*(1.94+0.16*sine(j*9.3)-0.94*u),S*(0.168+0.036*(j%3)),0,0.25,arc(u),-1);
  }
 }else if(t>6.9){
  for(int i=0;i<4;i++)mark(i,1,(t-7.63-0.26*i)/1.13);
 }
}
static void teaTime(int pass){
 if(pass==0){
  lineAt(0.26,3,LINE_BOOKS,1.61);lineAt(3.58,0,LINE_CAKE,1.51);lineAt(6.03,1,LINE_TEA,1.42);
  for(int i=0;i<4;i++){
   if(t>i*0.18+0.21&&t<8.89){
    pose[i]=t<4.1+0.33*i?34:35;
    jump[i]=S*0.012*(1+sine(t*3.3+i));
    lean[i]=0.041*sine(t*2.4+i);
   }
  }
 }else if(pass==2){
  for(int i=0;i<4;i++){
   double u=t-3.97-0.33*i;
   if(u<=0)continue;
   double q=soft(u/0.65);
   draw(CUPCAKE,home(i)+S*(i%2?0.37:-0.37),ground-S*0.27*(1-q),S*0.213*q,0,0,soft((8.94-t)*3),-1);
   for(int k=0;k<2;k++){
    double v=frac(0.83*u+k*0.5);
    draw(STEAM,pos[i]+S*0.049*sine(t*3+k*3.14),base[i]-S*(0.29+v*0.19),S*0.109,0,0,arc(v)*0.74*windowFade(u,4.78-i*0.33),-1);
   }
  }
 }
}
static void keyboardClub(int pass){
 if(pass==0){
  lineAt(0.11,1,LINE_TASK,1.4);lineAt(3.25,3,LINE_NAP,1.38);
  lineAt(6.52,actor,LINE_DONE,1.67);lineAt(8.49,1,LINE_SAVE,1.51);
 }
 for(int j=0;j<4;j++){
  int i=order[j];
  double u=t-j*0.32;
  if(u<0.32||t>9.71)continue;
  int doze=u>1.95&&u<4.03;
  if(pass==0){
   pose[i]=doze?33:32;
   jump[i]=S*(doze?0.009:0.015)*(1+sine(u*(doze?3:15)));
   lean[i]=(doze?0.055:0.022)*sine(u*(doze?3:9));
   if(u>4.03&&u<4.5)jump[i]+=S*0.12*arc((u-4.03)/0.47);
   if(u>7.2){pose[i]=11;air(i,(u-7.2)/0.75,0.25);}
  }else if(pass==2){
   double v=frac(u*(doze?0.85:2.13));
   if(u<6.9)draw(doze?SNOOZE:KEY,pos[i]+S*(doze?0.30:-0.29-0.13*v),ground-S*(doze?0.74+v*0.34:0.33+v*0.35),S*0.144,0,doze?0:-0.31,arc(v),-1);
   if(u>6.81)draw(OKAY,pos[i]+S*0.39,ground-S*0.75,S*0.22,0,0,windowFade(u-6.81,1.8),-1);
  }
 }
}
static void trick(int pass){
 if(pass==0){
  lineAt(0.12,actor,LINE_WAND,1.37);lineAt(2.0,friendId,LINE_TINY,1.33);lineAt(7.26,helper1,LINE_UNDO,1.53);
  if(t>0.21&&t<7.4){pose[actor]=39;lean[actor]=0.068*sine(4.53*t);}
 }
 for(int j=1;j<4;j++){
  int b=order[j];
  double u=t-0.6-(j-1)*1.39;
  double undo=t-6.79-0.31*(3-j);
  if(pass==0){
   if(u>=0&&u<1.33){
    facing[actor]=look(actor,b);jump[actor]=0.13*S*arc(u/0.75);
   }
   if(u>0.77){
    sizeFX[b]=1-0.43*soft((u-0.77)/0.37)*(1-soft(undo/0.39));
    if(undo<0.0){pose[b]=u<1.31?6:11;jump[b]=S*0.17*arc(frac((u-0.77)*1.3));}
    else air(b,undo/0.8,0.33);
   }
  }else if(pass==2){
   if(u>=0&&u<0.77){
    double r=u/0.77,dir=actor<b?1:-1;
    for(int k=0;k<6;k++){
     double v=mx(0,r-0.036*k);
     double x=pos[actor]+S*0.43*dir*(1-v)+(pos[b]-pos[actor])*v;
     draw(k==0?STAR:SPARK,x,ground-S*(0.61+0.62*arc(v)),S*(0.19-0.028*k),0,v*5,1-0.11*k,-1);
    }
   }
   double p=undo>=0?undo:u-0.77;
   if(p>=0&&p<0.89){
    draw(MAGICRING,pos[b],ground-S*0.03,S*(0.38+0.81*p),0,p*3.6,1-soft(p/0.89),-1);
    mark(b,0,p/0.89);
   }
  }
 }
}
static void airplane(int pass){
 if(pass==0){
  lineAt(0.14,actor,LINE_FOLD,1.12);lineAt(2.39,friendId,LINE_CATCH,1.15);
  lineAt(6.03,helper2,LINE_LOOP,1.53);
 }
 double pt=t-0.68;
 if(pt<0||pt>=8.0)return;
 int j=floorInt(pt/2);
 int a=order[j],b=order[(j+1)%4];
 double u=frac(pt*0.5),dir=pos[a]<pos[b]?1:-1;
 if(pass==0){
  if(u<0.46){pose[a]=10;facing[a]=look(a,b);jump[a]=S*0.1*arc(u*2.2);}
  if(u>0.62){pose[b]=10;facing[b]=look(b,a);jump[b]=S*0.121*arc((u-0.72)/0.27);}
 }else if(pass==2){
  for(int k=7;k>=0;k--){
   double r=soft((u-0.071-0.014*k)/0.84);
   double x=pos[a]+dir*S*0.31+(pos[b]-pos[a]-dir*0.62*S)*r;
   double y=ground-S*(0.391+arc(r)*(j==3?1.25:0.87));
   double tilt=dir*(r-0.5)*1.58;
   if(j==3){
    double v=soft((r-0.24)/0.52);
    x+=dir*S*0.43*sine(v*6.283185);y+=S*0.16*(1-sine(v*6.283185+1.570796));
    tilt+=dir*6.283185*v;
   }
   draw(k?SPARK:PLANE,x,y,S*(k?0.073-0.006*k:0.214),dir<0?1:0,tilt,k?(1-0.093*k)*arc(r):1,-1);
  }
  if(u>0.83)mark(b,0,(u-0.83)/0.17);
 }
}
static void performance(int pass){
 if(scene==9)concert(pass);
 if(scene==10)soapShow(pass);
 if(scene==11)rainbowShow(pass);
 if(scene==12)wishes(pass);
 if(scene==13)teaTime(pass);
 if(scene==14)keyboardClub(pass);
 if(scene==15)trick(pass);
 if(scene==16)airplane(pass);
}
