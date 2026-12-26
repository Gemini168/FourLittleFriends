const fs=require('fs'),sharp=require('sharp'),dir=__dirname
const js=fs.readFileSync(dir+'/engine.h','utf8')
 .replace('#include "shows.h"',()=>fs.readFileSync(dir+'/shows.h','utf8'))
 .replace('#include "choreo.h"',()=>fs.readFileSync(dir+'/choreo.h','utf8'))
 .replace(/#include "(steps|sleeves|entrance|tumble|fan)\.h"/g,(_,name)=>fs.readFileSync(dir+'/'+name+'.h','utf8'))
 .replace('#include "../build/roll.h"',()=>fs.readFileSync(dir+'/../build/roll.h','utf8'))
 .replace('#include "../build/keys.h"',()=>'const motions='+fs.readFileSync(dir+'/../build/cues.json','utf8')+';function param(sheet,i,d){return motions[sheet][i][d]}function lastKey(s){return motions[s].length-1}')
 .replace('#include "../build/model.h"',()=>'const modelArt='+fs.readFileSync(dir+'/../build/model.json','utf8')+';function texInfo(s,c){return modelArt[0][s][c]}function shape(s,c){return modelArt[1][s][c]}')
 .replace('static void fanFeet(int i);','')
 .replace(/static (?:double|int|void) (\w+)\(([^)]*)\)/g,(_,name,args)=>'function '+name+'('+args.replace(/double |int |void/g,'')+')')
 .replace(/static (double|int) ([^;]+);/g,(_,type,defs)=>'let '+defs.split(',').map(v=>v.includes('[')?v.split('[')[0]+'=Array('+v.split('[')[1].split(']')[0]+').fill(0)':v.includes('=')?v:v+'=0').join(',')+';')
 .replace('(int)v','Math.trunc(v)').replace(/\b(double|int) /g,'let ')
const bank=JSON.parse(fs.readFileSync(dir+'/../build/pack.json'))
let defs=Object.entries(bank.ids).map(([k,v])=>k+'='+v).join(',')
let engine='const '+defs+';\n'+js
new Function(engine)
sharp(dir+'/assets/night.png').webp({quality:91}).toBuffer().then(b=>{
 bank.wall='data:image/webp;base64,'+b.toString('base64')
 if(fs.readFileSync(dir+'/../build/music.h','utf8').includes('HAVE_TRACKS 1')){
  bank.tracks=[1,2,3,4].map(i=>'data:audio/wav;base64,'+fs.readFileSync(dir+'/../build/music'+i+'.wav').toString('base64'))
 }
 let html=fs.readFileSync(dir+'/preview.html','utf8').replace('/*ENGINE*/',()=>engine).replace('/*BANK*/',()=>JSON.stringify(bank))
 fs.writeFileSync(dir+'/../output/四小只-2.4.1试玩.html',html)
})
