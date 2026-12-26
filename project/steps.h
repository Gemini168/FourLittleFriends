// A phrase boundary is a two-foot hold. No modulo on a travelling shoe.
static double phraseTime(double s){
 return s>=7.97?s-7.5:s>=4.22?s-3.75:s;
}
// A short brush has three events: release the heel, travel, plant the toe.
// Translation is zero at both pivots. The original ankle and sock remain intact.
static void brush(int k,double s,double start,double end,double travel,double lift){
 double v=clip((s-start)/(end-start),0,1);
 double up=pulse(v,.09,.51,.9);
 footX[k]+=travel*gate(.09,.9,v);
 footY[k]-=lift*up;
 footTurn[k]+=(travel>0?1:-1)*(.095*pulse(v,0,.18,.64)-.082*pulse(v,.54,.84,1));
}
static void shuffle(int i,double s){
 if(s<.53){
  double tuck=1-gate(.18,.48,s);
  footX[0]+=.063*tuck;footY[0]-=.024*tuck;
  footTurn[0]=-.26*tuck;
  return;
 }
 if(s>=11.72){
  // Alternating knee-in touches, then reach out on the last accent.
  brush(1,s,11.75,11.91,.032,.021);brush(1,s,11.98,12.15,-.032,.019);
  brush(0,s,12.23,12.4,-.041,.024);brush(0,s,12.46,12.61,.041,.022);
  brush(1,s,12.67,12.84,.021,.017);brush(1,s,12.91,13.08,-.021,.013);
  brush(0,s,13.23,13.4,-.039,.021);brush(0,s,13.44,13.63,.039,.019);
  double reach=pulse(s,13.71,13.93,14.18);
  swingShoe(i,0,reach,.65*reach,0,0);
  footRoll+=.034*sine((s-11.77)*13.4)*pulse(s,11.72,12,13.74);
  return;
 }
 double q=phraseTime(s);
 double scale=s<4.22?1:s<7.97?.93:1.04;
 double toe=.056*scale,heel=.074*scale;
 double lift=i==2?.033:.021;
 brush(1,q,.532,.735,toe,lift);
 brush(0,q,.743,.961,heel,lift*.86);
 brush(1,q,1.005,1.202,-.008,lift*.51);
 brush(0,q,1.332,1.591,-heel-toe,lift);
 brush(1,q,1.601,1.839,-toe-heel+.008,lift*.9);
 brush(0,q,1.902,2.073,.007,lift*.58);
 brush(1,q,2.079,2.284,heel,lift*.91);
 brush(0,q,2.291,2.504,toe-.007,lift*.75);
 // The crossing shoe passes IN FRONT, then opens sideways without a second landing.
 double first=pulse(q,2.32,2.61,2.816),side=pulse(q,2.783,3.061,3.437);
 double back=pulse(q,3.43,3.646,3.918),second=pulse(q,3.87,4.082,4.219);
 double flight=gate(2.317,2.54,q)*(1-gate(3.24,3.436,q));
 double reverse=gate(3.435,3.611,q)*(1-gate(4.14,4.219,q));
 swingShoe(i,0,flight,side,first,0);
 swingShoe(i,1,reverse,0,second,back);
 footY[0]-=.019*flight;footY[1]-=.016*reverse;
 footX[0]+=.022*first;footX[1]-=.019*second;
}
static double swayWeight(double s){
 if(s>=11.72)return 0;
 double q=phraseTime(s);
 // Anticipate each unload. The follow foot is travelling while the hip settles.
 return -.023*pulse(q,.39,.554,.739)+.023*pulse(q,.64,.91,1.43)
      -.021*pulse(q,1.464,1.76,2.136)+.043*pulse(q,2.135,2.487,3.35)
      -.034*pulse(q,3.268,3.577,4.217);
}
