const {execFileSync}=require('child_process')
const d=execFileSync('build/proof',['320','1','0','0','1','0'],{maxBuffer:8000000})
const w=1536,h=400,n=w*h*4
for(let i=0;i<4;i++){
 let count=0,common=0
 const box=[0,1].map(()=>[w,h,0,0])
 for(let y=0;y<h;y++)for(let x=0;x<384;x++){
  let q=4*(x+384*i+w*y)
  const inside=[q,q+n].map((k,idx)=>{
   const mask=Math.max(Math.abs(53-d[k]),Math.abs(35-d[k+1]),Math.abs(32-d[k+2]))>23
   if(mask){
    const b=box[idx]
    b[0]=Math.min(b[0],x);b[1]=Math.min(b[1],y);b[2]=Math.max(b[2],x);b[3]=Math.max(b[3],y)
   }
   return mask
  })
  if(inside[0]||inside[1])count++
  if(inside[0]&&inside[1])common++
 }
 console.log(['DeepSeek','GPT','Gemini','Claude'][i],...box.map(x=>x.join(',')),(common/count*100).toFixed(2)+'%')
}
