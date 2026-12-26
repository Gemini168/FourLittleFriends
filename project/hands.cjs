// Local hand studies, oriented down the forearm. The pivot is (54,21).
// Retain the painted sleeves and ruffles of the original costume atlas.
const {createCanvas,Path2D}=require('@napi-rs/canvas')
module.exports=async function(images,ids){
 ids.FOREARM=images.length
 for(let i=0;i<4;i++){
  const sharp=require('sharp')
  const {data,info:{width,height}}=await sharp(images[ids.CUFF+4*i+1]).ensureAlpha().raw().toBuffer({resolveWithObject:true})
  const cutoff=[79,78,76,78][i]
  let kept=0
  for(let y=0;y<height;y++)for(let x=0;x<width;x++){
   const k=4*(y*width+x)
   if(y>=cutoff+Math.min(6,Math.pow((x-width*.5)/8,2)))data[k+3]=0
   if(data[k+3]>128)kept++
  }
  if(kept<1200)throw Error('Missing forearm ink at '+i)
  images.push(await sharp(data,{raw:{width,height,channels:4}}).png().toBuffer())
 }
 ids.HAND=images.length
 // Fist, half-unfurled, spread palm, offering palm, one half of a heart, foreshortened fist.
 ids.KNUCKLE=images.length+6
 for(let k=0;k<10;k++){
  const c=createCanvas(108,108),g=c.getContext('2d')
  const b=g.createLinearGradient(20,80,65,21)
  b.addColorStop(0,'#ffbfab');b.addColorStop(.48,'#fff2dd');b.addColorStop(1,'#ffe1cc')
  g.lineJoin=g.lineCap='round'
  const p=(s,fill=b,col='#653746',w=2.7)=>{
   const q=new Path2D(s);if(fill){g.fillStyle=fill;g.fill(q)}
   g.strokeStyle=col;g.lineWidth=w;g.stroke(q)
  }
  const fold=s=>p(s,null,'#c98273',1.9)
  if(k===0){
   p('M38 12L70 12L72 29Q84 33 84 48Q85 58 80 62Q79 77 67 76Q60 83 50 78Q43 82 36 76Q23 76 23 60Q20 43 32 35Z')
   fold('M79 62Q75 53 68 52L55 54Q49 54 50 48Q52 42 64 40M38 75L37 66M51 77L50 68M67 75L65 66')
  }else if(k===1){
   p('M37 14L69 14L72 35Q91 51 88 59Q86 66 78 60L71 54Q77 80 71 82Q66 85 62 78Q62 89 54 89Q50 90 47 83Q38 89 34 79Q25 82 25 69L30 47Z')
   fold('M34 79L35 68M47 83L47 70M62 78L60 68')
  }else if(k===2){
   p('M38 12L70 12L74 34L94 47Q102 56 94 60Q90 63 75 55L83 78Q86 89 78 90Q72 90 64 72L66 91Q65 102 56 98Q51 97 49 75L44 91Q40 101 33 96Q29 93 35 71L26 83Q18 92 14 84Q12 81 22 63Q25 54 29 45Z')
   fold('M70 51Q57 53 51 65')
  }else if(k===3){
   p('M39 13L67 13Q70 28 68 42Q65 59 75 79Q80 92 71 91Q67 97 60 92Q52 96 46 87Q33 74 33 57L20 67Q11 72 9 64Q8 59 19 51Q29 41 35 39Z')
   fold('M71 91Q61 82 56 73M60 92L46 74M33 57Q37 49 42 47')
  }else if(k===4){
   p('M27 88L10 62Q4 46 15 31C32 7 61 11 80 34Q84 40 79 45Q75 49 66 43Q39 26 32 47Q28 58 49 67L70 76Q79 81 74 89Q71 94 64 92L44 87Z')
   fold('M16 58Q20 70 32 73M27 83L36 78')
  }else if(k===6){
   // Knuckles up. Thumb folded behind the index finger.
   p('M37 12L69 12L73 30Q88 41 86 58L81 68Q78 77 67 76Q59 84 49 79Q40 81 34 74Q21 74 20 61L24 40L34 30Z')
   fold('M34 74L34 65M49 79L49 68M67 76L66 66M80 66Q84 55 76 49')
   p('M39 50Q53 44 65 49',null,'#fff8ed',3)
  }else if(k===7){
   // Side fist with a loose thumb on the upper edge.
   p('M38 12L68 12L68 30Q89 38 86 52L80 66Q73 82 58 79L36 75Q22 69 24 55L30 40Z')
   fold('M84 52Q83 42 71 43L61 48M78 68L68 62M67 77L58 68M51 76L46 67')
  }else if(k===8){
   // Dorsal half-open hand.
   p('M37 13L69 13L74 34Q79 42 93 49C101 56 94 64 87 60L77 55L79 76Q78 85 69 82Q68 93 57 88Q48 94 41 85Q28 87 27 76L28 52Z')
   fold('M41 85L40 70M57 88L55 71M69 82L67 69')
  }else if(k===9){
   // Foreshortened side of the spread hand.
   p('M36 14H69L69 37L82 51Q89 60 80 64L70 59L73 84Q74 94 65 92Q61 101 53 96L44 89Q37 89 34 78L29 55Z')
   fold('M65 92L59 68M53 96L46 72M44 89L39 76')
  }else{
   p('M39 17L69 17Q88 25 90 46L87 64Q80 84 56 84Q22 86 18 56Q17 28 39 17Z')
   fold('M25 39Q23 62 34 61Q44 63 43 40M43 58Q49 66 59 58L60 39M59 58Q71 64 75 54L75 37M75 54Q88 53 86 44M34 65Q41 75 58 73')
  }
  images.push(c.toBuffer('image/png'))
 }
}
