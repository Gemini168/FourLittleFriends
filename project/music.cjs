const fs=require('fs')
module.exports=function(){
 const waves=[1,2,3,4].map(i=>__dirname+'/../local/music'+i+'.wav')
 const ready=waves.every(p=>fs.existsSync(p))
 const data=waves.map(f=>ready?fs.readFileSync(f):Buffer.alloc(4))
 const offsets=data.map(w=>{
  if(!ready)return 0
  if(w.length<44||w.toString('ascii',0,4)!=='RIFF'||w.toString('ascii',8,12)!=='WAVE'||w.readUInt16LE(20)!==1||w.readUInt16LE(22)!==2||w.readUInt32LE(24)!==48000||w.readUInt16LE(34)!==16)throw Error('Use build/music.sh to convert all four tracks first.')
  for(let i=12;i+8<=w.length;){
   let n=w.readUInt32LE(i+4)
   if(w.toString('ascii',i,i+4)==='data'&&n>0&&n%4===0&&n+i+8<=w.length)return i+8
   i+=8+n+(n&1)
  }
  throw Error('No valid PCM data in WAV')
 })
 data.forEach((buf,i)=>fs.writeFileSync(__dirname+'/../build/music'+(i+1)+'.wav',buf))
 const count=data.map((w,i)=>ready?w.readUInt32LE(offsets[i]-4):0)
 fs.writeFileSync(__dirname+'/../build/music.h','#define HAVE_TRACKS '+Number(ready)+'\nstatic const unsigned wavHeaders[4]={'+offsets+'},wavData[4]={'+count+'};\n#define AUDIO_BUFFER '+Math.max(128,...data.map(f=>f.length))+'\n')
 console.log(ready?'Four local tracks':'Building without audio')
 return ready
}
