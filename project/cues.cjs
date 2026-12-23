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
 bounce(a+.349,-.8*v,.9,-1*v,-1.7*v,62,197,62,197,0,3,0,3,0,0,-3*v,1)
}
bounce(2.814,-1,6,-4,-3,105,168,105,168,6,40,6,40,0,0,2,1)
bounce(4.63,0,-5,0,0,25,250,25,250,-10,22,-11,26,0,0,0,1)
bounce(4.77,0,-4,2,-2,32,240,31,258,-9,25,5,12,0,0,3,1)
bounce(4.91,2,1,-4,-5,119,217,57,66,36,29,-8,-4,0,0,6,2)
// The kick stays out. The planted leg and the little microphone pulse to the eighths.
for(let k=0;k<6;k++){
 const a=4.987+k*.46875
 bounce(a,3,3,-5,-6,129,221,56,53,88,54,-4,1,0,0,10,2)
 bounce(a+.115,3,1,-3,-3,121,220,48,48,75,49,-2,-1,0,0,8,2)
 bounce(a+.233,1,-2.4,-7,-8,115,216,39,41,65,40,3,-4,0,0,3,2)
 bounce(a+.349,2,1,-5,-6,125,217,47,45,81,46,0,-3,0,0,7,2)
}
bounce(7.825,2,1,-3,-2,118,215,39,42,64,37,-1,0,0,0,5,2)
// Heart, sway twice, two cross-kicks and two open steps. The reference repeats
// the same eight counts three times, with different timing on the lead-in and exit.
step(0,-2,0,-5,-5,56,252,56,252,-13,-17,-5,-12,0,0,5,0)
step(.19,-1,-1,-4,-4,49,243,49,243,-10,-15,3,-3,0,0,-3,0)
step(.33,1,1,1,0,64,204,80,190,-8,-10,0,0,0,0,-6,0)
step(.50,0,3,1,0,59,177,63,175,0,0,-19,28,0,0,-4,0)
for(let i=0;i<3;i++){
 const dt=i*3.75
 const add=(t,...p)=>step(t+dt,...p)
 if(i) add(.48,0,2,1,0,74,166,60,122,6,1,-12,0,1,1,-4,0)
 add(.655,2,-.3,0,4,71,186,42,91,-5,-7,6,7,0,1,-8,0)
 add(.84,4,1.1,6,11,90,194,58,74,-7,-2,10,-14,0,i?0:1,-13,1)
 add(1.052,4,-2,8,12,72,190,43,68,-15,4,11,-17,0,i?0:1,-15,1)
 add(1.25,2,1,6,8,87,201,54,79,1,-6,9,-3,0,i?0:1,-9,1)
 add(1.45,3,-2,4,8,82,192,56,81,-6,0,10,-7,0,i?0:1,-10,1)
 add(1.602,0,2,0,0,45,135,55,151,4,5,2,5,0,0,2,1)
 add(1.76,-4,0,-7,-10,57,71,83,188,7,-6,-12,2,i?0:1,0,10,1)
 add(1.974,-4,-2,-8,-11,48,65,77,192,4,-9,-9,6,i?0:1,0,14,1)
 add(2.15,-2,1,-6,-8,51,80,87,195,0,-5,-11,6,i?0:1,0,10,1)
 add(2.344,-3,-2,-6,-7,49,72,74,195,3,-7,-16,4,i?0:1,0,12,1)
 add(2.456,-1,0,-3,-5,50,90,76,173,-12,-8,0,0,1,1,6,0)
 add(2.593,2,2,-4,-3,66,128,106,175,-33,-24,2,3,1,1,-6,0)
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
step(14.60,2,0,7,10,99,200,42,265,-6,3,4,5,0,0,-8,0)
// Three alternating elbow figures per side, two cycles per phrase. Peak times
// observed at .10, .55, 1.02, 1.48 … in the street-dance reference.
for(let k=-1;k<28;k++){
 const a=.10+k*60/130
 const side=k%2===0?1:-1,accent=k%4===0?1.09:1
 function sym(t,x,y,b,h,l,a,r,c,d,e,f,g,z){
  let q=side===1?[l,a,r,c,d,e,f,g]:[r,c,l,a,f,g,d,e]
  sway(t,x*side,y,b*side,h*side,...q,0,0,z*side,0)
 }
 sym(a,-5*accent,-1,-10*accent,-14*accent,98,210,101,265,17,14,23,24,10)
 sym(a+.093,-4.6,-1.6,-8,-12,91,209,94,256,18,11,27,27,11)
 sym(a+.235,0,1,0,-1,72,225,71,224,23,16,23,17,2)
 sym(a+.335,3,.4,6,7,82,245,82,221,22,22,15,15,-6)
}
module.exports=function(){
 const code=poses.map((p,i)=>'static const double track'+i+'[][17]={\n'+p.map(r=>'{'+r+'}').join(',\n')+'\n};\n').join('')+
 'static double param(int sheet,int index,int dim){return sheet==0?track0[index][dim]:sheet==1?track1[index][dim]:track2[index][dim];}\n'+
 'static int lastKey(int sheet){return sheet==0?'+(poses[0].length-1)+':sheet==1?'+(poses[1].length-1)+':'+(poses[2].length-1)+';}\n'
 fs.writeFileSync(__dirname+'/../build/keys.h',code)
 fs.writeFileSync(__dirname+'/../build/cues.json',JSON.stringify(poses))
 console.log('Choreography keys',poses.map(x=>x.length))
}
