// Stage accessories. Hands, shoes and sleeves come from the painted atlases.
module.exports = pen => {
 pen('DKARAOKE',180,40,(g,p,c,gr)=>{
  p('M4 18 L138 11 L139 29 L4 23Z',gr('#fff2ca','#de9463'),'#673444',2.2)
  p('M120 11Q126 19 120 29L145 33 L145 6Z',gr('#ffe395','#ac5c36'),'#6b3d39')
  c(157,20,18,'#57333a');c(157,20,15,gr('#ffecbb','#7c4152'));p('M151 4Q143 21 151 36',null,'#ffdb85',4)
  c(161,12,4,'#fff1c7',2.5)
 })
 pen('DSTEP',146,36,(g,p,c)=>{
  p('M6 12 Q35 36 140 14 Q112 31 75 29 Q19 28 6 12Z','#ffeedbba')
  p('M20 6 Q52 23 117 6 Q68 25 20 6Z','#fffddbce')
 })
 pen('DSOUND',58,71,(g,p,c,gr)=>{
  p('M20 52V13L49 3Q53 4 52 17L30 25V54C30 68 7 72 5 60Q3 47 20 47Z',gr('#ffeca8','#fa87a6'),'#fff1d6',3)
 })
}
