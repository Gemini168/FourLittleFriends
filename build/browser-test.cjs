const {chromium}=require('playwright'),assert=require('node:assert/strict')
const {pathToFileURL}=require('node:url'),path=require('node:path')
async function run(executablePath){
 let browser=await chromium.launch({executablePath,headless:true,args:['--mute-audio','--disable-background-networking']})
 try{
  console.log(executablePath,browser.version())
  const ctx=await browser.newContext({offline:true,viewport:{width:1360,height:820}})
  const pg=await ctx.newPage(),errors=[]
  pg.on('pageerror',e=>{console.log('page exception',e);errors.push(String(e))})
  const url=pathToFileURL(path.resolve(__dirname,'../output/四小只-2.4.1试玩.html')).href
  await pg.goto(url);await pg.waitForFunction(()=>window.ok===1,{},{timeout:12000})
  const info=await pg.evaluate(()=>{
   let collect=[]
   for(let [d,at] of [[17,2.02],[17,3.7],[17,4.69],[17,5.27],[18,1.08],[19,0],[19,.73],[19,2.21],[19,3.95]]){
    chooseAction(d);t=at;pause(true);render(0)
    let seen=new Set()
    for(let y=ground-S;y<=ground;y+=4)for(let x=0;x<W;x+=4){let who=hit(x,y);if(who>=0&&who<4)seen.add(who)}
    collect.push([d,t,[...seen].sort(),boxes.length])
   }
   chooseAction(19);pause(true);render(0)
   return collect
  })
  console.log(JSON.stringify(info))
  assert.deepEqual(info.map(s=>s[2].length),[4,4,4,4,4,1,2,3,4])
  assert.deepEqual(await pg.locator('#games button').evaluateAll(bs=>bs.map(b=>Number(b.dataset.mode))),[17,18,19,20,21,22])
  await pg.keyboard.press('ArrowRight')
  assert.equal(await pg.evaluate(()=>t),1/120)
  await pg.keyboard.press('Space')
  await pg.waitForFunction(()=>t>.11)
  if(await pg.locator('#music').isVisible()){
  await pg.locator('#music').click()
  await pg.waitForFunction(()=>track&&output.state==='running'&&output.currentTime-epoch>.1,{},{timeout:4500})
  let stats=await pg.evaluate(async()=>{
   let readings=[]
   for(let count=0;count<30;count++){
    await new Promise(resolve=>requestAnimationFrame(resolve))
    if(count%6===5)readings.push([+t.toFixed(4),+(output.currentTime-epoch).toFixed(4)])
   }
   return readings
  })
  console.log('Clock and audio readings (s):',JSON.stringify(stats))
  await pg.locator('[data-mode="22"]').click()
  await pg.waitForFunction(()=>scene===20&&repeatLove&&track&&track.buffer===decoded[3],{},{timeout:8000})
  const replay=await pg.evaluate(()=>{
   const prior=track,take=performanceNo
   t=11.718;render(1/120)
   return [track!==prior,track?.buffer===decoded[3],performanceNo!==take,scene,!!repeatLove,t<.009]
  })
  assert.deepEqual(replay,[true,true,true,20,true,true])
  console.log('PASS | song 4 uses a fresh playback source each loop')
  }
  await pg.evaluate(()=>setMusic(false))
  await pg.locator('[data-mode="20"]').click()
  assert(await pg.evaluate(()=>scene===20&&!repeatLove&&!danceAll))
  await pg.locator('[data-mode="22"]').click()
  const saved=await pg.evaluate(()=>{pause(true);t=4.75;render(0);return performanceNo})
  assert.equal(await pg.locator('[data-mode="22"]').getAttribute('aria-pressed'),'true')
  await pg.screenshot({path:__dirname+'/../output/browser-wide.png'})
  await pg.setViewportSize({width:390,height:844})
  await pg.waitForFunction(()=>W===390)
  assert.deepEqual(await pg.evaluate(()=>[scene,t,paused,!!repeatLove,performanceNo]),[20,4.75,true,true,saved])
  assert(await pg.locator('#games button').evaluateAll(bs=>bs.every(b=>b.scrollWidth<=b.clientWidth+1)))
  await pg.screenshot({path:__dirname+'/../output/browser-small.png'})
  await pg.locator('[data-mode="22"]').click()
  assert(await pg.evaluate(()=>scene===20&&!repeatLove&&paused&&t===4.75))
  await pg.locator('[data-mode="21"]').click()
  const status=await pg.evaluate(()=>{
   const seq=[scene]
   for(const dt of [7.83,14.55,12.5,11.72]){render(dt);seq.push(scene)}
   return seq
  })
  assert.deepEqual(status,[17,18,19,20,0]);assert.equal(errors.length,0)
  console.log('PASS | isolated offline tab, hit masks, ArrowRight, Space, music, viewport change and transitions')
 }finally{await browser.close()}
}
(async()=>{for(let binary of [process.env.ProgramFiles+'/Google/Chrome/Application/chrome.exe',process.env['ProgramFiles(x86)']+'/Microsoft/Edge/Application/msedge.exe'])await run(binary)})().catch(e=>{console.error(e);process.exitCode=1})
