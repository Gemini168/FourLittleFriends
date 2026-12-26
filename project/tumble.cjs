// Extra yaw, tuck and bow poses for the concert. The input is the artist's
// transparent costume artwork. Coordinates below refer to the packed cells.
const {createCanvas,Path2D,loadImage}=require('@napi-rs/canvas')
const sharp=require('sharp'),fs=require('fs')
function copy(im){
 const c=createCanvas(im.width,im.height)
 c.getContext('2d').drawImage(im,0,0)
 return c
}
function stroke(g,d,fill,ink,width=1){
 const p=new Path2D(d)
 if(fill){g.fillStyle=fill;g.fill(p)}
 if(ink){g.strokeStyle=ink;g.lineWidth=width;g.stroke(p)}
}
function patch(g,path,image,...src){
 g.save()
 g.clip(new Path2D(path))
 g.drawImage(image,...src)
 g.restore()
}
// Keep the tie on the far temple as the near cheek becomes visible.
function nearHair(g,i,turn,tuck,back){
 if(i===0){
  if(turn){
   patch(g,'M46 97L54 74L77 64L94 80L91 93L67 105Z',tuck,68,75,62,32,39,65,62,43)
  }else{
   patch(g,'M71 117L87 98L132 105L132 140Q111 143 80 132Z',tuck,67,77,59,28,67,94,72,47)
  }
 }
 if(i===1){
  if(turn){
   patch(g,'M41 66Q64 34 71 12Q91 48 79 76L72 112Q44 116 43 93Z',back,125,64,76,132,35,5,62,109)
   stroke(g,'M72 30 Q72 72 88 86Q70 85 61 60M54 56Q61 91 48 110',null,'#887da7',1.1)
  }else{
   patch(g,'M57 82Q82 47 100 45Q124 64 123 100Q105 108 112 145Q82 126 72 101Z',back,110,70,86,115,53,42,79,112)
   stroke(g,'M108 57 Q101 82 117 111 M86 74 Q79 105 118 118 M77 74Q79 118 65 135',null,'#ac9ec3',1.2)
  }
 }
 if(i===3){
  if(turn){
   g.save();g.clip(new Path2D('M22 66L55 29L72 30L81 103L68 138L30 130Z'));g.clearRect(22,29,59,111);g.restore()
   patch(g,'M28 129Q33 68 62 29L76 21L101 48L95 108L78 157L46 181L18 165Z',back,90,18,95,206,14,16,99,180)
   stroke(g,'M77 24 Q58 111 26 160 M83 50 Q74 129 53 139 M66 29Q55 67 42 101',null,'#a74e31',1.1)
  }else{
   patch(g,'M91 61Q91 24 135 25L152 31Q170 102 191 142Q142 131 155 204Q120 140 112 99Z',back,80,24,102,185,91,15,99,197)
   stroke(g,'M99 42 Q121 108 114 176 M129 65 Q157 133 143 185',null,'#af5031',1.1)
  }
 }
}
function profile(i,src,cuff,back,tuck,other){
 const c=copy(src),g=c.getContext('2d')
 if(other)nearHair(g,i,false,tuck,back)
 const ink=['#281732','#4e3459','#362045','#472224'][i]
 const [cx,cy,mask]=[
  [44,150,'M29 143Q30 134 36 132L52 139L60 148L52 166L32 172Z'],
  [51,132,'M36 129L42 116L65 123L59 141L38 150Z'],
  [44,128,'M30 127L35 115L50 118L61 125L51 146L32 147Z'],
  [60,124,'M44 117L54 105L65 106L81 113L72 132L54 145L46 129Z']
 ][i]
 const blush=g.createLinearGradient(0,cy-16,0,cy+18)
 blush.addColorStop(0,'#ffe4d7');blush.addColorStop(.55,'#fff6ee');blush.addColorStop(1,'#ffdfd7')
 stroke(g,mask,blush)
 g.save();g.translate(cx,cy);g.lineCap='round'
 stroke(g,'M-11 2 Q-7 -10 12 0 Q4 -9 -4 -6L-10 -9L-8 -6Z',ink,ink,1.6)
 stroke(g,'M1 11l-1 3 M5 11l-1 3M9 11l-1 3',null,'#f4a899',1.1)
 g.restore()
 // The cuff folds back across the front of the bodice on this key. Continue
 // the skirt behind the vacated hand with a new pleat in its local palette.
 const [x,y,arm,cloth,outline]=[
  [78,219,'M60 219Q68 215 88 218Q98 236 97 258Q77 266 57 256Z','#29385e','#152351'],
  [85,205,'M61 205L104 201L106 234L85 244L67 233Z','#ede6fa','#8d7d9b'],
  [81,217,'M65 214L96 220L93 247L64 251L49 234Z','#302649','#171734'],
  [108,201,'M90 200L128 206Q132 223 133 238L104 241Z','#382422','#5c2617']
 ][i]
 const fold=g.createLinearGradient(x-15,0,x+14,5)
 fold.addColorStop(0,cloth);fold.addColorStop(.63,['#425388','#fffdf7','#6751a2','#7e452f'][i]);fold.addColorStop(1,cloth)
 stroke(g,arm,fold,outline,1.2)
 if(i===0)stroke(g,'M75 237 Q77 255 73 261M86 242L91 260',null,outline,1)
 if(i===1)stroke(g,'M77 216Q83 237 80 241M91 213Q90 227 102 235M86 227l4 4 -4 4 -3 -4Z',null,'#d4ad62',1.2)
 if(i===2)stroke(g,'M54 232L71 243L94 237 M75 247L76 225 M79 235l3 5 5 1 -5 1 -3 5 -2 -5 -5 -1 5 -1Z',null,'#ecbf90',1.1)
 if(i===3)stroke(g,'M100 210L114 238L130 235 M113 218l3 6 6 1 -6 1 -3 6 -2 -6 -6 -1 6 -1Z',null,'#e3ab6a',1.2)
 g.save();g.translate(x,y);g.rotate(1.92)
 const w=63*cuff.width/cuff.height
 g.drawImage(cuff,-.5*w,-11,w,63)
 g.restore()
 if(!other)return c
 const out=createCanvas(c.width,c.height),ctx=out.getContext('2d')
 ctx.translate(c.width,0);ctx.scale(-1,1);ctx.drawImage(c,0,0)
 return out
}
// A series of pinned horizontal sections defines the projected neck, knees,
// hem and hands. Wrist and shoe contacts are separate from the head arc.
function section(im,bands){
 const c=createCanvas(im.width,im.height),g=c.getContext('2d')
 const width=c.width
 for(let a=1;a<bands.length;a++){
  const [sy0,y0,w0,x0]=bands[a-1],[sy1,y1,w1,x1]=bands[a]
  for(let y=y0;y<y1;y++){
   let f=(y+.5-y0)/(y1-y0),sy=sy0+(sy1-sy0)*f
   const u=f*f*(3-2*f),w=width*(w0+(w1-w0)*u)
   const x=(width-w)*.5+x0+(x1-x0)*u
   g.drawImage(im,0,Math.max(0,sy-.5),width,1,x,y,w,1)
  }
 }
 return c
}
// Support function of each inked outline. A rotating tuck touches the desk
// on a different part of the costume every frame, even for the long train.
async function support(png,n=72){
 const {data,info:{width:w,height:h}}=await sharp(png).ensureAlpha().raw().toBuffer({resolveWithObject:true})
 const edge=[]
 for(let y=0;y<h;y++){
  let first=w,last=-1
  for(let x=0;x<w;x++)if(data[(y*w+x)*4+3]>112){
   first=Math.min(first,x);last=x
  }
  if(last>=0)for(const x of [first,last])edge.push([(x+.5-w*.5)/h,(y+.5-h*.5)/h])
 }
 return Array.from({length:n},(_,k)=>{
  const a=Math.PI*2*k/n,s=Math.sin(a),c=Math.cos(a)
  let far=0
  for(const [x,y] of edge)far=Math.max(far,x*s+y*c)
  return +(far+.5/h).toFixed(6)
 })
}
function search(values,l=0,r=values.length){
 if(l+1===r||values.slice(l,r).every(v=>v===values[l]))return String(values[l])
 const mid=(l+r)>>1
 return '(k<'+mid+'?'+search(values,l,mid)+':'+search(values,mid,r)+')'
}
module.exports=async function(images,ids,output=__dirname+'/../build/roll.h'){
 ids.TUMBLE=images.length
 const metrics=new Map()
 for(let i=0;i<4;i++){
  const p=ids.DRAWING+i*ids.PARTS,T=ids.TURN+i*4,R=ids.ROLLPOSE+i*4,L=ids.LAND+i*4
  const A=[p+ids.PART_LEFT,p+ids.PART_BACK,ids.CUFF+i*4+1,T+3,R,R+1,R+2,L+1,L+2,L+3]
  const [side,back,cuff,three,flight,tuck,rear,feet,bow,up]=await Promise.all(A.map(a=>loadImage(images[a])))
  const quarter=copy(three)
  nearHair(quarter.getContext('2d'),i,true,tuck,back)
  const fringe=[177,140,148,143][i]
  const poses=[
   profile(i,side,cuff,back,tuck,false),
   profile(i,side,cuff,back,tuck,true),
   quarter,
   section(flight,[[0,0,.90,-18],[105,118,.86,-11],[158,165,.84,-4],[235,239,.86,14],[268,268,.88,22]]),
   section(feet,[[0,0,.9,0],[90,73,.96,0],[165,131,.92,0],[208,177,.97,0],[268,268,1,0]]),
   section(rear,[[0,0,.91,10],[105,105,.94,7],[174,171,.98,2],[242,244,.95,-4],[268,268,.95,-5]]),
   ...[.38,.75,1].map(q=>section(bow,[
    [0,0,1-.09*q,0],[fringe-39,fringe-39+Math.round(27*q),1,0],
    [fringe+19,fringe+19+Math.round((i===0?27:38)*q),1,0],[232,232+Math.round(10*q),1,0],[268,268,1,0]
   ])),
   section(up,[[0,0,1,0],[130,146,1,0],[186,211,1,0],[237,245,.95,0],[268,268,.94,0]])
  ]
  ids.TUMBLE_STRIDE=poses.length
  const custom=images.length
  for(const pose of poses)images.push(await sharp(pose.toBuffer('image/png')).resize({height:238}).png().toBuffer())
  for(const id of [T,T+1,T+2,p+ids.PART_BACK,R,R+1,R+2,R+3,L+1,L+2,L+3,...poses.map((_,k)=>custom+k)]){
   const full=id===R+1||id===R+2||id===L+1||id===custom+4||id===custom+5||id===R||id===custom+3
   const data=await support(images[id])
   metrics.set(id,full?data:data.map((v,k)=>k<4||k>68||Math.abs(k-36)<4?v:0))
  }
 }
 ids.TUMBLE_END=images.length
 // A finite binary dispatch tree stays in the common subset of C and JS.
 const lines=['static double rollContact(int id,int k){']
 for(const [id,row] of metrics)lines.push(' if(id=='+id+')return '+search(row)+';')
 lines.push(' return .5;','}')
 fs.writeFileSync(output,lines.join('\n')+'\n')
}
