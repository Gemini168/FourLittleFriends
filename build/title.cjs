// Small program titles are exclusive to the exported video.
const fs=require('fs'), {createCanvas,loadImage}=require('@napi-rs/canvas');
(async()=>{
 const night=await loadImage('project/assets/night.png')
 for(let i=0;i<3;i++){
  let c=createCanvas(1280,720),g=c.getContext('2d')
  g.drawImage(night,0,0,1280,720)
  g.textAlign='center';g.textBaseline='middle';g.shadowColor='#0c144dce';g.shadowBlur=12;g.shadowOffsetY=3
  g.font='bold 18px "Noto Sans CJK SC","Noto Sans CJK JP",sans-serif'
  g.fillStyle='#ffe199';g.fillText('四 小 只     /     0'+(i+1),640,55)
  g.fillRect(528,55,37,1.6);g.fillRect(715,55,37,1.6)
  g.font='bold 43px "Noto Sans CJK SC","Noto Sans CJK JP",sans-serif'
  g.fillStyle='#fff6e4';g.fillText(['翻滚麦克风','大肥鱼交叉步','探头摇摆舞'][i],640,100)
  for(const side of [-1,1]){
   let x=640+side*(i==1?162:144)
   g.fillStyle='#ffdf98';g.beginPath()
   g.moveTo(x,85);g.quadraticCurveTo(x+1,98,x+11,100);g.quadraticCurveTo(x+1,102,x,115);g.quadraticCurveTo(x-1,102,x-11,100);g.quadraticCurveTo(x-1,98,x,85);g.fill()
  }
  const a=Buffer.from(g.getImageData(0,0,1280,720).data)
  for(let k=0;k<a.length;k+=4){let z=a[k];a[k]=a[k+2];a[k+2]=z}
  fs.writeFileSync('build/title'+i+'.raw',a)
 }
})().catch(e=>{console.error(e);process.exitCode=1})
