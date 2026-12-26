// Choreographer's dope sheet. Each row is a pose at a measured time in seconds.
// Torso X, lift, torso lean, head tilt, left shoulder / forearm, right pair,
// left hip / knee, right pair, open palms, skirt tilt, closed eyes. Screen
// left and screen right use mirrored angle conventions. Distances in % height.
const fs=require('fs')
const poses=[[],[],[]]
function cue(n,t,x,y,b,h,l,a,r,c,k,d,j,e,p=0,q=0,s=0,eyes=0){
 const line=[+t.toFixed(5),x,y,b,h,l,a,r,c,k,d,j,e,p,q,s,eyes]
 if(poses[n].length&&poses[n].at(-1)[0]>=line[0])throw Error('Out of order '+line)
 poses[n].push(line)
}
const bounce=(...p)=>cue(0,...p),step=(...p)=>cue(1,...p),sway=(...p)=>cue(2,...p)
// Little paw pumps, a turning jump, another pair of pumps and the takeoff.
for(let k=0;k<6;k++){
 const a=.019+k*.46875,v=k%2?1:-1
 bounce(a,1*v,4,1.5*v,3*v,86,175,86,175,5,4,5,4,0,0,3*v,1)
 bounce(a+.101,1.1*v,2.8,1*v,2*v,72,185,72,185,1,4,1,4,0,0,4*v,1)
 bounce(a+.227,.2*v,-4,0,-v,22,228,22,228,-7,9,-7,9,0,0,0,1)
 if(k!==5)bounce(a+.349,-.8*v,.9,-1*v,-1.7*v,62,197,62,197,0,3,0,3,0,0,-3*v,1)
}
bounce(2.672,0,-4,0,0,27,232,27,232,-6,9,-7,9,0,0,0,1)
bounce(2.814,-1,6,-4,-3,105,168,105,168,6,40,6,40,0,0,2,1)
bounce(4.63,0,-5,0,0,25,250,25,250,-10,22,-11,26,0,0,0,1)
bounce(4.795,0,-3,2,-2,29,232,31,230,-9,25,5,12,0,0,3,1)
bounce(4.921,2,1,-4,-5,119,217,57,72,36,29,-8,-4,0,0,6,2)
// The kick stays out. The planted leg and the little microphone pulse to the eighths.
for(let k=0;k<6;k++){
 const a=4.987+k*.46875
 bounce(a,3,3,-5,-6,129,221,56,53,88,54,-4,1,0,0,10,2)
 bounce(a+.115,3,1,-3,-3,121,220,48,48,75,49,-2,-1,0,0,8,2)
 bounce(a+.233,1,-2.4,-7,-8,115,216,39,41,65,40,3,-4,0,0,3,2)
 if(k!==5)bounce(a+.349,2,1,-5,-6,125,217,47,45,81,46,0,-3,0,0,7,2)
}
bounce(7.825,2,1,-3,-2,118,215,39,42,64,37,-1,0,0,0,5,2)
// Onsets .645 / 1.115 / 1.585 / 2.265. Right eye winks until the hands part.
// Finger extension is continuous here, keyed separately from the joint angles.
step(0,-2,0,-4,-6,48,246,48,246,-13,-17,-5,-12,0,0,5,0)
step(.193,-1,-1,-3,-4,46,245,46,245,-10,-15,3,-3,0,0,-3,0)
step(.290,0,-.2,-1,-2,49,231,50,230,-8,-10,0,0,0,0,-6,0)
step(.381,1,1,0,1,57,211,60,199,0,0,-19,28,0,0,-4,0)
step(.502,-1,2.5,1,0,66,192,53,168,0,0,-19,28,0,0,-4,0)
for(let i=0;i<3;i++){
 const dt=i*3.75, lean=[1,1.09,.96][i], shift=[0,-.033,-.011][i]
 const add=(t,...p)=>step(t+dt,...p)
 const swayKey=(t,x,y,b,h,l,a,r,c,p,q,z,eye=1)=>
   add(t+shift,x*lean,y,b*lean,h*lean,l,a,r,c,0,0,0,0,p,q,z,eye)
 if(i)add(.478,0,1,1,0,57,189,38,106,4,1,-12,0,.15,1,-4,0)
 swayKey(.612,-.8,-.2,1,2,62,189,33,117,0,.77,-5,0)
 swayKey(.719,2,-1.2,5,7,65,195,27,97,0,1,-8,.69)
 swayKey(.87,5.5,-2.6,10,14,68,201,20,88,0,1,-13)
 swayKey(1.032,6,-3,12,16,62,206,22,94,0,1,-15)
 swayKey(1.163,5.6,-1.4,10,14,69,199,26,98,0,i===2?.48:1,-13)
 swayKey(1.29,5.9,-2.8,11,15,64,198,25,94,0,i?.17:1,-14)
 swayKey(1.385,4.6,-1.7,9,12,59,193,31,107,0,i?.08:.84,-11)
 swayKey(1.474,1.9,.8,4,6,47,177,40,134,0,.16,-6)
 swayKey(1.523,-.2,2.6,.5,1,41,151,47,162,0,0,-2)
 swayKey(1.617,-2.5,.2,-6,-6,28,110,61,188,.7,0,7)
 swayKey(1.735,-5.3,-2,-10,-12,22,92,69,202,1,0,13)
 swayKey(1.876,-6.1,-3,-12,-15,20,94,61,205,i?.33:1,0,15)
 swayKey(1.994,-5.7,-1.6,-11,-13,25,99,68,201,i?.18:1,0,12)
 swayKey(2.128,-6,-2.8,-11,-14,22,90,65,197,i?.13:1,0,14)
 swayKey(2.235,-4.3,-1.4,-7,-10,28,103,64,193,i?.21:1,0,9,.61)
 swayKey(2.306,-2,.2,-4,-5,30,113,67,192,.83,0,5,0)
 add(2.412,.4,1,-3,-3,41,111,78,182,-12,-8,0,0,1,.5,4,0)
 add(2.553,2,2,-4,-4,48,122,85,176,-33,-24,2,3,1,1,-6,0)
 add(2.652,2,1,-3,-4,61,135,85,180,-29,-15,1,1,1,1,-6,0)
 add(2.735,3,1,2,4,79,154,89,165,-4,-6,-2,3,1,1,-4,0)
 add(2.874,4,-1,6,8,98,183,68,134,24,21,0,4,1,1,3,0)
 add(3.067,6,1,9,10,103,188,67,123,56,42,-5,0,1,1,12,0)
 add(3.227,4,-1,4,4,68,168,67,164,35,29,-7,2,1,1,5,0)
 add(3.36,0,2,-3,-3,64,127,99,178,11,9,-2,-4,1,1,-5,0)
 add(3.548,-4,1,-8,-10,71,122,105,186,-6,0,9,78,1,1,-14,0)
 add(3.731,-2,-1,-2,-3,77,155,76,139,-3,2,-12,28,1,1,-8,0)
 add(3.88,0,1,1,3,73,171,56,106,0,1,-23,-5,1,1,4,0)
 add(4.078,1,1,4,5,81,189,56,95,2,3,-32,-21,0,1,8,0)
}
// Hands at waist, step-touch and tilt, then a little forward salute.
step(11.75,0,0,2,2,47,245,47,245,4,1,-7,-2,0,0,3,0)
step(11.93,2,-2,1,1,38,265,38,265,-5,5,20,16,0,0,-4,1)
step(12.11,5,0,6,8,43,270,41,265,-10,0,21,9,0,0,-8,1)
step(12.34,1,2,3,4,45,265,44,265,-5,7,1,3,0,0,0,1)
step(12.58,-4,-1,-6,-7,38,262,38,262,14,17,-13,8,0,0,8,1)
step(12.83,-2,1,-6,-4,44,263,43,265,9,3,-13,5,0,0,6,1)
step(13.03,1,-1,5,9,42,265,45,262,-6,-6,7,5,0,0,-8,1)
step(13.31,2,1,4,3,39,262,42,266,-12,-6,11,8,0,0,-3,0)
step(13.52,-2,-1,-6,-7,43,267,46,265,15,8,-3,8,0,0,9,0)
step(13.74,-1,0,-3,-6,51,224,40,266,6,32,-6,3,0,0,8,0)
step(13.88,-3,1,-7,-9,70,205,39,263,22,7,-2,-3,0,0,0,0)
step(14.015,-4,-1,-9,-10,49,136,40,265,30,12,0,-4,0,0,5,0)
step(14.197,-2,1,-4,-6,65,168,37,265,12,-7,-7,2,0,0,4,0)
step(14.38,1,1,5,7,90,194,38,263,1,1,6,-6,0,0,-7,0)
step(14.55,2,0,7,10,99,200,42,265,-6,3,4,5,0,0,-8,0)
// Elbows open at .095, .555, 1.02 ... . Fists come together halfway between beats.
// The pelvis travels opposite the shoulders. The lifted elbow leads the wrist.
for(let k=-1;k<28;k++){
 const a=.091+k*60/130, side=k%2===0?1:-1
 const accent=k%4===0?1.11:k%4===2?.93:1
 function sym(t,x,y,b,h,l,u,r,v,z){
  const arms=side===1?[l,u,r,v]:[r,v,l,u]
  sway(t,x*side*accent,y,b*side,h*side*accent,...arms,17,20,22,21,0,0,z*side,0)
 }
 sym(a,4.6,-2.35,-13,-13,55,207,105,256,10)
 sym(a+.072,4.85,-3.1,-14,-15,51,211,112,257,13)
 sym(a+.141,3.3,-1.2,-9,-11,42,220,88,249,10)
 sym(a+.218,.3,1.55,-2,-3,34,236,40,236,4)
 sym(a+.262,-.9,1.9,2,1,40,237,34,230,-2)
 sym(a+.352,-3.7,-.4,9,9,88,250,46,215,-9)
}
poses.push(require('./fan-score.cjs')())
module.exports=function(){
 const code=poses.map((p,i)=>'static const double track'+i+'[][17]={\n'+p.map(r=>'{'+r+'}').join(',\n')+'\n};\n').join('')+
 'static double param(int sheet,int index,int dim){return sheet==0?track0[index][dim]:sheet==1?track1[index][dim]:sheet==2?track2[index][dim]:track3[index][dim];}\n'+
 'static int lastKey(int sheet){return sheet==0?'+(poses[0].length-1)+':sheet==1?'+(poses[1].length-1)+':'+'sheet==2?'+(poses[2].length-1)+':'+(poses[3].length-1)+';}\n'
 fs.writeFileSync(__dirname+'/../build/keys.h',code)
 fs.writeFileSync(__dirname+'/../build/cues.json',JSON.stringify(poses))
 console.log('Choreography keys',poses.map(x=>x.length))
}

