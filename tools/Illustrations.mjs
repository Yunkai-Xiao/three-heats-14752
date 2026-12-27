// Original cut-paper workshop illustrations. No fonts, bitmaps, external URLs or dependencies.
import {writeFileSync, mkdirSync} from 'node:fs'
import {fileURLToPath} from 'node:url'
const out=fileURLToPath(new URL('../prints/',import.meta.url))
mkdirSync(out,{recursive:true})
let seed=310915
const dice=n=>{seed=1664525*seed+1013904223>>>0;return Math.floor(n*seed/2**32)}
const times=(n,f)=>Array.from({length:n},(_,i)=>f(i)).join('')
const ink='#201b24',dark='#161b25',cream='#ffebbc',gold='#f2b75b',rust='#ae4e32'
const el=(name,a,b='')=>'<'+name+' '+Object.entries(a).map(([k,v])=>k+'="'+v+'"').join(' ')+'>'+b+'</'+name+'>'
const edge=(fill,stroke,width)=>({fill,...(stroke?{stroke,'stroke-width':width}:{})})
const path=(d,f,s,w=1)=>el('path',{d,...edge(f,s,w)})
const line=(d,s,w=1)=>path(d,'none',s,w)
const rect=(x,y,width,height,f,r=0,s,w=1)=>{
 if(typeof f!=='string'||typeof r!=='number')throw Error('Unexpected paint or radius')
 return el('rect',{x,y,width,height,rx:r,...edge(f,s,w)})
}
const circle=(cx,cy,r,f,s,w=1)=>el('circle',{cx,cy,r,...edge(f,s,w)})
const oval=(cx,cy,rx,ry,f,s,w=1)=>el('ellipse',{cx,cy,rx,ry,...edge(f,s,w)})
const group=(t,v,alpha=1)=>el('g',{transform:t,opacity:alpha},v)
const at=(x,y,v,k=1,r=0,alpha=1)=>group('translate('+x+' '+y+') rotate('+r+') scale('+k+')',v,alpha)
const star=(x,y,k,col=cream)=>at(x,y,path('M0 -10 L2 -2 7 0 2 2 0 10 -2 2 -7 0 -2 -2Z',col),k)
const mesh=(x,y,sw,sh,n,color,opacity=0.2)=>group('',times(n,()=>rect(x+dice(sw),y+dice(sh),1+dice(4),1+dice(2),color)),opacity)
const bolt=(x,y,r=4)=>circle(x,y+1,r+1,ink)+circle(x,y,r,'#ab774d')+circle(x-1,y-1,r*.61,'#efc78a')+line('M'+(x-r*.64)+' '+(y+1)+'l'+(r*1.3)+' -2',ink,r*.24)
const gradient=(id,colors,radial=false)=>el(radial?'radialGradient':'linearGradient',radial?{id}:{id,x1:'0%',x2:'0%',y1:'0%',y2:'100%'},colors.map((v,i)=>el('stop',{offset:i/(colors.length-1),'stop-color':v.split('/')[0],'stop-opacity':v.split('/')[1]||1})).join(''))
const svg=(name,w,h,v,defs='',scale=1)=>writeFileSync(out+name+'.svg','<svg xmlns="http://www.w3.org/2000/svg" width="'+w*scale+'" height="'+h*scale+'" viewBox="0 0 '+w+' '+h+'" stroke-linejoin="round" stroke-linecap="round"><defs>'+defs+'</defs>'+v+'</svg>\n')
const clip=(id,p)=>'<clipPath id="'+id+'">'+p+'</clipPath>'
const under=(id,p)=>'<g clip-path="url(#'+id+')">'+p+'</g>'

function nugget(x,y,k,blue=false,r=0) {
 const [hi,lo,shade,core,edgeLight]=blue?['#d7f2df','#86b4ad','#3b697a','#244059','#e1f7cf']:['#716168','#423743','#261e31','#181625','#ffa65a']
 return at(x,y,
  path('M-16 -4 -6 -15 9 -12 18 1 9 12 -6 13 -17 7Z',lo,ink,2)+
  path('M-15 -4 -6 -14 8 -11 2 -5Z',hi)+
  path('M2 -5 8 -11 17 1 8 10Z',shade)+
  path('M-15 -4 -3 3 2 -5 8 10 -6 12 -15 6Z',core)+
  line('M-12 -7 -6 -14 4 -12M-15 5 -7 10',edgeLight,1.8),k,r)
}
function coal() {
 let body=oval(2,42,61,7,'#301b28')
 body+=at(12,-8,
  path('M-8 -5 -7 -61 -13 -65 -12 -83 11 -83 12 -65 6 -61 7 0Z','#b56b3e',ink,4)+
  rect(-7,-78,14,10,'#321d25',3,ink,1)+line('M-3 -56 -3 -7','#fac379',3)+
  path('M-12 -14 -12 -35 11 -35 11 -14 34 -5 25 34 -24 34 -36 -5Z','#777888',ink,3)+
  path('M-28 -4 -8 -12 -5 -32 5 -32 8 -12 24 -4 18 17 -23 19Z','#393245')+
  line('M-12 -24 10 -24',ink,3),39/40,51)
 body+=path('M-58 8Q-43 1 -35 -20L-34 -9Q-23 -17 -12 -42L-9 -24Q6 -27 9 -41Q16 -26 15 -12Q30 -14 31 -25Q42 10 34 21L-41 33Z','#f24e27')
 body+=path('M-48 0L-25 -12 -27 -4 -8 -26 2 -11 12 -20 22 3 34 -2 30 20 -31 28Z','#ffc153')
 body+=nugget(-24,-4,.83,false,34)+nugget(0,-5,1.08,false,-13)+nugget(23,7,.98)+nugget(-47,20,.8)+nugget(-14,20,1.18,false,20)+nugget(13,28,.76)
 body+=path('M-65 25Q-30 32 39 18L46 25Q2 43 -55 38Z','#9fa9b2',ink,3)+line('M-55 29 Q-30 34 36 21','#fff1cb',1.8)
 return body+star(-46,-24,.72)+star(-4,-48,.7)+star(57,9,.8)+nugget(-72,39,.36,false,12)
}
function cart() {
 let rocks=nugget(-24,-16,1.18,true,7)+nugget(1,-22,1.37,true,-19)+nugget(26,-12,1.25,true,28)+nugget(-42,-7,.8,true)+nugget(-4,-6,1,true)
 let v=line('M-75 44H71M-55 49H34','#e3c488',2.2)
 for(let x of [-27,28])v+=circle(x,32,13,'#546779',ink,3)+circle(x,32,7,'#233241',ink,2)+bolt(x,32,3)
 v+=path('M-52 -7 53 -7 41 27 -41 27Z','#b96a3b',ink,3)+
 path('M-52 -6 -21 -6 -17 27 -42 27Z','#663c35')+
 line('M-49 5H49 M-45 14H45','#764034',2)+line('M-18 8H44M-10 17H42','#e69e52',2)+rocks+
 path('M-58 -11H59L56 -2H-55Z','#adc3bc',ink,2.5)+
 path('M-58 -11H-18V-2H-55Z','#546675')+line('M-15 -9H53','#edf2dc',2)+
 line('M-22 -1 -18 27 M39 -1 35 27 M-40 25 H42',ink,5)+
 line('M-21 1 -17 22 M40 1 36 22 M-39 24H42','#68787a',2)+
 bolt(-18,22,2.7)+bolt(36,22,2.7)+star(-19,-39,.77)+star(42,-32,.5)+star(56,18,.72)
 return v
}
function hammer() {
 let v=oval(0,43,65,6,'#482033')
 v+=path('M-53 0H59Q56 14 29 18L24 31 38 36 39 43 -38 43 -38 35 -23 29 -26 15 -45 12Z','#9b9a9e',ink,3)
 v+=path('M-46 8 H53Q46 14 24 15 L14 28 29 36H-30L-15 26 -19 13Z','#494253')+
 path('M-6 9 H33 L13 14 5 27 12 32 -5 32 -11 22Z','#302738')+
 rect(-54,-4,94,10,'#f2c176',1,ink,2)+rect(-30,-9,62,6,'#ffe789',2,'#db5529',2)+
 line('M-34 39H36 M-49 -2H17','#f7d899',2)
 v+=at(-13,-29,
  rect(-9,-5,90,10,'#c67239',4,ink,3)+rect(43,-6,38,12,'#713533',3,ink,2)+
  times(6,i=>line('M'+(46+6*i)+' -4l4 8','#e89349',2))+
  path('M-18 -23 H16 L16 -11 10 -7 V12 H16 V24 H-18 V11 L-13 7 V-9 L-18 -12Z','#9bb9be',ink,3)+
  rect(-16,-19,29,6,'#e7ebd2')+path('M-13 -10H10V10H-13Z','#485975')+
  rect(-16,14,29,7,'#feb45c')+line('M-12 17H12','#fff5ad',2)+bolt(1,0,4),.92,-15)
 return v+line('M-34 -17L-56 -31M-32 -12L-58 -16M5 -13L16 -25M14 -11L38 -19M35 0L54 -7',cream,2.6)+star(-59,-34,.5)+star(53,-11,1)+star(-59,8,.72)
}
function bucket() {
 const handle=line('M-43 -16Q-34 -62 11 -43 Q44 -38 42 -10',ink,5)+line('M-43 -16Q-34 -62 11 -43 Q44 -38 42 -10','#d4ba8f',2)
 let v=handle+path('M-41 -16 L-31 35Q0 46 32 35L42 -17Z','#c07c48',ink,3)
 v+=path('M-40 -14L-30 34Q-16 40 -8 39L-11 -10Z','#754437')+path('M5 -12L30 -10 21 37 4 39Z','#e6a659')
 v+=line('M-22 -11L-17 36 M-1 -6L0 37M22 -9L16 36','#80472f',2)
 for(let j=0;j<2;j++)v+=at(0,j*25,path('M-40 -9Q0 2 40 -9L39 -1Q0 10 -38 -1Z','#8da6a0',ink,2)+bolt(24,-2,3),1-j*.1)
 v+=oval(0,-17,43,11,'#94dcdd',ink,3)+oval(0,-18,35,7,'#24567b')
 v+=path('M-34 -17Q-10 -28 -5 -40 Q13 -12 25 -23Q46 -39 64 -12 Q45 -20 46 -2 Q37 20 25 -4 Q21 -14 10 -10 Q-10 0 -34 -17Z','#56c7dc',ink,2)+
 path('M-18 -15Q0 -22 -4 -30 Q12 -10 30 -21 Q46 -33 58 -15 Q42 -23 30 -16 Q5 1 -18 -15Z','#bdf5ec')+line('M-16 -14Q0 -9 14 -15',cream,2)
 return v+star(18,-35,.9)+star(-53,22,.53)+at(53,12,path('M0 -14Q-15 7 0 8Q12 6 0 -14Z','#8bd8e6',ink,2),.75,24)
}
const art=[coal,cart,hammer,bucket]
const dyes=[
 ['#a33b29','#e4652c','#462131','#ffbe6c'],
 ['#34666a','#588e89','#1b3547','#94d3bd'],
 ['#a36826','#db9340','#663037','#ffd574'],
 ['#295977','#499cb4','#1b2a4c','#91d5f4']
]
for(let i=0;i<4;++i){
 const [trim,sky,low,hi]=dyes[i]
 const defs=gradient("canvas",['#ffedbf','#ecd39e','#f7dfaa'])+gradient("sun",[low,sky])+clip("field",rect(10,40,156,103,ink,4))
 let v=rect(1,2,174,219,ink,13)+rect(3,2,170,215,"url(#canvas)",11,ink,1.5)
 v+=rect(7,6,162,207,'none',8,trim,1.7)+rect(10,9,156,200,'none',6,trim,.75)
 // Crown and framing rule, kept clear for native game text.
 v+=path('M14 40V27L27 12H149L162 27V40Z',trim,ink,1.4)+line('M16 37H160',hi,1)
 v+=rect(11,40,154,104,'url(#sun)',2,ink,2)
 let panel=at(88,113,times(27,j=>group('rotate('+(j*360/27)+')',path('M0 0L-6 -150H8Z',hi),.13)))
 panel+=circle(88,98,44,'none',hi,1.2)+circle(88,98,48,'none',hi,.5)
 panel+=path('M0 105L24 89 34 100 60 83 75 99 135 81 182 106V145H0Z',low)
 panel+=path('M0 112L23 109 80 125 99 103 120 114 181 98V145H0Z',ink)
 panel+=mesh(12,41,151,98,147,hi,.18)
 panel+=at(88,i===0?101:93,art[i](),i===0?.9:.94,i===3?-8:0)
 panel+=line('M14 44H162V140H14Z',hi,.8)
 v+=under("field",panel)
 v+=line('M22 173H154',trim,1)+line('M70 174H106',hi,.8)
 v+=path('M10 178H166V201L159 209H17L10 201Z',low)
 v+=rect(10,178,156,2,trim)
 v+=rect(8,7,26,26,ink,5)+rect(10,9,22,22,trim,3,hi,.9)
 v+=rect(142,7,26,26,ink,5)+rect(144,9,22,22,low,3,hi,.9)
 v+=mesh(13,145,143,28,84,'#76492e',.09)
 v+=times(2,k=>group(k?'translate(176 0) scale(-1 1)':'',path('M4 204V216H18L13 211H9V207Z',trim)))
 svg(['Coal','Ore','Hammer','Water'][i],176,222,v,defs,2)
}
function wheel(x,y,r,col,dots=12) {
 const spokes=times(dots,j=>group('rotate('+(360/dots*j)+')',rect(-6,-51,12,12,col,2)))
 return at(x,y,spokes+circle(0,0,43,'none',col,10)+
   times(6,i=>group('rotate('+(i*60)+')',path('M-5 -39H5L7 -8H-7Z',col)))+
   circle(0,0,18,col)+circle(0,0,9,'#121923'),r/51)
}
function flame() {
 return path('M-81 32C-116 -6 -73 -32 -82 -63Q-47 -37 -55 -12C-28 -27 -36 -67 -17 -90Q-14 -67 -6 -66Q12 -78 14 -129Q53 -94 44 -48Q67 -53 64 -83Q97 -26 64 -5Q83 -8 85 -36Q104 7 77 35Z','#c54729')+
 path('M-79 32Q-88 11 -70 -19Q-63 4 -40 0Q-58 -16 -27 -58Q-32 -38 -14 -29Q-2 -65 24 -91Q22 -70 34 -55Q45 -37 26 -17Q59 -27 66 -47Q80 -17 53 9Q70 5 78 -5Q81 26 65 37Z','#fc8b2f')+
 path('M-66 34Q-70 19 -62 4L-41 13Q-45 -2 -36 -19Q-27 -9 -15 -9Q-1 -26 18 -56Q31 -39 14 -5Q28 -11 40 -21Q41 -1 31 14Q52 9 60 2Q73 22 52 37Z','#ffd360')+
 path('M-37 32Q-26 25 -26 13Q-18 19 -11 14Q2 5 4 -16Q17 -2 11 20L30 9 25 25 48 17 44 35Z','#fff4b5')
}
function world(){
 const defs=gradient("sky",['#182c45','#3e637a','#d38260','#ebb56a'])+
 gradient("cast",['#39303a','#252433','#1b1b26'])+
 gradient("plank",['#48343a','#302935','#483238','#3d3032'])+
 gradient('glow',['#ffbd47/.88','#ff8b3b/.3','#ff652a/0'],true)+
 gradient('hot',['#481f21','#983121','#ea5b25','#fec15f'])+
 gradient('shade',['#10101a/0','#120d17/.18','#140e16/.62'],true)+
 clip('hearth',path('M-113 216V174A113 104 0 0 1 113 174V226Z',ink))
 let sky=rect(0,0,1280,318,'url(#sky)')
 sky+=circle(995,136,58,'#ffce81')+times(78,()=>circle(dice(1280),dice(135),.5+dice(2)*.6,'#e0dbb0'))
 for(let i=0;i<46;i++){
  const x=dice(1300),y=62+dice(127)
  sky+=at(x,y,path('M-62 0Q-52 -7 -37 -6Q-30 -12 -15 -8Q11 -29 31 -5Q48 -6 54 -2H85L32 0Z',i<33?'#52697b':'#ffd28e'),.26+dice(130)/100,0,.56)
 }
 for(let i=0;i<3;i++){
  const points=times(43,j=>'L'+(j*33)+' '+(125+i*35+dice(56)))
  sky+=path('M0 295'+points+'V302H0Z',['#6f6572','#474e62','#2c354b'][i])
 }
 sky+=rect(0,226,1280,80,'#534558')+times(100,()=>rect(dice(1280),228+dice(53),dice(38)+2,1,'#ba7964'))
 for(let i=0;i<36;i++){
  let x=i*37,h=dice(47)+34
  sky+=rect(x,278-h,43,h,'#292838')+path('M'+x+' '+(279-h)+'v-6l25 -15v14h16v7Z','#292838')
  for(let k=0;k<6;k++)if(dice(4))sky+=rect(x+6+(k%3)*10,287-h+Math.floor(k/3)*14,6,9,['#956044','#e98849','#ffd27b'][dice(3)])
  if(i%5===2)sky+=rect(x+8,195-dice(90),12,90,'#393546')
 }
 const crane=path('M-7 0L-1 -117 8 -117 16 0H4V-38H0L-1 0Z','#1e2334')+
  line('M-20 -80H92L-5 -96L-24 -84L-20 -80M-15 -89L-1 -118L70 -85','#1e2334',5)+
  line('M65 -79v31h6v-30M2 -106L92 -81M-2 -76L-31 -7','#1e2334',1.6)+
  rect(61,-49,14,12,'#352837')+rect(-13,-87,19,19,'#272333')
 sky+=at(884,239,crane)+at(329,232,crane,.78)
 for(let x of [56,227,400,829,1000,1171]){
  sky+=rect(x,0,13,307,'#221e29')+rect(x+10,2,4,304,'#73524a')
 }
 sky+=rect(0,162,1280,9,'#302431')+rect(0,264,1280,30,'#211a26')+rect(0,265,1280,2,'#bf6940')
 sky+=group('',rect(0,0,1280,290,'url(#shade)'),.84)
 let v=sky
 for(let side=0;side<2;++side){
  let u=path('M0 0H530L410 66H0Z','#161920')+rect(0,0,56,320,ink)+rect(385,0,33,289,'#312b34')
  u+=line('M44 4L198 166 M265 -2L399 126 M407 69L521 -9',ink,22)+line('M51 5L196 154 M267 -5L403 128','#683e35',3)
  u+=line('M128 12Q274 160 417 51 M200 5Q315 133 439 8',ink,4)
  u+=line('M15 18V203Q15 228 51 227H129V278','#110f1d',16)+line('M13 18V203Q15 228 51 227H129V278','#865439',8)
  for(let col of [378,430]){
   u+=times(14,j=>oval(col,34+j*13,j%2?3.1:5,10,'none',ink,3))
   u+=at(col,219,path('M-9 0H7L8 14Q-13 33 5 38L15 24C17 49 -23 47 -14 21Z','#452e2c',ink,4))
  }
  u+=wheel(41,270,86,'#1b1922',15)+wheel(128,276,51,'#28212c')
  u+=rect(0,278,472,46,'#31242d')+rect(0,285,475,5,'#966142')+times(18,i=>rect(i*27,291,3,17,'#614139'))
  v+=group(side?'translate(1280 0) scale(-1 1)':'',u)
 }
 let stove=path('M-133 -7H133L168 272H-165Z','#473442',ink,6)
 for(let j=0;j<8;j++){
  stove+=times(5,i=>rect(-132+52*i,j*32+1,50,29,['#583336','#733e36','#5f3736','#703d37'][dice(4)],3,ink,2))
 }
 stove+=rect(-164,7,328,54,'#443443',5,ink,5)+rect(-164,48,328,8,'#b66f46',1,ink,2)
 for(let mirror of [false,true]){
  let u=rect(-171,11,22,260,'#292532',3,ink,3)+rect(-157,11,4,278,'#a26245')
  u+=line('M-174 27V93H-209V146Q-207 175 -185 171H-161',ink,27)+line('M-174 27V93H-209V146Q-207 175 -185 171H-161','#884f3c',17)+
     line('M-179 27V88H-213V143Q-212 165 -187 165H-158','#e38648',3)
  u+=rect(-228,110,37,9,'#81553f',3,ink,2)+rect(-171,70,25,20,'#9b5839',3,ink,2)+bolt(-158,79,5)
  u+=wheel(-209,62,42,'#29212d')
  u+=wheel(-209,64,29,'#985435',9)+circle(-209,64,9,'#b46d4b',ink,4)+bolt(-209,64)
  stove+=group(mirror?'scale(-1 1)':'',u)
 }
 stove+=path('M-150 232V174A150 141 0 0 1 150 174V232Z','#31212b',ink,7)
 for(let j=0;j<15;++j){
  stove+=at(0,173,path('M-12 -105L-14 -140H14L12 -105Z',['#92543c','#af673d','#83503e'][j%3],ink,2)+line('M-9 -109L-5 -110H8','#f2a54b',3),1,-84+j*12)
 }
 for(let x of [-140,115])for(let y of [161,191])stove+=rect(x,y,26,30,'#a45c38',2,ink,2)
 stove+=path('M-113 224V174A113 104 0 0 1 113 174V224Z','url(#hot)',ink,5)
 stove+=under('hearth',times(5,j=>at(j%2?-34:-6,80+j*26,times(6,i=>rect(-124+i*52,0,50,24,'none',2,'#62292b',1.7)),1,0,.5)))
 stove+=oval(0,192,256,204,'url(#glow)')
 stove+=at(0,203,flame(),1)
 stove+=rect(-124,214,248,25,'#3c2026',5,ink,3)
 stove+=times(15,i=>nugget(-101+14*i,213+dice(7),.59+dice(38)*.01,false,dice(59)-24))
 stove+=rect(-149,225,298,40,'#241a24',5,ink,4)+rect(-142,226,285,6,'#ab5e3d')
 stove+=times(11,i=>rect(-106+20*i,238,11,18,'#d8542f',3,'#60332b',2))
 stove+=rect(-191,258,382,30,'#3c3035',3,ink,5)+line('M-188 261H188','#db8b48',3)
 for(let x of [-173,-134,134,173])stove+=bolt(x,272,5)
 v+=at(640,10,stove)
 v+=at(409,236,hammer(),.84,3)+at(898,240,cart(),.84,-1)
 v+=rect(0,295,1280,425,'#160f18')
 for(let j=0;j<6;j++){
  const y=302+j*76
  v+=rect(0,y,1280,73,'url(#plank)')+line('M0 '+y+'H1280','#785244',2)
  for(let i=0;i<69;i++)v+=at(dice(1280),y+2+dice(67),path('M0 0Q31 -2 66 1L28 1Z',dice(2)?'#291f28':'#875948'),.3+dice(200)*.01,0,.35)
  for(let x of [15,1265])v+=bolt(x,y+24,3.5)
 }
 v+=rect(0,290,1280,20,'#1a1620',0,ink,3)+rect(0,293,1280,4,'#cf8052')+rect(0,305,1280,2,'#634246')
 for(let i=0;i<41;i++)v+=bolt(10+i*32,300,2)
 v+=rect(0,0,1280,720,'url(#shade)')+mesh(0,0,1275,720,1820,'#ffb371',.052)
 svg('Workshop',1280,720,v,defs)
}
world()
// A coal sprite. Eyes and mallet have separate poses so the hit can line up with a draw.
function keeper(struck){
 let v=oval(0,56,60,9,'#1b1621')
 for(let k of [-1,1]){
  v+=at(k*25,50,rect(-15,-7,29,14,'#914635',7,ink,3)+line('M-11 4H11','#f5a44b',2))
 }
 v+=path('M-36 -10Q-61 3 -47 42Q-5 56 45 42Q49 2 30 -19Z','#202434',ink,4)
 v+=path('M-29 -11L-29 13 -39 38Q0 50 35 36L23 12 23 -12Z','#ac5034',ink,3)+path('M-21 9H16L27 38H-27Z','#d36a35',ink,2)+rect(-14,24,30,10,'#67342b',3,ink,2)+bolt(-17,12,3)+bolt(13,12,3)
 v+=at(1,struck?7:0,
 path('M-34 -52L-21 -69 -20 -54 1 -68 10 -50 38 -60 35 -38Q61 17 -3 19Q-58 18 -47 -22L-55 -43Z','#1b202b','#130f1b',4)+
 path('M-45 -11Q-2 12 42 -15L39 0Q25 22 -3 18Q-42 16 -45 -11Z','#111623')+
 path('M-51 -28Q-38 -67 -2 -62Q37 -59 43 -33L47 -24H-49Z','#c36733',ink,4)+
 path('M-40 -38Q-23 -66 9 -56Q-13 -50 -14 -35Z','#fca747')+
 rect(-55,-39,103,13,'#ed9942',6,ink,3)+path('M-54 -37H38L14 -33H-53Z','#ffdb7c')+
 rect(-12,-60,17,25,'#844230',4,ink,2)+circle(-4,-48,12,gold,ink,3)+circle(-4,-48,7,cream)+
 rect(-48,-18,92,9,'#904331',3,ink,3)+
 times(2,j=>at(-22+40*j,-9,circle(0,0,19,'#cf783e',ink,3)+circle(0,0,15,'#405663',ink,2)+path('M-12 6Q-5 -15 8 -10L-3 12Z','#607983')+(struck?line('M-7 3L0 -2 6 3',cream,2.8):oval(2,0,3.5,8,'#ffea9c'))+circle(-7,-8,2.5,'#ffdeb4')))+
 line('M-9 11Q-2 17 4 10','#fbac63',2.6),1,struck?3:-4)
 v+=at(51,16,rect(-5,-51,11,76,'#af632e',4,ink,2.6)+rect(-24,-60,47,22,'#63717e',4,ink,3)+rect(-20,-57,37,5,'#adcdc0',2)+rect(-13,-62,18,25,'#454053',3,ink,2)+bolt(-5,-49),1,struck?81:23)
 v+=at(45,20,oval(0,0,17,14,'#312836',ink,3)+oval(-7,-8,9,6,'#463b43',ink,2)+line('M3 -8Q7 -3 7 4M9 -7Q13 -3 13 3','#78605a',2))
 v+=at(-41,22,oval(0,0,13,16,'#342837',ink,3)+rect(-14,-10,26,5,'#ca7337',2,ink,1))
 return v
}
for(let i=0;i<2;i++)svg('Keeper'+i,202,150,at(68,79,keeper(i)), '',2)
svg('Fire',224,180,at(112,137,flame()),'',2)
let icons=''
for(let i=0;i<4;i++)icons+=at(80+i*160,66,art[i](),.9)
icons+=at(80,186,path('M-48 2L-16 -20 48 -20 48 0 16 20 -48 20Z','#8796aa',ink,4)+path('M-47 2L15 2 46 -19H-15Z','#eeebc7')+path('M16 3L45 -15V-1L16 17Z','#426177')+star(-29,-10,1.1))
icons+=at(240,189,nugget(-17,-2,2,true,0)+nugget(19,13,1.46,true,4))
icons+=at(400,200,flame(),.52)
icons+=at(560,186,path('M-20 -36H20L42 0 20 36H-20L-42 0Z','#ae4632',ink,4)+line('M-3 -36L13 -13 -11 -2 7 8 -4 36','#fbd588',8))
svg('Marks',640,248,icons,'',2)
