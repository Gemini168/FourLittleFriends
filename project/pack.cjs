// Resource compiler for the desktop and local preview. Run with Node.js, sharp, @napi-rs/canvas and pngjs.
const {PNG}=require('pngjs'), fs=require('fs'), sharp=require('sharp')
const {createCanvas,Path2D,GlobalFonts}=require('@napi-rs/canvas')
const dir=__dirname, dest=dir+'/../build/'
const images=[], ids={}
const pal=['#32548d','#776298','#6753af','#ab543a']
async function extract(parts=false){
 const base=images.length
 if(parts){ids.SOCK=base;ids.CUFF=base+16;ids.TURN=base+32;ids.ROLLPOSE=base+48;ids.LAND=base+64}
 for(const [j,n] of (parts?['shoeArt','armArt','turnArt','rollArt','landingArt','trimArt']:['idle','play','steps','snow','holiday','dance','stride','concert','routine','outdoor']).entries()){
  const {width:w,height:h,data:d}=PNG.sync.read(fs.readFileSync(dir+'/assets/'+n+'.png'))
  // Locate the four-by-four action cells by their main opaque region. The source PNG files are kept intact.
  const labels=new Int32Array(w*h),comp=[]
  for(let i=0;i<w*h;i++){
   if(d[4*i+3]<83||labels[i])continue
   const cur=comp.length+1,q=[i];labels[i]=cur
   let left=w,right=0,top=h,bot=0
   for(let p=0;p<q.length;p++){
    const pos=q[p],x=pos%w,y=pos/w|0
    if(x<left)left=x;if(x>right)right=x;if(y<top)top=y;if(y>bot)bot=y
    for(const u of [pos-1,pos+1,pos-w,pos+w])if(!labels[u]&&d[4*u+3]>=83){labels[u]=cur;q.push(u)}
   }
   comp.push({n:q.length,left,right,top,bot,cur})
  }
  const bodies=comp.filter(c=>c.n>10000)
  if(bodies.length!==16)throw Error('Check atlas '+n)
  for (const {left,right,top,bot,cur} of bodies){
   const row=Math.floor((top+bot)*2/h),col=Math.floor((left+right)*2/w)
   const x0=Math.max(left-4,0),y0=Math.max(top-4,0),ww=Math.min(w-x0,right+5-x0),hh=Math.min(h-y0,bot+5-y0)
   const buf=Buffer.alloc(ww*hh*4)
   for(let y=0;y<hh;y++)for(let x=0;x<ww;x++){
    const p=(y+y0)*w+x+x0,a=d[p*4+3],o=(y*ww+x)*4
    if(a<18)continue
    if(labels[p]&&labels[p]!=cur&&comp[labels[p]-1].n>8000)continue
    buf[o]=d[p*4];buf[o+1]=d[p*4+1];buf[o+2]=d[p*4+2];buf[o+3]=a<68?Math.max(0,(a-18)*1.36):a
   }
   // Front/back accessory continuity pass. The retouched side drawings
   // replace their original slots, so only one drawing can be on screen.
   let slot=parts?base+j*16+row*4+col:row*40+j*4+col
   if(n==='trimArt'){
    const T=ids.TURN,L=ids.LAND,R=ids.ROLLPOSE
    slot=[T+2,L,R,R+1,R+2,R+3,L+2,L+3,T+6,R+4,R+5,R+6,T+14,R+12,R+13,R+14][row*4+col]
   }
   images[slot]=await sharp(buf,{raw:{width:ww,height:hh,channels:4}}).resize({height:parts?(j>=2?268:108):214}).png().toBuffer()
  }
 }
}
function pen(n,w,h,fn){
 if(n)ids[n]=images.length
 const z=2,c=createCanvas(w*z,h*z),g=c.getContext('2d');g.scale(z,z);g.lineCap='round';g.lineJoin='round'
 const path=(shape,fill,line,sw=2)=>{let p=new Path2D(shape);if(fill){g.fillStyle=fill;g.fill(p)}if(line){g.strokeStyle=line;g.lineWidth=sw;g.stroke(p)}}
 const circ=(x,y,r,fill,sy=r)=>{g.beginPath();g.ellipse(x,y,r,sy,0,0,Math.PI*2);g.fillStyle=fill;g.fill()}
 const grad=(a,b,ht=h)=>{let f=g.createLinearGradient(0,0,0,ht);f.addColorStop(0,a);f.addColorStop(1,b);return f}
 fn(g,path,circ,grad);images.push(c.toBuffer('image/png'))
}
function shapes(){
 const rim='#8ca5d2',ink='#424265'
 pen('CRACKER',38,78,(g,p,c,gf)=>{
  p('M19 16 L15 6L22 1',null,'#7c333f',3)
  p('M3 17 Q17 10 35 17V70Q18 77 3 70Z',gf('#ff5949','#cd152b'),'#902a36',2.5)
  for(const y of [20,60]){g.fillStyle='#ffe271';g.fillRect(5,y,28,6)}
  p('M18 30 L30 43 L18 56 L8 43Z','#ffcf55');c(18,43,5,'#ed4329')
 })
 pen('LIGHT',90,118,(g,p,c,gf)=>{
  p('M45 82L45 113M40 91L39 114M50 91L51 114',null,'#f74233',4)
  g.fillStyle='#ffc64c';g.fillRect(24,5,42,80)
  c(45,45,42,'#af2930',36);c(45,45,39,gf('#ff7652','#da2037',77),34)
  for(const x of [14,28,62,76])p('M45 11 Q'+(x<45?x-10:x+10)+' 45 45 79',null,'#ffd478',2)
  c(45,47,10,'#ffe38e',12)
 })
 pen('PAPER',22,43,(g,p)=>p('M2 6L19 2L20 36L4 40Z','#ff493c','#ab2a2d',2))
 pen('COIN',44,44,(g,p,c)=>{c(22,22,20,'#df812d');c(22,22,17,'#ffe66f');c(22,22,12,'#fbb139');g.fillStyle='#ffe980';g.fillRect(16,16,12,12)})
 pen('SNOWBALL',116,116,(g,p,c)=>{
  let f=g.createRadialGradient(42,27,3,59,58,57);f.addColorStop(0,'#fff');f.addColorStop(.6,'#f4fbff');f.addColorStop(.87,'#d8ecff');f.addColorStop(1,'#b7d3f5');
  c(58,58,56,rim);c(58,58,53.3,f);c(39,29,13,'#fff',8);c(77,78,4,'#bbd6f787');c(85,71,2,'#b1d0f589');c(32,74,2,'#c2ddfe')
 })
 pen('FACE',104,54,(g,p,c)=>{
  for(const x of [26,78]){c(x,14,6,ink,8);c(x-1.5,11,1.85,'white');c(x<40?16:88,27,9,'#fea59a',5)}
  p('M36 37 Q52 53 68 36',null,ink,3.3)
 })
 pen('CARROT',54,24,(g,p,c,gf)=>{p('M10 3 Q-2 11 10 21 Q27 21 51 12 Q30 3 10 3Z',gf('#ffca53','#ec6c2a'),'#bf5a35',2.5);p('M15 6l1 5 M22 18l1-4',null,'#d05f27',2)})
 pen('SCARF',133,91,(g,p,c,gf)=>{
  p('M81 26 Q78 62 101 79 L125 65 Q103 56 104 19Z','#d7385c','#8a3757',3);
  p('M12 12 Q65 24 110 7 Q120 13 118 30 Q69 51 11 36 Q4 20 12 12Z',gf('#ff936a','#ed395f',38),'#8a3757',3)
  p('M79 11l8 26 M39 16l5 24 M102 78l-4-9 18-11',null,'#ffcc8f',6)
  p('M75 23 Q77 13 93 16 L103 27 Q97 43 83 40 Q74 36 75 23Z','#ff7460','#9f3650',3)
  for(const y of [55,77])c(57,y,5,ink)
 })
 pen('CAP',114,90,(g,p,c,gf)=>{
  p('M11 66 Q10 20 53 16 Q96 17 102 67Z',gf('#ffa884','#dd2858',65),'#92304d',3)
  p('M35 59 Q35 29 48 21 M59 25l2 32 M74 29 Q83 39 83 59',null,'#f57673',4)
  p('M11 55 Q61 50 102 58 Q112 66 105 81 Q53 75 7 82 Q3 68 11 55Z','#fff8df','#aa6380',3)
  for(let i=0;i<7;i++)p('M'+(19+i*12)+' 63l-1 9',null,'#edbd9f',2)
  c(54,16,15,'#bd6580');c(54,16,12,'#fff5cf')
 })
 pen('DRIFT',1120,56,(g,p,c,gf)=>{
  p('M4 49 Q54 19 183 25 Q283 -3 413 31 Q593 -14 719 25 Q786 8 866 26 Q1062 8 1116 47 Q874 56 567 53 Q183 57 4 49Z',gf('#ffffff','#daefff'),'#9fbbe0',2)
  for(let i=0;i<11;i++)c(65+i*99,39+4*Math.sin(i*4),4,'#b5d8f277',2)
 })
 pen('FLAKE',52,52,(g,p,c)=>{
  g.translate(26,26);for(let i=0;i<6;i++){
   for(const [w,col] of [[5,'#a3c6e9'],[3,'#fff']])p('M0 0L0 22M-6 11L0 16L6 11',null,col,w)
   g.rotate(Math.PI/3)
  }
 })
 pen('STAR',50,50,(g,p,c,gf)=>p('M25 3L32 17L48 20L36 31L39 46L25 39L11 46L14 30L2 20L18 17Z',gf('#fff68b','#ffbd36'),'#d78c32',2.8))
 pen('HEART',54,51,(g,p,c,gf)=>{p('M27 47 Q-5 26 5 10 Q13 -1 27 12 Q42 -2 49 11 Q59 27 27 47Z',gf('#ffb1c1','#fc5380'),'#bc4d6f',2.5);c(13,15,3,'#fff')})
 pen('SPARK',40,48,(g,p)=>p('M20 1 Q23 21 39 24 Q23 26 20 47 Q16 26 1 24 Q17 22 20 1Z','#fff7b2','#df9750',2))
 pen('FLUFF',75,43,(g,p,c)=>{
  p('M5 36 Q11 3 69 6 Q65 33 37 33 L47 25 Q22 38 5 36Z','#fffcf3','#bca4b7',2.5);p('M8 36 Q28 22 52 15',null,'#d9ccdb',3)
 })
 pen('PILLOW',109,85,(g,p,c,gf)=>{
  p('M7 5 Q54 11 99 4 L105 9 Q97 45 104 77 L99 82 Q57 74 10 81 L5 77 Q13 43 4 10Z',gf('#fffef2','#ffdeae'),'#aa745d',3.1);
  p('M13 14L20 19M89 64L96 71M94 13L87 20M13 73L21 66',null,'#d6a976',3)
  p('M54 22 Q58 37 76 42 Q58 46 54 61 Q49 46 32 42 Q49 37 54 22Z','#ecab68')
 })
 pen('BALL',98,98,(g,p,c,gf)=>{
  c(49,49,47,'#724765');c(49,49,44,'#fff4d8')
  p('M54 6 Q91 14 93 50 Q68 22 48 34 Q61 9 54 6','#ff7c69')
  p('M93 51 Q85 92 47 93 Q69 60 47 35 Q79 48 93 51','#5abfd4')
  p('M45 93 Q8 88 5 50 Q33 63 46 35 Q30 81 45 93','#ffb242')
  p('M5 49 Q6 14 47 5 Q26 17 44 35 Q18 20 5 49','#b28af9')
  c(45,35,12,'#fff8eb');c(45,35,8,'#f5a9ad');c(25,22,6,'#ffffffb8')
 })
 pen('SHADOW',256,42,(g,p,c)=>{g.translate(128,21);g.scale(6,1);let f=g.createRadialGradient(0,0,0,0,0,20);f.addColorStop(0,'#27334c7a');f.addColorStop(1,'#29396c00');c(0,0,20,f)})
 pen('SNOOZE',72,76,(g,p,c)=>{g.lineJoin='round';g.font='bold 48px sans-serif';g.fillStyle='#63679e';g.strokeStyle='#fff';g.lineWidth=7;g.strokeText('Z',6,65);g.fillText('Z',6,65);g.font='bold 30px sans-serif';g.strokeText('z',45,27);g.fillText('z',45,27)})
}
const words={
 BAND:'一二三，起！',SOLO:'这段我来！',TUNE:'鼓点跟上！',ENDSONG:'再唱一首？',
 BLUB:'看我的泡泡！',BIGSOAP:'比我还大！',BURST:'噗，破啦！',
 RAIN:'下雨啦！',COVER:'来我伞下！',ARC:'快看彩虹！',
 COMETS:'有流星耶！',PRAY:'闭眼许个愿',SECRET:'说出来就不灵啦',
 BOOKS:'读到哪儿了？',CAKE:'点心时间！',TEA:'干杯～',
 TASK:'开工开工！',NAP:'谁在摸鱼？',DONE:'总算写完啦',SAVE:'记得保存呀！',
 WAND:'变小魔法！',TINY:'哎？我缩水了',UNDO:'变回来啦！',
 FOLD:'试飞一号！',CATCH:'接住了！',LOOP:'绕一圈再回来',
 FLY:'芜湖～',BOUNCE:'着陆成功！',HELLO:'在看我吗？',
 YEAR:'过年啦！',POP:'捂住耳朵！',LION:'醒狮登场！',SWAP:'换我们来！',WISH:'新年快乐！',
 WAKE:'我醒着呢！',LAND:'安全着陆！',SNOW:'堆个雪人吧！',ROLL:'再滚大一点！',NOSE:'胡萝卜来啦！',SCARF:'围巾可别忘了',READY:'看我的雪球！',COLD:'哇，好冰！',AIM:'轮到我啦！',ATTACK:'小心身后！',FIVE:'雪人也想玩！',
 PILLOW:'接招吧！',HIT:'谁偷袭我？',BACK:'还给你！',OOPS:'哎哟！',JOIN:'我们也来！',PEACE:'好啦，平手！',
 RUN:'来追我呀！',TAG:'抓到你啦！',FAST:'等等我！',WIN:'我赢啦！',
 PASS:'接住哦！',HERE:'传给我！',AGAIN:'再来一轮！',GOOD:'好球！',
 HI:'来击掌！',CLAP:'配合默契！',YEAH:'耶！',RICE:'开饭啦！',SLOW:'慢点，别噎着',MORE:'还能再来一碗',FULL:'吃饱啦～',
 SLEEP:'一起眯会儿吧',DREAM:'梦里也有饭…',
 TOUCH:'有白饭吗？',T1:'我才不胖！',T2:'再摸一下嘛',T3:'小龙报到！',T4:'翅膀有点痒',T5:'稳稳接住！',T6:'喵？',T7:'星星送给你',T8:'耳朵会动哦',T9:'读到哪页了？',T10:'书先借你啦',T11:'休息一下吧'
}
function textCards(){
 const names=['DeepSeek','GPT','Gemini','Claude']
 names.forEach((s,i)=>{
  let w=[152,90,124,126][i]
  pen(i?'':'NAME',w,40,(g,p,c,gf)=>{
   g.beginPath();g.roundRect(1,1,w-2,38,19);g.fillStyle='#fffefaee';g.fill();g.strokeStyle=pal[i]+'60';g.lineWidth=1.8;g.stroke()
   c(18,20,5,pal[i]);g.fillStyle=pal[i];g.font='bold 23px "DejaVu Sans"';g.textAlign='center';g.textBaseline='middle';g.fillText(s,0.5*w+8,20.7,w-36)
  })
 })
 for(const [k,txt]of Object.entries(words)){
  let w=txt.length*26+44
  pen('LINE_'+k,w,66,(g,p,c)=>{
   g.fillStyle='#fffdf7';g.strokeStyle='#5c5578';g.lineWidth=2.6
   let x=w/2
   p('M28 3 H'+(w-28)+' Q'+(w-3)+' 3 '+(w-3)+' 28 Q'+(w-3)+' 53 '+(w-28)+' 53 H'+(x+9)+' L'+(x-1)+' 63 L'+(x-8)+' 53 H28 Q3 53 3 28 Q3 3 28 3Z','#fffef9','#615776',2.35)
   g.font='bold 26px "Noto Sans CJK SC","Noto Sans CJK JP","Microsoft YaHei", sans-serif';g.fillStyle='#413b5a';g.textAlign='center';g.textBaseline='middle';g.fillText(txt,w/2,27.6,w-26)
  })
 }
}
async function compile(){
 await extract();shapes();require('./props.cjs')(pen);textCards()
 await extract(true)
 ids.SLEEVE=images.length
 for(let i=0;i<4;i++){
  const src=images[ids.CUFF+4*i+1],{width,height}=await sharp(src).metadata()
  let cut=Math.round(height*[.642,.574,.594,.618][i])
  let old=await sharp(src).extract({left:0,top:0,width,height:cut}).png().toBuffer()
  images.push(old)
 }
 // Foreground sole. The rounded collar is covered by the centre fold.
 ids.TOE=images.length
 for(let i=0;i<4;i++){
  const src=images[ids.SOCK+4*i+3],{width,height}=await sharp(src).metadata()
  let c=createCanvas(width,height),g=c.getContext('2d')
  g.fillStyle='#fff';g.beginPath();g.ellipse(width*.50,height*.66,width*.55,height*.436,0,0,Math.PI*2);g.fill()
  images.push(await sharp(src).composite([{input:c.toBuffer('image/png'),blend:'dest-in'}]).png().toBuffer())
 }
 await require('./hands.cjs')(images,ids)
 await require('./atelier.cjs')(images,ids)
 await require('./tumble.cjs')(images,ids)
 require('./fan-art.cjs')(images,ids)
 // Knee-to-hip underlays. Fixed width in model space, round overlapping
 // ends. Different lengths represent foreshortening, not scaling the legs.
 ids.JOINT=images.length
 for(let i=0;i<4;i++)for(let n=0;n<29;n++){
  const w=[56,55,68,58][i],h=w+n*10+6
  const c=createCanvas(w+6,h),g=c.getContext('2d')
  const skin=g.createLinearGradient(0,0,w,0)
  skin.addColorStop(0,['#c6bfd7','#dbc8d2','#ecbcae','#e5caba'][i])
  skin.addColorStop(.45,['#fdfaff','#fffdfa','#fff1e5','#fff7e9'][i])
  skin.addColorStop(1,['#ded2e7','#e3d7e3','#ffdcca','#f6ded3'][i])
  g.fillStyle=skin;g.strokeStyle=['#615577','#836782','#935867','#915750'][i];g.lineWidth=2.25
  g.beginPath();g.roundRect(3,3,w,h-6,w/2);g.fill();g.stroke()
  images.push(c.toBuffer('image/png'))
 }
 require('./rig.cjs')(pen);require('./music.cjs')();require('./cues.cjs')()
 const packed=[],web=[],meta=[],pyramid=[],first=[];let at=0
 for(let i=0;i<images.length;i++){
  let png=images[i]
  let stream=sharp(png)
  let {data,info:{width:w,height:h}}=await stream.ensureAlpha().raw().toBuffer({resolveWithObject:true})
  for(let y=0;y<data.length;y+=4){
   const a=data[y+3]/255,red=data[y]
   data[y]=Math.round(data[y+2]*a);data[y+1]=Math.round(data[y+1]*a);data[y+2]=Math.round(red*a)
  }
  meta.push([at,w,h]);packed.push(data);at+=w*h
  // Mip levels are built in premultiplied colour to avoid a bright halo
  // around alpha edges when a sleeve moves by fractions of a pixel.
  first.push(pyramid.length)
  while (w>23&&h>26){
   const nw=Math.ceil(w/2),nh=Math.ceil(h/2),next=Buffer.alloc(nw*nh*4)
   for(let y=0;y<nh;y++)for(let x=0;x<nw;x++){
    const a=(y*w*2+x*2)*4, b=x*2+1<w?a+4:a,offset=y*2+1<h?4*w:0
    for(let c=0;c<4;c++)next[(y*nw+x)*4+c]=(data[a+c]+data[b+c]+data[a+c+offset]+data[b+c+offset]+2)>>2
   }
   pyramid.push([at,nw,nh]);packed.push(next);at+=nw*nh;data=next;w=nw;h=nh
  }
  let webp=await sharp(png).webp({quality:92,alphaQuality:96,effort:4}).toBuffer()
  web.push('data:image/webp;base64,'+webp.toString('base64'))
 }
 fs.writeFileSync(dest+'pack.bin',Buffer.concat(packed))
 fs.writeFileSync(dest+'pack.json',JSON.stringify({ids,web,meta}))
 fs.writeFileSync(dest+'pack.h',Object.entries(ids).map(([k,v])=>'#define '+k+' '+v).join('\n')+'\nstatic const unsigned atlas[][3]={'+meta.map(m=>'{'+m+'}').join(',')+'};\n')
 first.push(pyramid.length)
 fs.appendFileSync(dest+'pack.h','static const unsigned mipBase[]={'+first+'};\nstatic const unsigned mip[][3]={'+pyramid.map(m=>'{'+m+'}').join(',')+'};\n')
 if(ids.SOCK!==ids.LINE_T11+1 || ids.CRACKER!==160)throw Error('Unexpected pet count')
 await sharp(images[0]).resize(64,64,{fit:'contain',background:'#00000000'}).png().toFile(dest+'icon.png')
 console.log(at*4,'bytes',web.length,'sprites')
}
compile().catch(e=>{console.error(e);process.exit(1)})
