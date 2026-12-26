const fs=require('fs')
const p=JSON.parse(fs.readFileSync('build/pack.json'))
const ids=p.ids
const def='const '+Object.entries(ids).map(([k,v])=>k+'='+v).join(',')+';'
const script=fs.readFileSync('project/tumble.h','utf8')
 .replace('#include "../build/roll.h"',()=>fs.readFileSync('build/roll.h','utf8'))
 .replace(/static (?:double|int|void) (\w+)\(([^)]*)\)/g,(_,name,args)=>'function '+name+'('+args.replace(/double |int |void/g,'')+')')
 .replace(/\b(double|int) /g,'let ')
const exec=new Function(def+'function clip(x,a,b){return Math.min(b,Math.max(a,x))}function ease(a,b,v){return a+v*(b-a)}function soft(v){v=clip(v,0,1);return v*v*(3-2*v)} function gate(a,b,x){return soft((x-a)/(b-a))}function pulse(x,a,b,c){return gate(a,b,x)*(1-gate(b,c,x))}function arc(x){x=clip(x,0,1);return 4*x*(1-x)} const mx=Math.max,mn=Math.min,sine=Math.sin, floorInt=Math.trunc, frac=x=>x-Math.trunc(x), dsx=0,dsy=0,dscale=1; let data; function draw(){}function sprite(...args){data=args}'+script+';return (i,t)=> {data=null; specialPose(i,t,t*6.7);return data}')()

const sections={},bank=fs.readFileSync('build/pack.bin')
async function support(id,a){
 if(!sections[id]){
  const [at,w,h]=p.meta[id],data=bank.subarray(4*at,4*(at+w*h))
  const edge=[]
  for(let y=0;y<h;y++){
   let first=w,last=-1
   for(let x=0;x<w;x++)if(data[(y*w+x)*4+3]>112){
    first=Math.min(first,x);last=x
   }
   if(last>=0)for(const x of [first,last])edge.push([(x+.5-w*.5)/h,(y+.5-h*.5)/h])
  }
  sections[id]={edge,h}
 }
 const {edge,h}=sections[id]
 let far=0,s=Math.sin(a),c=Math.cos(a)
 for(const [x,y] of edge)far=Math.max(far,x*s+y*c)
 return far+.5/h
}
async function check(){
 let peak=0,aux,delta=0,samples=0
 for(let i=0;i<4;i++){
  let prev
  for(let k=362;k<576;k++){
   const t=k/120,d=exec(i,t)
   if(!d)continue
   const [id,x,y,a,flip,r]=d
   const bot=y+a*await support(id,flip?-r:r)
   const top=y-a*await support(id,(flip?-r:r)+Math.PI)
   if(prev)delta=Math.max(delta,Math.abs(top-prev))
   if(Math.abs(bot-1)>peak){peak=Math.abs(bot-1);aux={i,t,bot,id}}
   samples++;prev=top
  }
 }
 if(samples!==856||peak*196>1)throw Error("Ground contact regression")
 console.log({samples,peak,px196:peak*196,px118:peak*118,aux,delta})
}
check()


