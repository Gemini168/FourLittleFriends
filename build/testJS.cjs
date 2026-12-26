// Local JavaScript unit test. Fake DOM for the template and real bitmap decoding with Node Canvas.
const {createCanvas,Image:ImageQ}=require('@napi-rs/canvas')
const fs=require('fs'),vm=require('vm'), assert=require('assert')
const data=fs.readFileSync('output/四小只-2.4.1试玩.html','utf8').split('<script>')[1].split('</script>')[0]
let handlers={},plate=createCanvas(1280,720),elements={}
class Img extends ImageQ {decode(){return this.complete?Promise.resolve():new Promise((r,e)=>{this.onload=r;this.onerror=e})}}
function elt(id){if(!elements[id])elements[id]={style:{},children:[],remove(){},setAttribute(k,v){this[k]=v},getBoundingClientRect(){return{top:580}}};return elements[id]}
const canvas=elt('stage');canvas.getContext=()=>plate.getContext('2d');canvas.setPointerCapture=()=>{}
const env={console,document:{getElementById:elt,addEventListener:(n,f)=>handlers[n]=f},addEventListener:(n,f)=>handlers[n]=f,Image:Img,devicePixelRatio:1,innerWidth:1280,innerHeight:720,requestAnimationFrame(fn){},window:{}}
vm.createContext(env); const run=src=>vm.runInContext(src,env);run(data)
;(async()=>{
 for(let i=0;i<50&&!env.window.ok;i++)await new Promise(r=>setTimeout(r,50))
 assert.equal(env.window.ok,1);console.log('loaded',run('sprites.length'),run('[W,H,S,ground]'))
 for(let i=1;i<=20;i++){
 run('chooseAction('+i+')')
 assert.equal(run('scene'),i)
 run('for(let j=0;j<150;j++)stepFrame(1/30);render(.001)')
 if([7,8,9,10,17,18,19,20].includes(i))fs.writeFileSync('build/js'+i+'.png',plate.toBuffer('image/png'))
 console.log(i,run('[scene,boxes.length,bubbleId,now]'))
 }
 run('fit();render(0);pause(true);pause(false);')
 const [x,y,x2]=run('[pos[0],ground-S/2,pos[1]]')
 const event=(x,y,type)=>({pointerId:12,clientX:x,clientY:y,button:0,type})
 canvas.onpointerdown(event(x,y,'pointerdown'));canvas.onpointermove(event(x2,y,'pointermove'));canvas.onpointerup(event(x2,y,'pointerup'))
 assert.equal(run('scene'),4)
 run('render(1/30)');console.log('dragged into high-five')
 env.innerWidth=390;env.innerHeight=844;handlers.resize();console.log('portrait',run('[W,H,S,pos]'))
 run('fit();startGame(7,0,1);autoPlay=0;for(let j=0;j<1150;j++)stepFrame(1/60);render(0)')
 assert.equal(run('scene'),0)
 run('setList(2)');assert.equal(run('keys.join()'),'17,18,19,20,21,22')
 run('chooseAction(20);render(11.721)');assert.equal(run('scene'),0)
 run('chooseAction(22);render(4.75);pause(true)')
 const take=run('performanceNo')
 handlers.resize()
 assert(run('scene===20&&paused&&repeatLove&&!danceAll&&t===4.75'))
 assert.equal(run('performanceNo'),take)
 run('t=11.717');handlers.keydown({key:'ArrowRight',code:'ArrowRight',preventDefault(){}})
 assert(run('paused&&repeatLove&&scene===20&&t>=0&&t<.009'))
 assert.notEqual(run('performanceNo'),take)
 run('chooseAction(22)');assert(run('paused&&!repeatLove&&scene===20'))
 run('chooseAction(22);chooseAction(20)');assert(run('scene===20&&!repeatLove&&!danceAll&&!paused'))
 run('chooseAction(22);chooseAction(21);for(let j=0;j<1200;j++)stepFrame(1/120);render(.001)');assert.equal(run('scene'),18)
 assert(run('danceAll&&!repeatLove&&selected(21)&&!selected(20)'))
 run('for(let j=0;j<1800;j++)stepFrame(1/120);render(.001)');assert.equal(run('scene'),19)
 run('for(let j=0;j<1200;j++)stepFrame(1/120);render(.001)');assert(run('scene===20&&t<.2&&danceAll'))
 run('render(2)');assert(run('scene===20&&danceAll&&!repeatLove'))
 run('render(12)');assert(run('scene===0&&!danceAll'))
 run('setList(false)');assert.equal(run('keys[0]'),7)
 run('setList(true)');assert.equal(run('keys[7]'),16)
 console.log('JS interaction tests passed')
})().catch(e=>{console.error(e);process.exitCode=1})
