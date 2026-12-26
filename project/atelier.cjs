// Compile the original turnaround textures and artist-defined costume masks.
// The four input sheets stay unmodified. Material registration is stored next
// to the atlas, in character-height units measured from the shoe baseline.
const fs=require('fs'),sharp=require('sharp')
const {createCanvas,Path2D,loadImage}=require('@napi-rs/canvas')
const models=require('./models.cjs')
const src=__dirname+'/assets/',dst=__dirname+'/../build/'
function isolate(d,w,h,m){
 // Flood the white surround and its cast shadow. Opaque white trims are
 // enclosed by the ink line so the same algorithm works on the dragon dress.
 const n=w*h,seen=new Uint8Array(n),q=new Int32Array(n)
 let ptr=0,tail=0
 function visit(p){
  if(p<0||p>=n||seen[p])return
  seen[p]=1
  const j=p*4,a=d[j],b=d[j+1],c=d[j+2],y=p/w|0
  if (Math.min(a,b,c)>(y>m.marks[5]-24?180:219) && Math.max(a,b,c)-Math.min(a,b,c)<(y>m.marks[5]-24?44:27)){
   seen[p]=2;q[tail++]=p
  }
 }
 visit(0)
 for(let i=0;i<h;i++){visit(i*w);visit(i*w+w-1)}
 function run(){while(ptr<tail){const p=q[ptr++];visit(p-1);visit(p+1);visit(p-w);visit(p+w)}}
 run()
 for(const [x,y] of m.holes){
  const p=y*w+x,v=p*4
  if(!seen[p]&&Math.min(d[v],d[v+1],d[v+2])>248&&Math.max(d[v],d[v+1],d[v+2])-Math.min(d[v],d[v+1],d[v+2])<4){
   const a=tail;visit(p);run();if(tail-a>6500){while(tail>a)seen[q[--tail]]=0;ptr=tail}
  }
 }
 for(let k=0;k<n;k++){
  if(seen[k]==2){d[k*4+3]=0;continue}
  if(seen[k]===1){
   let b=Math.min(d[k*4],d[k*4+1],d[k*4+2])
   const alpha=Math.max(.10,Math.min(1,(249-b)/142))
   for(let c=0;c<3;c++)d[k*4+c]=Math.max(0,Math.min(255,(d[k*4+c]-248*(1-alpha))/alpha))
   d[k*4+3]=Math.round(255*alpha)
  }
 }
 // Label the three full figures independently, avoiding bleed from the next view.
 const regions=new Uint8Array(n),hits=[]
 for(let p=0;p<n;p++)if(d[p*4+3]&&!regions[p]){
  let min=w,max=0,off=0,count=1;q[0]=p;regions[p]=8
  while(off<count){const a=q[off++];min=Math.min(min,a%w);max=Math.max(max,a%w)
   for(const b of [a-1,a+1,a-w,a+w])if(!regions[b]&&d[b*4+3]){q[count++]=b;regions[b]=8}
  }
  const index=(min+max)/2<570?1:(min+max)/2<1000?2:3
  if(count>15000)hits.push([index,min,max,count])
  if(count>=55)for(let j=0;j<count;j++)regions[q[j]]=index
 }
 if(hits.length!==3)throw Error(m.id+' outline '+JSON.stringify(hits))
 return regions
}
function fill(g,str,color,stroke,width=1){
 const q=new Path2D(str);if(color){g.fillStyle=color;g.fill(q)}
 if(stroke){g.strokeStyle=stroke;g.lineWidth=width;g.stroke(q)}
}
function expr(g,m,face,front){
 const singing=face===2
 g.lineCap='round';g.lineJoin='round'
 for(let eye=0;eye<2;eye++){
  if(face===7||face===3&&!eye)continue
  let [x,y]=m.eye[eye]
  const b=g.createLinearGradient(x,y-35,x,y+40)
  b.addColorStop(0,'#ffe9de');b.addColorStop(.56,'#fff6ef');b.addColorStop(1,'#ffdccc')
  fill(g,m.eyeshape[eye],b)
  const f=g.createRadialGradient(x,y+24,6,x,y+24,33);f.addColorStop(0,'#ff988a72');f.addColorStop(1,'#ff9d9700')
  g.save();g.translate(x,y);g.scale(eye?-1:1,.76);g.fillStyle=f;g.fillRect(-36,-16,72,72)
  for(const p of [-21,-13,-5])fill(g,'M'+p+' 26l-3 7',null,'#fda09a',2.2)
  if(face===6){
   g.save();g.scale(eye?-1:1,1)
   g.drawImage(front,x-35,y-26,70,55,-35,-12,70,30);g.restore()
   fill(g,'M-32 -5 Q-5 -19 26 -6',null,m.color,4.1)
  }else if(face===4||face===5){
   fill(g,'M-31 2 Q-5 20 24 0 Q-4 13 -31 -3Z',m.color,m.color,3.6)
   fill(g,'M-26 1l-8 -3M-21 5l-7 2',null,m.color,2.6)
  }else if(!singing){
   fill(g,'M-31 9 Q-9 -14 23 6 Q-1 -22 -27 0 L-34 -3Z',m.color,m.color,3)
   fill(g,'M-27 3l-9 -2M-24 -2l-5 -5',null,m.color,3)
  }else fill(g,'M-24 -16 L15 5 L-24 15',null,m.color,9)
  g.restore()
 }
 const [x,y]=m.mouth
 g.save();g.translate(x,y)
 if(m.id=='dragon'||m.id=='sun')g.scale(.72,.73)
 if(face===5){
  fill(g,'M-26 -8Q-3 -19 24 -8L23 11Q0 26 -23 9Z','#fff3ea')
  fill(g,'M-12 0C-12 -15 12 -16 12 0C12 16 -12 16 -12 0Z','#a44449','#71323b',2)
  fill(g,'M-8 6Q0 -1 8 6Q0 14 -8 6','#ffb09d')
 }else if(singing){
  fill(g,'M-25 -4 C-28 -19 22 -19 25 -6 Q24 21 1 21 Q-21 21 -25 -4Z','#8a3134','#732f36',2)
  fill(g,'M-19 9 Q-1 -1 20 9 Q2 30 -19 9','#ff9c89')
  fill(g,'M-17 -11 Q0 -14 17 -11 L14 -7 L-13 -7Z','#fff8ed')
 }else if(m.id=='dragon'||m.id=='sun')fill(g,'M-13 -3 Q1 1 13 -4 Q12 12 0 12 Q-10 12 -13 -3Z','#fa9581','#8f5554',2)
 g.restore()
}
async function run(images,ids){
 const meta=[],props=[]
 ids.DRAWING=images.length
 for(let i=0;i<4;i++){
  let m=models[i],{data:d,info:{width:w,height:h}}=await sharp(src+m.id+'.webp').ensureAlpha().raw().toBuffer({resolveWithObject:true})
  const regions=isolate(d,w,h,m),canv=[]
  for(let j=1;j<=3;j++){
   const c=createCanvas(w,h),g=c.getContext('2d'),a=g.createImageData(w,h)
   a.data.set(d)
   for(let p=0;p<w*h;p++)if(regions[p]!==j)a.data[p*4+3]=0
   g.putImageData(a,0,0);canv.push(c)
  }
  let [top,chin,shoulder,waist,hem,sole]=m.marks,s=sole-top
  props.push([(chin-top)/s,(shoulder-top)/s,(waist-top)/s,(hem-top)/s,(m.shoes[0]-m.x)/s,(m.shoes[1]-m.x)/s,(m.mouth[0]-m.x)/s,(m.mouth[1]-top)/s,...m.anchor])
  async function add(key,path='',view=0,move=0,face=-1,mask='',plate=null){
   let c=createCanvas(w,h),g=c.getContext('2d')
   if(path)g.clip(new Path2D(path))
   if(mask)g.clip(new Path2D(mask))
   g.drawImage(canv[view],0,0)
   if(face>0)expr(g,m,face,canv[0])
   if(path===m.head){
    // The raised tips rotate about their roots. Leave a small underlap.
    if(!i)g.clearRect(134,150,166,92)
    if(i===2){g.clearRect(99,207,109,53);g.clearRect(364,207,117,52)}
   }
   if(plate)plate(g)
   const a=g.getImageData(0,0,w,h).data
   let x0=w,x1=-1,y0=h,y1=-1
   for(let k=0;k<w*h;k++)if(a[4*k+3]>10){let x=k%w,y=k/w|0;x0=Math.min(x0,x);x1=Math.max(x1,x);y0=Math.min(y0,y);y1=Math.max(y1,y)}
   if(x0>x1)throw Error(m.id+' '+key)
   x0=Math.max(0,x0-2);y0=Math.max(0,y0-2);x1=Math.min(w-1,x1+2);y1=Math.min(h-1,y1+2)
   let ww=x1-x0+1,hh=y1-y0+1
   const pivot=view===0?m.x:view===1?m.sx:m.bx
   const x=(x0+.5*ww-pivot)/s,y=(y0+.5*hh-top+move)/s
   meta.push([x,y,hh/s])
   if(i===0)ids['PART_'+key]=meta.length-1
   if(i&&ids['PART_'+key]!==meta.length-1-i*ids.PARTS)throw Error('inconsistent rig')
   const height=Math.min(hh,Math.max(84,Math.round(hh/s*(view||key==='ORIG'?320:425))))
   let tex=await sharp(Buffer.from(g.getImageData(x0,y0,ww,hh).data),{raw:{width:ww,height:hh,channels:4}}).resize({height}).png().toBuffer()
   images.push(tex)
  }
  await add('ORIG')
  await add('LEFT','',1)
  await add('BACK','',2)
  await add('HEAD',m.head)
  await add('JOY',m.head,0,0,1)
  await add('SING',m.head,0,0,2)
  await add('WINK',m.head,0,0,3)
  await add('SOFT',m.head,0,0,4)
  await add('HUM',m.head,0,0,5)
  await add('BLINK',m.head,0,0,6)
  await add('SMILE',m.head,0,0,7)
  // Sockets for the whale forelock and the cat ears. Keep the asymmetric
  // pins on their original side. Other actors use the uncut head.
  await add('TIP0',!i?'M126 154H308V247L276 254L256 245H170L168 280H126Z':
   i===2?'M101 200H230V267L180 288L110 315Z':i===1?'M388 376H410V414H388Z':'M415 354H460V406H415Z')
  await add('TIP1',i===2?'M350 202H487L471 326L363 285Z':
   !i?'M397 371H450V418H397Z':i===1?'M399 404H413V450H399Z':'M426 378H450V407H426Z')
  // Inner lock of hair backs the shoulder opening when the hand is raised.
  let width=[151,101,112,92][i]
  await add('INNER','M'+(m.bx-width)+' '+(chin-98)+'h'+(2*width)+'v'+(hem-chin+32)+'h-'+(width*2)+'Z',2)
  await add('MANTLE',m.hair,0,0,-1,'M0 360H577V840H0Z',g=>{
   g.globalCompositeOperation='destination-out'
   for(const a of m.arms)fill(g,a,'black','black',1)
   fill(g,m.dress,'black','black',3)
   fill(g,m.body,'black','black',2)
   if(i!==3)fill(g,m.tail,'black','black',1)
   for(const a of m.feet)fill(g,a,'black','black',3)
   if(i===2)fill(g,'M177 708H395V817H177Z','black')
   // Back hair continues over the arm socket. A fixed material backing
   // prevents the old hands or a rectangular hole appearing on a wave.
   g.globalCompositeOperation='destination-over'
   for(let a of m.arms){
    g.save()
    g.clip(new Path2D(a))
    const hw=[141,96,160,100][i]
    g.drawImage(canv[2],m.bx-hw,0,hw*2,h,m.x-208,-7,416,h)
    g.restore()
   }
  })
  // Repaint the root of the cat's plume, which was behind the back curls
  // on the turnaround. It stays attached when the hip reverses under the hair.
  await add('TAIL',i===2?'M350 625H563V843H350Z':m.tail,0,0,-1,'',g=>{
   if(i===2){
    g.clearRect(0,0,w,h)
    const plume=g.createLinearGradient(406,682,511,724)
    plume.addColorStop(0,'#645ac4');plume.addColorStop(.57,'#987bee');plume.addColorStop(1,'#7b92fa')
    fill(g,'M383 695Q414 650 473 659Q505 663 510 708Q492 728 428 743Z',plume,'#594283',1.5)
    g.save();g.clip(new Path2D(m.tail));g.drawImage(canv[0],0,0);g.restore()
   }
   g.globalCompositeOperation='destination-out';fill(g,m.arms[1],'black','black',6);fill(g,m.dress,'black','black',2)
   // Restore the occluded area of the tail below the two swinging sash
   // ends from the rear model. The moving ribbon uncovers this material.
   if(i==2){
    g.save()
    g.globalCompositeOperation='destination-over'
    g.clip(new Path2D('M381 681Q450 670 508 698L500 760Q483 812 439 821L398 769Z'))
    g.drawImage(canv[2],1205,671,141,149,379,685,134,146)
    g.restore()
   }
  })
  await add('BODICE',m.body)
  await add('APRON',m.dress)
  // Costume panels above an extended shoe. The panel follows each centre
  // seam and leaves room for the tip to pass in front of the side train.
  const panels=['M207 642H348L389 710Q394 760 360 800H153L146 726Z',
   'M211 595H327L351 744L334 806Q275 819 206 803L178 754Z',
   'M216 606H357L414 671L365 724H193L168 670Z',
   'M205 574H321L405 753L368 801H165L135 751Z']
  await add('LAP',m.dress,0,0,-1,panels[i])
  const backs=['M143 565L408 562L471 687L381 752L165 748L98 691Z',
   'M164 520L371 531L453 667Q528 682 517 766L432 794L380 705L164 691L101 625Z',
   'M178 552L399 545L428 675L419 698L194 692L112 669Z',
   'M121 530H399L450 681L387 757L151 730L79 655Z']
  await add('LINING','',0,0,-1,'',g=>{
   g.clearRect(0,0,w,h)
   g.clip(new Path2D(backs[i]))
   if(i===1||i===3){
    // Only the central back locks are used for the sleeve sockets.
    // The hands at the outer edges of the back view are never in this patch.
    const mw=i===1?99:102
    g.drawImage(canv[2],m.bx-mw,0,2*mw,h,m.x-200,-15,400,h)
    if(i===1){
     g.save();g.clip(new Path2D('M349 609L432 656L526 668V825H355Z'))
     g.drawImage(canv[2],1238,631,205,205,359,631,173,178);g.restore()
    }
   }else g.drawImage(canv[2],m.x-m.bx,0)
  })
  for(let side of [0,1]){
   const sign=side?1:-1,x=m.x+sign*(i==1?62:i==2?81:56)
   await add('PLEAT'+side,m.dress,0,0,-1,'M'+x+' '+(waist+22)+' h'+(sign*251)+' v300h'+(-sign*212)+'Z')
   await add('ARM'+side,m.arms[side])
   // A tucked upper contact patch using the shin from the model itself.
   // Hidden by the front of the skirt except during a deep weight shift.
   const xS=m.shoes[side],span=[22,19,25,21][i],line=[790,811,754,805][i]
   await add('FOOT'+side,'',0,0,-1,'',g=>{
    g.clearRect(0,0,w,h)
    g.drawImage(canv[0],xS-span,line,2*span,4,xS-span,line-46,2*span,47)
    g.save();g.clip(new Path2D(m.feet[side]))
    g.drawImage(canv[0],0,0)
    g.globalCompositeOperation='destination-out';fill(g,m.dress,'black')
    g.restore()
    g.drawImage(canv[0],xS-span,line,2*span,4,xS-span,line-46,2*span,46-(line-hem)+5)
   })
  }
  // Original back view of the skirt has different folds from the front.
  const bw=[115,142,89,116][i]
  await add('TRAIN','M'+(m.bx-bw)+' '+(hem-65)+'h'+(2*bw)+'v'+(i===2?48:58)+'h-'+(2*bw)+'Z',2)
  if(i===0)ids.PARTS=meta.length
 }
 const records=meta.map(row=>row.map(n=>+n.toFixed(7))),p=props.map(row=>row.map(n=>+n.toFixed(7)))
 fs.writeFileSync(dst+'model.json',JSON.stringify([records,p]))
 let definition=(name,r)=>'static const double '+name+'[]['+r[0].length+']={\n'+r.map(a=>'{'+a+'}').join(',\n')+'\n};\n'
 fs.writeFileSync(dst+'model.h',definition('partData',records)+definition('measurements',p)+
 'static double texInfo(int a,int d){return partData[a][d];}\nstatic double shape(int i,int d){return measurements[i][d];}\n')
}
module.exports=run
