// Small animated stage props in local coordinates. Alpha is premultiplied by pack.cjs.
module.exports=function stage(pen){
 const ink='#48496c'
 for(const [k,col,lo] of [['NOTE','#fc7c9a','#e13b76'],['NOTEB','#80eff5','#388ad2'],['NOTEC','#fff192','#ffac4f']]){
  pen(k,60,68,(g,p,c,gf)=>{
   p('M13 49V14L52 3V48C50 59 31 61 31 51C31 45 39 40 45 42V20L20 27V55C18 66 2 67 2 58C2 52 8 48 13 49Z',gf(col,lo),'#fffbef',4)
  })
 }
 pen('SOAP',100,100,(g,p,c)=>{
  let f=g.createRadialGradient(46,51,3,50,50,48)
  for(let [t,v] of [[0,'#f1fcff09'],[.6,'#bce7ff26'],[.82,'#6cdcff72'],[.93,'#fca7e0cc'],[1,'#fff2fb']])f.addColorStop(t,v)
  c(50,50,47,f);p('M9 52 C10 31 19 20 32 15 M36 87Q66 97 81 71',null,'#adfff3',5)
  p('M22 26Q30 16 47 15M68 78Q72 76 77 69',null,'white',6)
  c(21,39,3.7,'white');c(79,33,3.1,'#fff6ac');c(34,78,4,'#ffc9ed')
 })
 pen('DROP',12,41,(g,p)=>p('M3 38L9 3',null,'#a0dfff',5))
 pen('RIPPLE',94,24,(g,p)=>p('M4 12C4 0 90 0 90 12C90 24 4 24 4 12Z',null,'#9cd7ff',3.6))
 pen('CLOUD',132,69,(g,p,c,gf)=>{
  p('M25 63 C-2 62 -6 29 23 24 C25 4 50 -2 68 14 C84 -2 113 12 108 27 C134 26 136 63 109 63Z',gf('#fffcfe','#b6c8ec'),'#879cc8',3)
  c(54,37,3,ink,4);c(78,37,3,ink,4);p('M61 41 Q65 47 71 41',null,ink,2.3)
  c(44,44,6,'#ffaea2',3);c(88,44,6,'#ffaea2',3)
 })
 pen('RAINBOW',420,184,(g,p,c)=>{
  let colors=['#ff708c','#ff9c5b','#fff289','#78e5bb','#70dfff','#b4a0ff']
  for(let j=0;j<6;j++){
   g.beginPath();g.ellipse(210,169,184-11*j,151-11*j,0,Math.PI,Math.PI*2);g.strokeStyle=colors[j];g.lineWidth=13;g.stroke()
  }
  for(let x of [52,368]){c(x,159,25,'#fdfdff',23);c(x-24,166,22,'#fdfdff',13);c(x+23,166,21,'#fdfdff',13)}
 })
 pen('CUPCAKE',88,98,(g,p,c,gf)=>{
  p('M14 56L22 93H67L75 56Z',gf('#fff0a4','#f18e62'),'#8a545b',3)
  p('M29 62L32 87M44 63L44 87M59 64L56 87',null,'#ffefb2',5)
  p('M17 61C-2 61 1 40 16 39C10 30 20 19 32 21Q46 3 55 20C65 17 78 25 74 40C89 44 87 64 70 61Q60 69 48 60Q32 70 17 61Z',gf('#fffcf0','#ffadbd'),'#b46171',3)
  c(45,13,10,'#ee3860');c(43,9,3,'white');for(let i=0;i<5;i++)c(18+13*i,47+(i%2)*5,3,i%2?'#77bce7':'#e89726')
 })
 pen('STEAM',20,46,(g,p)=>p('M8 42 C26 29 -5 20 12 4',null,'#fff9ed',5))
 pen('OKAY',60,60,(g,p,c,gf)=>{
  c(30,30,28,'#fff');c(30,30,25,gf('#83e5cf','#31a688'));p('M16 31L26 41L44 21',null,'white',6)
 })
 pen('KEY',48,40,(g,p,c,gf)=>{
  p('M6 6H42L46 35H2Z',gf('#fff','#b7b8ed'),'#5e6291',3)
  p('M7 4H41V28H7Z','#f7fbff','#626287',2)
  p('M17 17L21 21L29 11',null,'#7f7dcc',3)
 })
 pen('COMET',220,65,(g,p,c)=>{
  let f=g.createLinearGradient(2,0,195,0);f.addColorStop(0,'#8ca4ff00');f.addColorStop(.62,'#b7dfff88');f.addColorStop(1,'#fff799')
  p('M0 32L189 18V47Z',f)
  p('M186 4L194 22L216 25L201 39L205 60L186 49L167 60L171 39L155 25L177 22Z','#ffed8d','#fff',3)
  c(184,30,6,'#fffada')
 })
 pen('PLANE',112,76,(g,p,c,gf)=>{
  p('M5 7L107 23L35 71L32 44Z',gf('#fffefa','#b1e1ff'),'#555c8b',3)
  p('M32 44L107 23L47 53L35 71Z','#8cb9eb','#585b92',2)
  p('M107 23L47 53L24 32Z','#f0fbff','#555c8b',2.5)
  p('M46 37L64 33',null,'#ff9f83',4)
 })
 pen('MAGICRING',110,110,(g,p,c)=>{
  g.translate(55,55);g.strokeStyle='#ffee92';g.lineWidth=3.5
  for(let r of [39,50]){g.beginPath();g.arc(0,0,r,0,6.284);g.stroke()}
  for(let i=0;i<5;i++){p('M0 -41L24 33L-39 -12L39 -12L-24 33Z',null,'#ffef9688',1);c(0,-49,4,'#ffffff');g.rotate(1.256637)}
 })
}
