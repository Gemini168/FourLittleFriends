// Publication of model sheets. Pixels inside every frame are from the native
// renderer, at the requested physical size. No browser or resizing is used.
const {createCanvas} = require('@napi-rs/canvas')
const {execFileSync} = require('child_process')
const fs=require('fs')
const specs=require('../project/models.cjs')
const labels=['大肥鱼  DeepSeek','白龙  GPT','星猫  Gemini','大小姐  Claude']
const weights=['#93cbff','#e0d0ff','#f6a1db','#ffb087']
const out=process.argv[2]||'output/QA'
fs.mkdirSync(out,{recursive:true})
function frames(s,dark,samples){
 const w=4*(s+Math.floor(s/5)),h=s+Math.floor(s/4)
 const data=execFileSync(process.env.FLF_PROOF||'build/proof',[s,+dark,...samples.flat()].map(String),{maxBuffer:64<<20})
 if(data.length!==4*w*h*samples.length)throw Error('Bad image count')
 for(let j=0;j<data.length;j+=4){const b=data[j];data[j]=data[j+2];data[j+2]=b;data[j+3]=255}
 return {data,w,h}
}
function copy(g,{data,w,h},index,x,y){
 const id=g.createImageData(w,h);id.data.set(data.subarray(4*w*h*index,4*w*h*(index+1)))
 g.putImageData(id,x,y)
}
function layout(w,h,dark){
 const c=createCanvas(w,h),g=c.getContext('2d'),fg=dark?'#f5f4fe':'#282b3c',sub=dark?'#aab7d2':'#566078',tone=dark?'#ffd394':'#864838'
 g.fillStyle=dark?'#202335':'#f7f5ef';g.fillRect(0,0,w,h)
 function text(a,x,y,size,color=fg,weight=500,align='left'){
  g.fillStyle=color;g.textBaseline='middle';g.textAlign=align
  g.font=weight+' '+size+'px "Noto Sans CJK SC","Microsoft YaHei",sans-serif'
  g.fillText(a,x,y)
 }
 function line(x,y,len){
  g.fillStyle=dark?'#424960':'#d9d4c9';g.fillRect(x,y,len,1)
 }
 function save(n){fs.writeFileSync(out+'/'+n+'.png',c.toBuffer('image/png'))}
 return {c,g,fg,sub,tone,text,line,save}
}
{
 const s=320,{g,fg,sub,tone,text,line,save}=layout(1792,1120,true)
 const row=frames(s,1,[[0,0],[1,0]])
 text('四小只',60,65,44,fg,800);text('2.3    /    站姿对照',222,69,27,tone,700)
 text('同尺度   ·   鞋底对齐   ·   角色高度 320 px',1730,69,23,sub,500,'right')
 line(60,122,1672)
 const left=202,cell=row.w/4
 for(let j=0;j<4;j++)text(labels[j],left+(j+.5)*cell,173,28,weights[j],700,'center')
 for(let i=0;i<2;i++){
  const y=192+i*406
  copy(g,row,i,left,y)
  text(i?'分层站姿':'原图正面',60,y+204,27,fg,700)
  text(i?'2.3 渲染':'三视图',60,y+242,22,sub)
  line(60,y+386,1672)
 }
 text('裙下占比',60,1027,24,tone,700)
 specs.forEach(({marks:[a,b,c,d,e,f]},j)=>{
  text(((f-e)/(f-a)*100).toFixed(1)+'%',left+(j+.5)*cell,1026,27,fg,700,'center')
 })
 text('按原图标记估算，正中裙摆下缘至鞋底的距离（含鞋）除以人物最高点至鞋底的高度。仅用于自然站姿。',60,1080,20,sub)
 save('四小只-2.3同尺度站姿对照')
}
const poses=[[1,0],[18,3.067],[18,2.593],[17,1.865],[17,4.119],[17,5.168]]
for(const dark of [true,false]){
 const big=frames(320,dark,poses),small=frames(118,dark,poses)
 const {g,fg,sub,tone,text,line,save}=layout(1872,160+big.h*6+72,dark)
 text('四小只   /   2.3',52,54,36,fg,800)
 text('动作检查    ·    '+(dark?'深色':'浅色')+'背景',1820,56,27,tone,700,'right')
 text('每组按大肥鱼、白龙、星猫、大小姐排列。时间为单支舞的动作采样点。',52,107,22,sub)
 text('放大查看   /   320 px',1820,107,22,sub,500,'right')
 for(let j=0;j<poses.length;j++){
  const y=151+j*big.h
  copy(g,big,j,294,y)
  line(52,y,1768)
  text('0'+(j+1),52,y+167,24,tone,700)
  text(['自然站立','侧抬最高点','交叉换脚','起跳侧身','收腿落地','举麦踢腿'][j],52,y+214,32,fg,700)
  text(j?(poses[j][0]===17?'舞 1   /   ':'舞 2   /   ')+poses[j][1].toFixed(3)+' s':'站姿对照',52,y+263,22,sub)
 }
 line(52,2552,1768)
 text('隐藏名牌与舞蹈特效，保留动作道具。各角色使用相同动作时刻，已消除连播中的出场时差。',52,2593,22,sub)
 save('放大320px-'+(dark?'深色':'浅色'))
 const page=layout(766,104+small.h*6+32,dark)
 page.text('四小只   /   2.3',26,36,23,page.fg,800)
 page.text('标准大小   ·   118 px   /   100% 缩放',738,37,17,page.tone,600,'right')
 page.text('请按图片原始尺寸查看。角色顺序与放大图一致。',26,74,15,page.sub)
 for(let j=0;j<poses.length;j++){
  const y=100+j*small.h
  copy(page.g,small,j,173,y)
  page.line(26,y,711)
  page.text(['自然站立','侧抬最高点','交叉换脚','起跳侧身','收腿落地','举麦踢腿'][j],26,y+76,20,page.fg,700)
  page.text(j?poses[j][1].toFixed(3)+' s':'站姿对照',26,y+104,15,page.sub)
 }
 page.save('标准118px-'+(dark?'深色':'浅色'))
}
