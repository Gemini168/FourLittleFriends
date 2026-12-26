// Four skin palettes. Drawn at 2x with a fixed wrist socket, in actor space.
// Anatomical right palm crosses the face from screen left. The left palm
// pronates through a series of foreshortened views without a mirror swap.
const {createCanvas,Path2D}=require('@napi-rs/canvas')
module.exports=(images,ids)=>{
 const ink=['#553141','#704252','#54273e','#6b342e']
 const tint=['#ffbda9','#ffc9bc','#ffb9ac','#ffbb97']
 const light=['#fff5ea','#fffbf5','#fff3e7','#fff1da']
 ids.COVER=images.length
 ids.FAN=ids.COVER+4
 ids.FAN_STEPS=13
 function paint(i,pose){
  const c=createCanvas(256,256),g=c.getContext('2d')
  g.scale(2,2);g.lineCap=g.lineJoin='round'
  const skin=g.createLinearGradient(42,109,64,21)
  skin.addColorStop(0,tint[i]);skin.addColorStop(.45,'#ffe1ce');skin.addColorStop(.76,light[i]);skin.addColorStop(1,'#ffe1d4')
  function path(d,fill=null,col=ink[i],w=2.8){
   const line=new Path2D(d)
   if(fill){g.fillStyle=fill;g.fill(line)}
   if(col){g.strokeStyle=col;g.lineWidth=w;g.stroke(line)}
  }
  const fold=(d)=>path(d,null,'#c37a69',1.85)
  if(pose<0){
   // Wrist (24,89), touch (82,43). Four relaxed fingers cup the nose.
   path('M5 80 Q17 72 23 59 C32 39 47 31 60 29 L78 26 Q89 24 90 32 Q107 31 106 41 Q115 46 106 55 Q109 64 99 67 L83 70 Q77 81 65 85 C48 89 37 98 31 108 Q12 105 5 80Z',skin)
   path('M36 89Q72 72 83 68L103 59Q104 67 82 69Q73 85 56 86L32 103Z','#e795813b',null)
   fold('M90 32Q78 33 61 39M106 41Q90 42 68 49M106 55Q91 55 70 61M83 70Q64 70 56 75')
   path('M42 49Q45 43 55 41',null,'#ffffffcc',3.4)
  }else{
   const v=pose/12
   // Constant spread and length. Small fingertip follow-through only.
   g.translate(64,96);g.transform(1,0,.038*(v-.5),1,0,0);g.translate(-64,-96)
   path('M44 111L43 90Q31 81 20 60C15 49 23 45 29 50L40 61L32 25Q30 14 39 14Q45 14 47 22L52 40L49 15C48 2 62 2 64 13L67 38L69 18C70 7 82 8 82 20L81 45L87 33C91 24 102 29 99 40L91 69Q90 80 82 91L81 111Q63 117 44 111Z',skin)
   path('M46 88Q77 92 90 63L84 80L79 92L79 108Q62 113 47 108Z','#de845228',null)
   fold('M40 61Q46 67 47 73M52 40L54 49M67 38L67 46M81 45L78 53')
   path('M59 56L61 62',null,'#ffffffc0',4)
  }
  images.push(c.toBuffer('image/png'))
 }
 for(let i=0;i<4;i++)paint(i,-1)
 for(let i=0;i<4;i++)for(let f=0;f<ids.FAN_STEPS;f++)paint(i,f)
}

