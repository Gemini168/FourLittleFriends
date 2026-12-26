// All four roots coincide at t=0. A split moves the dancers already in
// frame to the left and the remainder of the column to the right.
static double revealAt(int a){return a==0?.153:a==1?1.578:3.238;}
static double phaseAt(int a,double s){
 double u=s-revealAt(a);
 // Lean out, check the movement, follow through on the next downbeat.
 return .39*gate(.053,.427,u)+.61*gate(.472,1.238,u);
}
static double formationX(int j,double sec){
 double x=0;
 for(int a=0;a<3;a++)x+=(j>a?.513:-.513)*phaseAt(a,sec);
 return x;
}
static double formationLift(int j,double sec){return 0;}
static void stageSteps(int j,double sec){
 for(int a=0;a<3;a++){
  double v=phaseAt(a,sec);
  if(v<=0||v>=1)continue;
  double travel=j>a?.513:-.513;
  double clockStep=j>a?phaseAt(a,sec-.083*(1-gate(.32,.69,sec-revealAt(a)))):v;
  // At every hand-off the new sole is in place before the old one lifts.
  for(int k=0;k<=1;k++){
   int leading=travel>0?k:1-k;
   double target=0,up=0;
   for(int p=0;p<6;p++){
    if((p%2)==leading)continue;
    double w=clip(6*clockStep-p,0,1);
    double prev=p<2?0:(p-.5)/6,next=p>=4?1:(p+1.5)/6;
    target+=(next-prev)*soft(w);
    up+=arc(w);
   }
   footX[k]+=travel*(target-v);
   footY[k]-=.031*up;
   footTurn[k]+=(k?-.13:.13)*up;
  }
 }
}
static double lookOut,shoulderOut,veil,veilShoes,tuckBack,lagBack;
static void entrance(int j,double sec,double en){
 lookOut=0;shoulderOut=0;veil=-100000;veilShoes=-100000;
 double age=j?sec-revealAt(j-1):10;
 tuckBack=1-gate(.023,.231,age);lagBack=1-gate(.081,.315,age);
 double lead=pulse(age,0,.294,.583),again=pulse(age,.482,.71,1.12);
 double peek=lead+.42*again;
 double clearing=j==3?0:pulse(sec-revealAt(j),-.093,.287,.682);
 double follow=gate(.208,.835,age);
 lookOut=.087*peek-.039*clearing;
 shoulderOut=.057*pulse(age,.086,.324,.733)-.022*clearing;
 dk[4]=dk[4]*(.31+.69*follow)+15.3*peek-4.2*clearing+1.25*sine(en*.5-j*.19);
 dk[3]=dk[3]*(.46+.54*follow)+11.5*peek-4*clearing;
 dk[1]*=.59+.41*follow;dk[2]+=2.55*peek-3.3*pulse(age,.28,.48,.694);
 dk[15]+=(j-1.5)*1.34;
 if(age<.645){
  // The matte is swept into the opaque body in front. It hides protruding
  // ears, trains and horns on entry, then hands over to the actual z order.
  double front=center+S*formationX(j-1,sec);
  veil=front+S*(.227-.154*gate(.008,.131,age)-.79*gate(.13,.46,age));
  veilShoes=front+S*(.244-.124*gate(.055,.176,age)-.84*gate(.175,.48,age));
 }
}
