// Portable score. Edit the named files below.
module.exports=(function(files){
  const cache=new Map();
  function load(name){
    if(cache.has(name))return cache.get(name).exports;
    const mod={exports:{}};
    cache.set(name,mod);
    try{files[name].call(mod.exports,mod,mod.exports,load)}
    catch(e){cache.delete(name);throw e}
    return mod.exports;
  }
  return load("score.cjs");
})({
["score.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// THE WEIGHT OF WATER. One conductor beat = one second. 30 frame clock.
// A rising fifth, a half step and a fall. The open water changes the third.
const arco=__scoreFile("../../composer/bowedlab/index.cjs");
const piano=__scoreFile("../../composer/pianolab/index.cjs");
const pressure=__scoreFile("pressure.cjs");
module.exports=function score(h){
 const s={title:'The Weight of Water',brief:'A ship, a birthday flame, an ocean. A four-note call goes from warning to flight and back again.',seed:812551,bpm:60,lead:0,end:44.64,tail:.36,target:-16,ceiling:-1.85,fade:.347,
  sections:['Storm','Through glass','In the eyes','Candle','Open water','Giants','Dust','Tokyo','Last stride'].map((a,i)=>[i*5,a]),
  room:{room:2.17,damping:.395,predelay:.023},
  stage:{height:12.4,width:22.6,rear:16.5,spread:1.04,ambience:-2.3,early:1,late:1.18,distance:.43,capture:{spacing:.131,breadth:1.11,focus:.59,bloom:1.12,scatter:.92,warmth:1.04}},
  dynamics:{threshold:1.04,ratio:1.67,attack:.019,release:.153,crest:11.2,recovery:.081,limit:5.72,lookahead:.004},
  tracks:{}};
 const T=s.tracks;
 function ch(id,instrument,gain,seat,send,params,eq,width=1){
    T[id]={instrument,gain,seat,send,events:[],params,fx:{eq,width}};
 }
 for(const [id,section,players,seat,gain,width,lowCut] of [
  ['first','violins',12,[-3.65,5.72,1.34],.24,.72,155],
  ['second','violins',10,[-1.48,6.75,1.35],-.93,.65,125],
  ['alto','violas',8,[.48,5.38,1.39],-.52,.67,99],
  ['cello','cellos',8,[3.17,5.38,1.05],.27,.64,63],
  ['bass','basses',5,[4.27,8.2,1.22],-2.37,.53,38]
 ]) ch(id,arco,gain,seat,-2.36,{section,players,width,expression:[],grain:.58,cohesion:.58,brightness:.467,vibrato:.507},{lowCut,mid:-1.54,midHz:id==='first'?2990:413,air:1,airHz:5880},1.19);
 ch('horn','brass',-1.42,[-1.98,7.63,1.54],-2.31,{voice:'horn',players:4,width:.63,air:.54,brightness:.443},{lowCut:79,mid:-1.89,midHz:1510},1.21);
 ch('bones','brass',-2.3,[1.45,8.53,1.58],-2.74,{voice:'trombone',players:3,width:.56,air:.56,brightness:.49},{lowCut:53,mid:-1.64,midHz:694},1.16);
 ch('keys',piano,3.8,[-.39,3.27,1.3],-3.1,{pedal:[],action:.48,felt:.63,width:1.42,sympathy:1.2},{lowCut:65,air:1.82,airHz:4890,mid:-1.54,midHz:863},1.33);
 ch('floor',pressure,-.87,undefined,null,{voice:'floor'},{lowCut:24,mid:-1.15,midHz:120});
 ch('hide',pressure,1.12,undefined,-8.81,{voice:'hide'},{lowCut:38,mid:-2.63,midHz:228,air:2.21,airHz:4270},1.12);
 ch('air',pressure,-3.11,undefined,-5.51,{voice:'air'},{lowCut:197,mid:-2.28,midHz:3230},1.21);
 ch('halo',pressure,-3.8,undefined,-5.38,{voice:'halo'},{lowCut:121,mid:-1.53,midHz:420},1.29);
 ch('snap',pressure,-.5,undefined,-6.49,{voice:'snap'},{lowCut:138,mid:-2.54,midHz:2898},1.16);
 const note=(id,t,p,d,v,o={})=>T[id].events.push([t,p,d,v,o]);
 const line=(id,rows)=>rows.forEach(x=>note(id,...x));
 const lower=(...seq)=>line('floor',seq);
 const skins=(...seq)=>{for(const [t,v,p='D2',d=.87,where=0] of seq)note('hide',t,p,d,v,{where})};
 const wind=(t,d,v,rise=false)=>note('air',t,60,d,v,{rise});
 const halo=(t,chord,d,v,attack)=>chord.split(' ').forEach(p=>note('halo',t,p,d,v,{attack}));
 const keys=(...seq)=>{for(const [t,n,d,v,roll=.022] of seq){const a=n.split(' ');a.forEach((p,i)=>note('keys',t+i*roll,p,d-i*roll,v*(1-.092*(a.length-i-1))))}};
 const tap=(t,v,where=0,d=.15)=>note('snap',t,'A3',d,v,{where});
 const str=['first','second','alto','cello','bass'];
 function chord(t,a,d,v,o={},ids=str){
   a.split(' ').forEach((p,i)=>{if(p!=='-')note(ids[i],t,p,d,v*[1,.928,.91,.97,.94][i],o)});
 }
 function run(id,t,pitches,d,v=.75,group=3){
   const ps=pitches.split(' ');
   ps.forEach((p,i)=>{if(p!=='-')note(id,t+d*i,p,d*(i%group?.765:.925),v*(i%group===0?1:i%group===group-1?.765:.62),{art:i%group===0?'marcato':'spiccato',attack:.019})});
 }
 const hit={art:'marcato',attack:.026},bloom={attack:.12,swell:2,ending:-1.84},away={attack:.21,swell:2.84,ending:-7.9};
 // 00:00. A brass call sinks beneath the spray. The first crest hits frame 85.
 const splash=85/30;
 line('horn',[[0,'D3',.884,.86,{...hit,to:.61}],[.927,'A3',.646,.69,{swell:.08}],[1.584,'Bb3',.78,.78,{swell:.106}],[2.377,'F3',.408,.84],
  [splash,'D4',1.31,.84,{...hit,to:.57}],[4.177,'C#4',.632,.52,{to:.37}]]);
 line('bones',[[0,'D2',1.23,.9,{...hit,to:.57}],[1.59,'G2',.658,.7],[2.31,'A2',.421,.79],[splash,'Bb2',1.24,.92,{...hit,to:.56}],[4.182,'A2',.58,.65,{to:.29}]]);
 chord(0,'E5 A4 D4 - D2',1.532,.63,{attack:.085,swell:1.79,ending:-2});
 chord(1.575,'F5 Bb4 D4 - G1',.739,.665,bloom);
 chord(2.338,'E5 C#5 G4 - A1',.44,.78,{attack:.059,swell:1.28});
 run('cello',0,'D2 D3 A2 D2 F3 E3 D3 A2 G2 D3 Bb2 A2 E3 A2',.2,.86,4);
 chord(splash,'F5 A4 D4 F3 Bb1',1.288,.88,{...hit,ending:-2.32});
 chord(4.151,'E5 G4 C#4 E3 A1',.641,.64,away);
 lower([0,'D1',1.581,.94],[1.57,'G1',.741,.76],[2.33,'A1',.47,.73],[splash,'Bb1',1.45,.95],[4.18,'A1',.65,.48]);
 skins([0,.98,'C2',1.44],[.042,.53,'G2',.84,-.35],[.585,.44,'D3',.54,.48],[.79,.65],[1.39,.34,'A2'],[1.585,.8,'G2'],[1.982,.53,'A2',.61,-.3],[2.323,.64],[2.567,.63,'F2'],[2.737,.36,'A2',.4,.48],[splash,.96,'C2',1.63],[2.875,.68,'G2',1.13,-.41],[3.629,.36,'D3',.53,.61]);
 wind(.007,1.35,.8);wind(1.317,1.517,.82,true);wind(splash,1.94,.97);wind(4.425,.574,.43,true);
 halo(0,'D3 A3 E4',2.637,.51,.061);halo(splash,'Bb2 F3 A3 D4',1.95,.47,.045);
 // 05:00. Wheels. The dark carriage slides across the field.
 const step=5/24;
 run('cello',5,'D3 A2 D3 F3 E3 A2 D3 F3 G3 A2 E3 A2 Bb2 F3 D3 G2 D3 F3 A2 E3 G3 C#3 A2 -',step,.83);
 run('alto',5,'F4 - A3 D4 - F4 E4 - A3 G4 - - D4 F4 A3 Bb3 - G3 C#4 E4 A3 - - -',step,.683);
 run('bass',5,'D2 - - D2 - A1 D2 - - E2 - - Bb1 - - G1 - - A1 - - - - -',step,.8);
 line('first',[[5,'A4',1.16,.52,{attack:.09,swell:2.1}],[6.241,'G4',.598,.51],[6.875,'E4',.379,.42],
  [7.3,'F4',.783,.555,bloom],[8.112,'A4',.579,.644],[8.722,'C#5',.557,.62],[9.326,'E5',.468,.52,away]]);
 line('second',[[5.62,'D4',1.015,.44,bloom],[6.667,'A3',.519,.424],[7.3,'D4',1.378,.56,bloom],[8.748,'E4',.891,.46,away]]);
 lower([5,'D1',1.05,.78],[6.252,'D1',.73,.69],[6.89,'E1',.37,.5],[7.295,'Bb1',.765,.69],[8.107,'G1',.612,.645],[8.745,'A1',.991,.61]);
 for(let i=0;i<22;i++){
   const t=5+i*step;
   tap(t,(i%3===0?.81:.38)*(i===9||i===10?.35:1),i%2?.43:-.42);
   if([0,3,6,9,12,15,18,19,21].includes(i))skins([t,i===0?.84:i%2?.47:.629,i%2?'A2':'D2',.514]);
 }
 wind(6.472,.815,.58,true);wind(7.294,.915,.52);wind(9.18,.797,.395,true);
 keys([7.302,'Bb2 F3 A3 D4',1.323,.54],[8.74,'A2 E3 G3 C#4',.795,.49]);
 // 10:00. The same call in the portrait, close enough to hear the key return.
 T.keys.params.pedal=[[9.991,.88],[12.271,.85],[12.55,.06],[12.67,.88],[14.68,.78],[14.837,.04],[15,.86],[16.8,.89],[16.982,.27],[17.165,.9],[18.602,.79],[19.171,.01],[35,.8],[37.18,.66],[37.453,.08],[37.63,.88],[39.64,.01]];
 keys([10.023,'D2 A2 D3 A3 D4',2.08,.56,.026],[10.913,'A4',1.16,.43],[11.663,'Bb4',.573,.392],[12.546,'C3 G3 D4 F4',1.92,.49],
      [13.84,'E4',.58,.353],[14.413,'G4',.376,.301],
      [15.006,'Bb2 F3 A3 D4 F4',1.672,.475,.031],[15.786,'A4',.786,.412],[16.365,'D5',.401,.314],
      [16.99,'G2 D3 A3 B3 D4',1.47,.512,.033],[17.214,'B4',1.4,.471],[17.835,'F#4',.723,.384],[18.396,'A4',.528,.36]);
 line('cello',[[10.33,'D3',2.053,.365,away],[12.566,'C3',2.129,.389,away],[15.152,'Bb2',1.663,.349,away],[17.035,'G2',1.92,.441,away]]);
 line('alto',[[10.59,'A3',1.868,.272,away],[12.67,'G3',1.185,.318,bloom],[13.894,'C4',.824,.34,away],[15.106,'F4',1.718,.346,away],[17.104,'D4',1.905,.383,away]]);
 line('second',[[11.665,'F4',1.946,.362,{attack:.47,ending:-4,swell:1.7}],[13.63,'E4',1.12,.311,away],[15.153,'D4',1.741,.431,away],[17.176,'B4',1.641,.418,away]]);
 line('first',[[15.023,'A4',1.225,.392,away],[16.29,'D5',.659,.35],[17.005,'F#5',1.64,.378,{attack:.31,swell:3.72,ending:-9}]]);
 halo(10.361,'D3 A3 E4',3.976,.181,.614);halo(15.008,'F4 A4 D5',1.96,.21,.313);halo(17,'G3 D4 F#4 B4',2.025,.291,.294);
 wind(16.179,.825,.202,true);wind(19.413,.587,.756,true);
 // 20:00. The same opening fifth takes a whole tone up, over G. The horizon.
 line('horn',[[20,'D4',1.117,.86,{...hit,to:.66}],[21.141,'A4',.718,.724,{swell:.082}],[21.877,'B4',.554,.785],[22.457,'F#4',1.196,.774,{swell:.058,to:.673}],[23.687,'E4',.478,.669],[24.187,'C#4',.53,.73,{to:.83}]]);
 line('bones',[[20,'G2',2.399,.902,{...hit,swell:.062,to:.58}],[22.471,'F#2',1.169,.757],[23.702,'A2',.76,.682,{to:.82}]]);
 chord(20,'B4 G4 D4 G2 G1',1.139,.895,{...hit,swell:1.04});
 chord(21.148,'D5 A4 D4 B2 G1',.709,.754,bloom);
 chord(21.865,'G5 B4 G4 D3 G1',.571,.834,{attack:.054,slide:.058});
 chord(22.456,'F#5 A4 D4 D3 F#1',1.154,.823,{attack:.052,swell:1.21});
 chord(23.645,'E5 A4 D4 E3 A1',.503,.756);
 chord(24.172,'C#5 G4 E4 A2 A1',.613,.803,{attack:.049,swell:1.45});
 keys([20.01,'G1 D2 G2 D3 G3 B3 D4 A4',1.856,.708,.012],[22.461,'F#2 A2 D3 F#3 A3 D4',1.078,.644],[23.659,'A2 E3 A3 D4 E4',.48,.5]);
 lower([20,'G1',2.39,.885],[22.45,'F#1',1.21,.813],[23.683,'A1',1.038,.745]);
 halo(20,'G2 G3 B3 D4 A4',2.712,.582,.058);halo(22.445,'D3 A3 F#4',1.514,.475,.14);halo(23.635,'A3 E4 D5',1.054,.39,.188);
 wind(20,2.52,.98);wind(21.94,.511,.4,true);wind(23.92,1.08,.635,true);
 skins([20,.978,'D2',1.61],[20.038,.744,'A2',1.215,-.422],[20.599,.396,'D3',.64,.52],[21.139,.61,'G2',.788],[21.732,.384,'D3',.469,-.455],[21.883,.62,'G2'],[22.443,.83,'D2',1.116],[22.502,.498,'A2',.68,.56],[23.119,.33,'F3',.62,-.484],[23.672,.719,'A2'],[24.151,.438,'A2'],[24.378,.56,'E2'],[24.576,.622,'G2'],[24.812,.341,'D3',.416,.522]);
 // 25:00. Four feet. Time between the low strokes contracts by one frame, then two.
 const march=[25,25.7333,26.4333,27.1,27.7333,28.3333,28.9,29.4667,30];
 for(let i=0;i<8;i++){
   const t=march[i],d=march[i+1]-t,weight=[1,.85,.888,.79,.964,.79,.844,.9][i];
   const chordLow=['D2','D2','D2','D2','Bb1','Bb1','A1','A1'][i];
   const chordHigh=['D3','A2','F3','E3','F3','D3','C#3','E3'][i];
   skins([t,weight,i%2?'D2':'C2',d*1.71],[t+.026,.557,'A2',.73,i%2?-.522:.46],[t+.688*d,.345+(i/45),i%2?'D3':'F3',.41,i%2?.492:-.558]);
   lower([t,i<4?'D1':chordLow,d*.987,.797*weight]);
   note('bass',t,chordLow,d*.827,weight*.878,hit);
   note('cello',t,chordHigh,d*.593,weight*.902,hit);
   note('cello',t+d*.665,chordLow.replace("1","2"),d*.27,.54+.036*i,{art:'spiccato'});
   if(i>2)tap(t+d*.48,.627,i%2?.427:-.51);
 }
 line('bones',[[25,'D2',1.014,.931,{...hit,to:.628}],[26.436,'D2',.316,.828,hit],[27.113,'D2',.377,.811,hit],[27.742,'Bb2',.866,.856,hit],[28.909,'A2',.851,.73,{to:.86}]]);
 line('horn',[[25,'A3',.638,.795,hit],[25.758,'D4',.636,.781],[26.448,'F4',1.144,.772,{swell:.073}],[27.738,'D4',.554,.667],[28.334,'F4',.508,.654],[28.917,'E4',.492,.703],[29.481,'G4',.421,.756]]);
 chord(25,'A4 F4 D4',1.37,.708,hit);
 chord(26.442,'C5 A4 E4',1.191,.738,{attack:.063,swell:1.142});
 chord(27.744,'D5 Bb4 F4',1.127,.762,{attack:.058,swell:1.94});
 chord(28.913,'E5 A4 G4',.493,.782);
 chord(29.456,'G5 C#5 E4',.44,.819,{attack:.051});
 wind(25,1.411,.648);wind(27.491,2.509,.688,true);
 // 30:00. The dry road. Two arcs of eight sixteenths answer the brass.
 const grid=5/32;
 run('cello',30,'D3 A2 D3 F3 A2 D3 E3 F3 C3 G2 C3 E3 G2 E3 F3 G3 Bb2 F2 Bb2 D3 F2 D3 C3 A2 A2 E3 A2 C#3 E3 G3 A3 -',grid,.907,4);
 run('alto',30,'F4 D4 A3 D4 F4 A3 F4 D4 G4 C4 G3 C4 G4 C4 E4 C4 F4 Bb3 F3 Bb3 F4 Bb3 D4 F4 E4 G4 E4 C#4 E4 G4 A4 -',grid,.814,4);
 run('bass',30,'D2 D2 - A1 C2 C2 - G1 Bb1 Bb1 - F1 A1 A1 E2 -',grid*2,.896,2);
 line('first',[[30,'A5',.532,.769,hit],[30.612,'F5',.296,.73],[30.929,'E5',.296,.714],[31.25,'G5',.882,.794,bloom],[32.17,'E5',.304,.713],[32.499,'F5',.605,.846],[33.123,'D5',.298,.71],[33.443,'C5',.288,.71],[33.747,'E5',.556,.78],[34.354,'A5',.422,.832,hit]]);
 line('second',[[30,'D5',1.154,.758,hit],[31.26,'C5',1.151,.755,bloom],[32.489,'Bb4',1.12,.744,bloom],[33.737,'C#5',1.007,.759,{attack:.144,swell:1.95}]]);
 line('horn',[[30,'D4',.886,.872,hit],[30.94,'A3',.291,.755],[31.258,'G3',.552,.724],[31.879,'C4',.561,.788],[32.518,'Bb3',.875,.849,hit],[33.461,'D4',.27,.718],[33.759,'C#4',.513,.812],[34.374,'E4',.397,.798,hit]]);
 line('bones',[[30,'D2',.617,.865,hit],[31.246,'C2',.619,.81,hit],[32.491,'Bb2',.603,.812,hit],[33.734,'A2',.977,.756,{to:.89}]]);
 for(let j=0;j<4;j++){
   const t=30+j*1.25;
   lower([t,['D1','C2','Bb1','A1'][j],1.085,.84]);
   skins([t,.918,'D2',.87],[t+grid*3,.54,'G2',.575,-.347],[t+grid*4,.614,'A2',.524,.46],[t+grid*6,.641,j%2?'C2':'E2',.511]);
   for(let i=0;i<8;i++)if(j!==3||i<6)tap(t+grid*i,.398+(i%4===0?.41:i%2?.236:.03),i%2?.61:-.374,.11);
 }
 wind(30,1.212,.788);wind(33.623,1.191,.648,true);
 // 35:00. Neon. All the upper bows leave the room. A pulse out of phase with the piano.
 keys([35.009,'F#2 C#3 A3 E4 C#5',1.545,.548,.016],[36.17,'G#4',.737,.392],[36.883,'A4',.357,.366],
      [37.496,'B2 F#3 D4 A4',1.381,.478,.02],[38.452,'D5',.671,.387],[39.174,'C#5',.444,.394]);
 halo(35,'F#3 A3 E4 G#4 C#5',2.729,.622,.031);halo(37.483,'B2 F#3 A3 D4 A4',1.948,.546,.083);
 lower([35,'F#1',1.044,.866],[35.934,'C#2',.289,.493],[36.243,'F#1',.684,.683],[37.166,'E1',.315,.542],[37.497,'B1',.938,.876],[38.443,'F#1',.299,.623],[38.749,'A1',1.062,.727]);
 wind(35,1.61,.522);wind(39.185,.815,.8,true);
 for(let i=0;i<16;i++){
   const t=35+i*.3125;
   if([0,3,4,7,8,11,12,14].includes(i))skins([t,i%4?.343:.664,'F#2',.42]);
   if(i%2===1)tap(t,.596,i%4===1?.59:-.51,.157);
   if(i===2||i===6||i===10||i===14)tap(t,.815,0,.346);
 }
 chord(38.788,'E5 C#5 G4 E3 A1',1.083,.511,{attack:.57,swell:2.7,ending:2.85});
 // 40:00. Six running steps then the opening transformed. The button clears the cut.
 const foot=5/13;
 for(let i=0;i<10;i++){
   const t=40+i*foot;
   skins([t,i%2?.575:.828,i%2?'A2':'D2',.622,i%2?.225:-.221]);
   tap(t,.852,i%2?.36:-.46,.135);
   if(i<9)tap(t+foot*.54,.485,i%2?-.61:.55,.115);
 }
 run('cello',40,'D3 A2 D3 F#3 E3 A2 F#3 A2 G3 D3 B2 D3 E3 B2 G3 E3 A2 E3 G3 C#3',foot/2,.845,4);
 run('alto',40,'F#4 D4 A3 D4 A4 D4 A3 D4 B4 G4 D4 G4 B4 G4 E4 B3 E4 C#4 A3 G3',foot/2,.77,4);
 run('bass',40,'D2 A1 D2 F#1 G1 D2 E2 B1 A1 A1',foot,.852,2);
 line('horn',[[40,'D4',2*foot-.027,.865,hit],[40+foot*2,'A4',2*foot-.022,.73],[40+foot*4,'B4',2*foot-.04,.739],[40+foot*6,'F#4',2*foot-.017,.774],[40+foot*8,'E4',foot-.039,.769],[40+foot*9,'C#4',foot-.081,.77]]);
 line('bones',[[40,'D2',1.297,.858,hit],[40+foot*4,'G2',.684,.836],[40+foot*6,'E2',.636,.786],[40+foot*8,'A2',.603,.861,hit]]);
 const end=40+foot*10;
 chord(40,'A4 F#4',foot*2-.031,.808,hit);
 chord(40+foot*2,'D5 A4',foot*2-.019,.76);
 chord(40+foot*4,'G5 B4',foot*2-.025,.838,bloom);
 chord(40+foot*6,'F#5 B4',foot*2-.025,.784);
 chord(40+foot*8,'E5 A4',foot*1.804,.825,{attack:.035});
 lower([40,'D1',1.465,.837],[40+foot*4,'G1',.751,.846],[40+foot*6,'E1',.738,.759],[40+foot*8,'A1',.681,.866]);
 wind(40,1.546,.776);wind(42.623,end-42.623,.824,true);
 note('horn',end,'D4',.529,.891,{...hit,to:.58,release:.112});
 note('bones',end,'D2',.487,.919,{...hit,to:.56,release:.113});
 chord(end,'D5 A4 F#4 D3 D2',.492,.929,{...hit,ending:-4.6,release:.151});
 keys([end,'D2 A2 D3 F#3 A3 D4 A4',.615,.773,.011]);
 lower([end,'D1',.779,.987]);
 skins([end,.965,'C2',.754],[end+.019,.688,'A2',.711,-.461]);
 wind(end,.779,.881);
 for(const id of str)T[id].params.expression=[[0,-.8],[5,-.51],[9.24,-.56],[10,-4.87],[15,-4.3],[17.31,-3.3],[18.79,-7.41],[19.95,.38],[22,-.27],[24.985,-1.33],[29.859,-1.36],[34.7,-1.48],[38,-2.62],[39.96,-1.2],[end,-.68]];
 for(const [id,g] of Object.entries({horn:2.86,bones:3.445,keys:-1.64,hide:5.72,floor:4.29,air:6.37,halo:2.5,snap:8.3}))T[id].gain+=g;
 return s;
};

},

["../../composer/bowedlab/index.cjs"]: function(module, exports, __scoreFile) {
// An orchestral part is a changing field of pitched and escaping energy.
// No sample playback, measured responses, reference data or learned parameters.
'use strict';
const {check,seat,move}=__scoreFile("../../composer/bowedlab/action.cjs");
const {surface,step,limit}=__scoreFile("../../composer/bowedlab/surface.cjs");
const {field,df,dt}=__scoreFile("../../composer/bowedlab/field.cjs");
const {couple,brush,release}=__scoreFile("../../composer/bowedlab/coupling.cjs");
const {clip,smooth,stream}=__scoreFile("../../composer/strings/players.cjs");
function chairNoise(c){
  // The broad part of the bow rubbing the string and of the finger landing
  // follows the same body response as the pitched component.
  const shape=new Float64Array(Math.floor(limit/df)),wood=new Float64Array(shape.length);
  let total=0,low=0;
  const p=c.pressure;
  for(let i=1;i<shape.length;i++){
    const f=i*df,j=4*Math.round(f/step);
    const response=.5*(p[j]**2+p[j+1]**2+p[j+2]**2+p[j+3]**2);
    shape[i]=response*smooth(f/1300)*(1+5.3*smooth((f-3600)/5400));
    total+=shape[i];
    wood[i]=response/(1+(f/(649-319*c.heavy))**4);
    low+=wood[i];
  }
  for(let i=1;i<shape.length;i++){shape[i]/=total;wood[i]/=low}
  c.rosin=shape;c.wood=wood;
}
function bow(e,c,t,db,mix){
  const {dt,add,scatter,P,X}=mix;
  const {hz,volume,press,hit,turn,bite,slip,grip,hair,crossing,power,split,angle,settle,aural}=move(e,c,t,dt,db);
  brush(c,e,t,power*e.sensitivity);
  const rough=(split+.25*turn)*(.37+.91*e.grain);
  // For a few cycles, a second release can occur before the normal one.
  // That component dissolves as the bow begins to travel at speed.
  const half=rough>.013?.5*e.p+.258*e.flutter:0,ax=Math.cos(half),ay=Math.sin(half);
  const table=c.pressure,other=c.opposite,shape=e.sh,rand=e.rand;
  const facing=angle*(.89+.17*c.heavy);
  const bridge=(2170-405*c.heavy)*aural;
  const hinge=500+bridge*.27;
  const base=volume*e.sensitivity*(1-.21*split);
  const cx=Math.cos(e.p),cy=Math.sin(e.p);

  const edge=(bite-.603)*.588;
  let x=1,y=0;
  for(let h=1;h<=e.count;h++){
    const f=hz*h;
    if(f>=limit)break;
    const phase=x*cx-y*cy;
    y=y*cx+x*cy;x=phase;
    const q=h*5;
    // The breakaway and its returning pressure ripple can reinforce or
    // cancel. Bow speed and placement move this pattern through the band.
    const ridge=Math.cos(2*Math.PI*slip*h),ridge2=Math.sin(2*Math.PI*slip*h);
    const k=f/step,j=4*(k|0),a=k-(k|0);
    const lx=table[j]+a*(table[j+4]-table[j])+facing*(other[j]+a*(other[j+4]-other[j]));
    const ly=table[j+1]+a*(table[j+5]-table[j+1])+facing*(other[j+1]+a*(other[j+5]-other[j+1]));
    const rx=table[j+2]+a*(table[j+6]-table[j+2])+facing*(other[j+2]+a*(other[j+6]-other[j+2]));
    const ry=table[j+3]+a*(table[j+7]-table[j+3])+facing*(other[j+3]+a*(other[j+7]-other[j+3]));
    const attack=(1-settle)*(.27+.18*e.low)*(h>1?1:.15);
    const weight=(.414*press+.094)/(1+((f-bridge)/hinge)**2);
    const g=base*shape[q]*shape[q+2]*Math.exp(edge*shape[q+1])*(.84+weight-attack);
    const top=f/(1470+f);
    const width=clip(.048+top*.54+hit*.15+turn*.13+.12*crossing+.03*grip);
    const decay=.954-.486*width;
    const z=Math.sqrt(1-decay*decay);
    shape[q+3]=decay*shape[q+3]+z*rand();
    shape[q+4]=decay*shape[q+4]+z*rand();
    const scatterGain=.045+.332*top*top+(c.near?.033:0);
    const ripple=.193+.252*press;
    const a0=g*(1+ripple*ridge+scatterGain*shape[q+3]),b0=g*(ripple*ridge2+scatterGain*shape[q+4]);
    const ar=a0*x-b0*y,ai=a0*y+b0*x;
    add(f/df,ar*lx-ai*ly,ar*ly+ai*lx,ar*rx-ai*ry,ar*ry+ai*rx);
    const mode=e.drive[h];
    if(mode){
      const match=(f-mode.hz)/(3.4+.0035*mode.hz),scale=.343*mode.amp/(1+match*match);
      mode.dx+=scale*ar;mode.dy+=scale*ai;
    }
    if(half&&h<=18){
      const d=(f-hz*.5),ix=4*Math.round(d/step);
      const gain=rough*g*(.109+.22*top);
      const xx=gain*(x*ax+y*ay),yy=gain*(y*ax-x*ay);
      add(d/df,table[ix]*xx-table[ix+1]*yy,table[ix]*yy+table[ix+1]*xx,
        table[ix+2]*xx-table[ix+3]*yy,table[ix+2]*yy+table[ix+3]*xx);
    }
    // The random part of a slip event is tied to the corresponding partial.
    const skirt=(.011+.245*top*top+.145*hit+.136*rough+.13*crossing+.125*turn)*(.61+.73*e.grain);
    const p=g*g*.25*(lx*lx+ly*ly+rx*rx+ry*ry)*skirt*skirt;
    scatter(f/df,p,c.position,width);
  }
  const dry=(hair*(c.near?.38:.19)*(.013+.009*grip+.2*hit+.13*turn+.116*crossing+.14*rough))**2;
  const touch=(hair*(c.near?.39:.21)*(.004+.169*hit+.091*turn+.125*crossing+.12*rough))**2;
  for(let k=1;k<c.rosin.length;k++){
    const p=dry*c.rosin[k]+touch*c.wood[k];
    P[k]+=p;X[k]+=p*c.position;
  }
}
function play(events,I,options={}){
  const part=check(events,I,options),last=part.notes.at(-1);
  const duration=options.duration??(last?last.t+last.len+(last.release??.4)+.47:0);
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid bowedlab duration');
  const out=I.stereo(duration),n=out[0].length;
  if(!n||!last)return out;
  let players=Array.from({length:part.players},(_,i)=>seat(part,i,I));
  if(part.near){
    const dist=c=>1.3*c.row+Math.abs(c.position);
    players=players.sort((a,b)=>dist(a)-dist(b)).slice(0,part.leaders);
    for(const c of players)c.level*=Math.sqrt(part.players/part.leaders);
  }
  for(const c of players){surface(c,I);chairNoise(c);couple(c,part,I,dt)}
  field(out,I,part,(t,mix)=>{
    const db=part.expression(t);
    let count=0;
    for(const c of players){
      const run=c.run;
      while(c.lo<run.length&&run[c.lo].end<=t)c.lo++;
      for(let j=c.lo;j<run.length&&run[j].start<t;j++){
        const e=run[j];
        if(e.end<=t)continue;
        bow(e,c,t,db,mix);
        count++;
      }
      count+=release(c,mix,t);
    }
    return count;
  });
  // Pan the entire radiating body, including residuals and free strings.
  if(part.notes.some(e=>e.pan!==0)){
    const notes=part.notes;
    let j=0;
    for(let i=0;i<n;i++){
      const t=i/I.SR;
      while(j+1<notes.length&&notes[j+1].t<=t)j++;
      const e=notes[j],p=notes[j-1];
      const pan=p?p.pan+smooth((t-e.t)/Math.min(.021,e.len))*(e.pan-p.pan):e.pan;
      out[0][i]*=Math.sqrt(Math.max(0,1-pan));
      out[1][i]*=Math.sqrt(Math.max(0,1+pan));
    }
  }
  const edge=Math.min(Math.floor(n*.5),I.sec(.009));
  for(let i=0;i<edge;i++){
    const w=smooth(i/edge);
    for(const row of out){row[i]*=w;row[n-1-i]*=w}
  }
  return out;
}
// Return ordinary tracks so that microphone levels, sends and automation are
// editable in any score. Both tracks retain a common identity for each note.
function pair(id,track,options={}){
  if(!track||!Array.isArray(track.events)||typeof id!=='string'||!id.length)throw Error('pair needs a track id and an events array');
  let key=options.seed??761;
  if(!Number.isFinite(key))throw RangeError('Invalid pickup seed');
  for(const letter of id)key=stream(key,letter.codePointAt(0));
  const params={...track.params,ensembleSeed:key};
  const events=track.events.map(([b,p,d,v=.7,e={}])=>[b,p,d,v,{...e,seed:e.seed??stream(key,Math.round(9600*b))}]);
  const main={...track,instrument:module.exports,events,params:{...params,pickup:'main'}};
  const near={instrument:module.exports,events,params:{...params,pickup:'near',leaders:options.leaders??params.leaders},
    seat:track.seat,pan:track.pan,gain:(track.gain??0)+(options.gain??-7),send:options.send??null,
    automation:options.automation??track.automation};
  return {[id]:main,[id+'Near']:near};
}
module.exports={name:'bowedlab',check,play,pair};

},

["../../composer/bowedlab/action.cjs"]: function(module, exports, __scoreFile) {
// One movement on the podium reaches the two players at a desk together.
// Their bow travel, landing, rocking fingertip and string changes then diverge.
'use strict';
const {prepare,stream,smooth,clip,mix}=__scoreFile("../../composer/strings/players.cjs");
const tau=Math.PI*2,gauss=x=>Math.exp(-x*x);
function check(events,I,options={}){
  const {params={}}=options,seed=params.ensembleSeed??options.seed??781;
  if(I.SR!==48000||!Number.isFinite(seed))throw RangeError('bowedlab needs the 48 kHz engine and a finite seed');
  const part=prepare(events,I,{...options,seed});
  const knob=(k,def)=>{
    const x=params[k]??events[0]?.[k]??def;
    if(!Number.isFinite(x)||x<0||x>1)throw RangeError('bowedlab '+k+' must be 0 to 1');
    return x;
  };
  part.cohesion=knob('cohesion',.52);
  part.ambient=knob('ambient',.6);
  part.near=params.pickup==='near';
  if(!['main','near'].includes(params.pickup??'main'))throw RangeError('bowedlab pickup must be main or near');
  part.leaders=params.leaders??Math.min(2,part.players);
  if(!Number.isInteger(part.leaders)||part.leaders<1||part.leaders>part.players)throw RangeError('Invalid number of leading players');
  return part;
}
function seat(part,index,I){
  const {players:n,width,seed,model,cohesion}=part;
  const desk=stream(seed,523+(index>>1)),key=stream(desk,41+index);
  const d=I.noise(desk),r=I.noise(key);
  const pos=n===1?0:(index+.5+.34*d())*2/n-1;
  const row=n<3?0:((index>>1)%3)/2;
  const chair={index,key,desk,heavy:model.weight,section:part.section,
    position:width*pos,space:width,distance:part.ambient,near:part.near,row,
    latency:row*.014+.010*d()+.008*r()-.008,
    spread:(1.46-1.02*cohesion)*(n===1?.62:1),
    lean:1+.19*r(),bias:3.1*d()+3*r(),size:1+.047*r(),brightness:.08*r(),
    rate:model.rate*(n===1?.936:1)+.56*r(),phase:Math.PI*r(),vibrato:(n===1?.745+.179*model.weight:.963)+.146*r(),
    level:(1+.145*r()-.12*row)/Math.sqrt(n),slip:.122+.031*r(),bowSpan:1+.21*r(),
    noise:I.noise(stream(key,81)),run:[],lo:0};
  chart(chair,part,I);
  return chair;
}
function chart(c,part,I){
  const {model,notes}=part;
  const heavy=c.heavy;
  let stroke=0,travel=0,remaining=0;
  for(const [i,e] of notes.entries()){
    const key=stream(c.key,e.seed),r=I.noise(key),d=I.noise(stream(c.desk,e.seed));
    const prev=c.run.at(-1),next=notes[i+1],leap=Math.abs(e.delta);
    const jump=smooth((leap-2)/6);
    const speed=clip(.48+.48*e.v+.43*e.accent+.65*e.bounce+.19*r(),.42,1.6);
    // Choose between a high position and a string crossing. Plain slurs may
    // involve a bow change when the remaining length is insufficient.
    let str=3;
    const high=prev&&e.connected&&leap<7?prev.str:3;
    while(str>0&&model.open[str]>e.pitch)str--;
    if(str>0&&e.pitch-model.open[str]<4&&
        (high===str-1&&r()<.5||e.pitch===model.open[str]&&r()<.56))str--;
    const cross=prev&&prev.str!==str,low=(3-str)/3;
    const join=!!prev&&e.connected;
    const fresh=!join||e.bow!=='slur'&&(remaining<.22||jump>.42&&r()<.31||e.delta===0&&e.bow!=='slur');
    if(fresh){
      stroke^=1;
      travel=e.bounce?.31+.11*r():.069+.055*r();
      remaining=c.bowSpan*(1.87+.31*d()+.17*r())/speed;
    }
    const diff=Math.min(next?next.t-e.t:2,prev?e.t-prev.t:2,e.len);
    const loosen=(e.bounce?.013:e.accent?.017:join?.036+.012*jump:.031+.025*(1-e.v))*(1+.29*heavy);
    const skew=c.spread*(c.latency+loosen*(.27*e.jitter+.41*d()+.7*r()));
    const t=Math.max(0,e.t+clip(skew,-.35*diff,.35*diff));
    let gate=t+e.len;
    if(e.bounce)gate=t+Math.min(e.len*.7,(.097+.045*heavy)*(1+.2*r()));
    if(!e.connected&&e.art==='tenuto')gate-=Math.min(.044,e.len*.15);
    const defaultAttack=e.bounce?.03+.011*heavy:e.accent?.035:join?(fresh?.043:.025)+.021*jump+.012*cross:
      (.053+.14*(1-e.v)**1.3+.022*low);
    const attack=Math.max(.006,Math.min(e.attack??defaultAttack*(1+.27*heavy+.25*r()),(gate-t)*.82));
    const start=Math.max(0,t-(join?.49:e.bounce?.13:.21)*attack);
    const rel=e.release??(e.bounce?.107:e.accent?.13:.169+.09*(1-e.v))*(1+.37*heavy+.18*r());
    const slide=join?(e.slide??(cross?.015:.014+.023*jump+.009*r())):0;
    const distance=(gate-t)*speed/(2.22*c.bowSpan);
    const note={...e,key,str,low,open:e.pitch===model.open[str],cross:!!cross,join,fresh,
      t,start,gate,attack,rel,slide,stroke,travel,distance,turn:0,
      speed,arrival:r()*Math.PI,fallOff:.45+.45*r(),air:.91+.23*r(),
      startCents:e.entry+c.spread*(14*r()+4*d()-4-6*low),target:c.bias+c.spread*(6.2*r()+3.2*d()),
      rock:1+.13*d()+.2*r(),vDelay:e.vibratoDelay??(.088+.062*r()+.049*low),
      crest:.48+.19*d()+.13*r(),force:.08*r(),p:Math.PI*r(),prevHz:0,
      rand:I.noise(stream(key,937)),flutter:0,wave:0,wrist:0,contact:0};
    if(prev){
      if(join){
        prev.gate=Math.min(prev.gate,Math.max(prev.t+.001,start));
        prev.rel=Math.max(.028,attack*(1.05+.29*cross+.22*r()));
        prev.exit=note;
        prev.liftAt=Math.min(slide,(prev.gate-prev.t)*.5);
        // A substitution can leave an open string ringing under the new note.
        if(cross)prev.ring=(prev.open?.28:.1)*(.95+.2*r());
      }else if(prev.gate+prev.rel>start){
        prev.gate=Math.min(prev.gate,Math.max(prev.t+.0001,start-(e.bounce?.011:.021)));
        prev.rel=Math.min(prev.rel,Math.max(.025,start-prev.gate+.048+.02*heavy));
      }
    }
    if(!e.bounce&&remaining<gate-t-.16)note.turn=t+Math.max(.15,remaining+.21*r());
    remaining-=gate-t;
    if(note.turn){
      note.period=1.76*c.bowSpan/speed;
      remaining=note.period-((gate-note.turn)%note.period);
    }
    travel=(travel+distance)%1;
    c.run.push(note);
  }
  for(const e of c.run)e.end=e.gate+e.rel+(e.ring?.19:0);
}
// Sample the movement at frame centres. All motion is continuous across a
// passage except for a new strike, which coexists with its predecessor's tail.
function move(e,c,t,dt,db){
  const age=t-e.start,u=clip((t-e.t)/Math.max(.001,e.gate-e.t)),r=e.rand;
  const on=age/e.attack,late=Math.max(0,t-e.gate),off=clip(late/e.rel);
  const arch=Math.sin(Math.PI*.5*(u<e.crest?u/e.crest:(1-u)/(1-e.crest)));
  const push=e.join&&!e.fresh?.46*arch+.329+.124*Math.sin(t*5.71+c.phase):arch;
  const mark=e.accent||e.bounce,heavy=c.heavy;
  const tilt=e.swell*arch+e.ending*smooth((u-.36)/.64);
  const wave=clip((db+tilt)*.033+e.v);
  const turn=e.turn?gauss(((t-e.turn)-Math.max(0,Math.round((t-e.turn)/e.period))*e.period)/.048):0;
  const pos=e.travel+(t-e.t)*e.speed/(2.22*c.bowSpan);
  const heel=.5+.5*Math.cos(Math.PI*(pos+e.stroke));
  e.flutter=.68*e.flutter+.72*r();
  e.wrist=.94*e.wrist+.36*r();
  e.wave=.984*e.wave+.177*r();
  const grip=.23*e.flutter+.41*e.wrist+.37*e.wave;
  const catchTime=e.bounce?.034:mark?.046:.047+.017*heavy;
  const grab=gauss((age-.44*e.attack)/catchTime);
  const slipLife=clip((.031+.021*heavy+(e.fresh?.034:.006))*(1+.19*e.wave),.019,.142);
  const split=gauss((age-.29*e.attack)/slipLife)*(e.bounce?1.29:e.accent?1.13:e.fresh?.88:e.cross?.46:.19);
  const hit=grab*(e.bounce?1.22:e.accent?1:e.join?(e.fresh?.55:.29):.76);
  const press=clip(wave+.1*grip+e.force+.154*hit+.12*(heel-.5)+.105*(arch-.5)-.19*turn-.34*off);
  const vibratoDepth=e.vibrato??(e.open?.035:clip(.37+.42*wave+.12*arch));
  const vibratoRise=smooth((age-e.vDelay*(e.join?.58:1))/.303);
  const vibrato=vibratoDepth*(36-8*heavy)*(e.bounce?.1:1)*c.vibrato*e.rock*
    (vibratoRise*.91+(e.join?.19:.05))*(1+.098*e.wave+.078*arch-.38*off);
  const phase=c.phase+t*tau*c.rate+.305*Math.sin(8.3*t+c.phase)+.33*e.arrival+.087*e.wave;
  let pitch=e.pitch+(e.target+e.startCents*(1-smooth(age/(.096+.092*heavy)))+e.fall*smooth((u-.62)/.38)
    +vibrato*(Math.sin(phase)+.106*Math.sin(phase*2+.44))+1.13*e.flutter+3.35*e.wave-2.3*turn)/100;
  let crossing=0;
  if(e.exit&&e.liftAt>0){
    const dest=e.exit;
    const a=smooth((t-e.gate+e.liftAt)/(e.liftAt+.43*e.rel));
    crossing=4*a*(1-a);
    const cover=dest.cross?.012:Math.min(.23,.46/Math.abs(dest.delta||1));
    const extent=mix(cover,1,smooth((dest.slide-.042)/.076));
    pitch+=dest.delta*extent*a**1.8;
  }
  const hz=440*2**((pitch-69)/12);
  if(e.prevHz)e.p+=Math.PI*dt*(e.prevHz+hz);
  e.prevHz=hz;
  const notch=1-.26*turn-(e.exit?.18:0)*crossing;
  let env=smooth(on);
  if(e.join)env=Math.sqrt(env);
  if(e.exit)env*=Math.sqrt(1-smooth(off));
  else env*=(1-smooth(off))*Math.exp(-(e.bounce?1.83:1.16)*off);
  if(e.ring)env+=e.ring*smooth(off)*Math.exp(-13*late)*smooth((e.end-t)/.05);
  const body=(.799+.24*push+.087*grip+.056*e.wave+.094*(heel-.5)+hit*(mark?.31:.068))*notch;
  const power=e.v**1.55*10**((db+tilt)*.05)*body*c.level;
  const volume=power*env;
  const bite=clip(.6*press+.32*e.brightness+.06*e.low+c.brightness+.055*e.force+.12*hit);
  const aim=c.slip*(1.41-.674*bite+.23*Math.sin(pos*Math.PI)+.137*e.wave+.056*e.wrist);
  e.contact+=e.contact?(aim-e.contact)*.082:aim;
  const slip=e.contact*(1+.013*e.flutter);
  const hair=smooth(age/.016)*(1-smooth(off))*power*(.18+.82*e.grain)*e.air;
  // A changing elevation and a little torsion alter the projection of the
  // two faces of the bridge. The return stroke reverses this motion.
  const angle=.53*(heel-.5)+.188*Math.sin(3.05*t+c.phase)+.141*e.wave+
    .139*vibratoRise*Math.sin(phase+.29)+.062*e.wrist;
  const settle=smooth(age/(.087+.063*e.low+.035*c.heavy));
  const aural=(.63+press)*(.84+.19*push+.062*e.wave);
  return {hz,volume,press,hit,turn,bite,slip,grip,hair,crossing,power,split,angle,settle,aural};
}
module.exports={check,seat,move};

},

["../../composer/strings/players.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// A part goes to a line of players in pairs. The desk shares a sight line,
// each chair has a hand, a bow and an instrument of its own.
const sections={
  violins:{low:55,high:103,players:10,open:[55,62,69,76],weight:0,rate:5.95},
  violas: {low:48,high:88,players:8,open:[48,55,62,69],weight:.27,rate:5.72},
  cellos: {low:36,high:79,players:6,open:[36,43,50,57],weight:.66,rate:5.31},
  basses: {low:28,high:64,players:5,open:[28,33,38,43],weight:1,rate:4.89}
};
const options={
  grain:[.5,0,1],brightness:[.5,0,1],vibrato:[null,0,1],vibratoDelay:[null,0,4],
  entry:[0,-200,200],fall:[0,-200,200],swell:[0,-24,12],ending:[0,-36,12],
  attack:[null,.003,1],release:[null,.005,1],slide:[null,0,1],pan:[0,-1,1]
};
const clip=(x,l=0,h=1)=>Math.max(l,Math.min(h,x));
const smooth=x=>{x=clip(x);return x*x*(3-2*x)};
const mix=(x,y,u)=>x+(y-x)*u;
function stream(x,y){
  x^=Math.imul(y,0x9e3779b1);x=Math.imul(x^(x>>>16),0x21f0aaad);
  x=Math.imul(x^(x>>>15),0x735a2d97);
  return (x^(x>>>15))>>>0;
}
function phrase(points,time,beatAt){
  const msg='strings expression needs increasing [beat, dB] pairs, −48…+18 dB';
  if(!Array.isArray(points))throw RangeError(msg);
  const rows=points.map((p,i)=>{
    if(!Array.isArray(p)||p.length!==2||!p.every(Number.isFinite)||p[1]<-48||p[1]>18||
       i&&p[0]<=points[i-1][0])throw RangeError(msg);
    return [!beatAt&&time?time(p[0]):p[0],p[1]];
  });
  if(!rows.length)return ()=>0;
  return t=>{
    const beat=beatAt?beatAt(t):t;
    let lo=0,hi=rows.length;
    while(hi>lo+1){
      const mid=(lo+hi)>>>1;
      if(beat>=rows[mid][0])lo=mid;else hi=mid;
    }
    const a=rows[lo],b=rows[hi];
    return b?mix(a[1],b[1],smooth((beat-a[0])/(b[0]-a[0]))):a[1];
  };
}
function prepare(events,I,{params={},seed,time,beatAt}){
  const first=events[0]||{};
  const section=params.section??first.section??'violins';
  if(!Object.hasOwn(sections,section))throw RangeError('strings section must be violins, violas, cellos or basses');
  const model=sections[section],players=params.players??first.players??model.players;
  const width=params.width??first.width??.5;
  if(!Number.isInteger(players)||players<1||players>20)throw RangeError('strings needs 1–20 players');
  if(!Number.isFinite(width)||width<0||width>1)throw RangeError('strings width must be in 0…1');
  const expression=phrase(params.expression??first.expression??[],time,beatAt);
  const written=[];
  for(const [i,n] of events.entries()){
    const e={...params,...n};
    const label='strings note '+i+(n.beat==null?'':' at beat '+n.beat);
    const {t,pitch,velocity:v,seed:s=stream(seed,I.sec(e.t)),bow='auto',art='arco'}=e,len=e.len??e.dur;
    if(![t,pitch,v,s,len].every(Number.isFinite)||t<0||len<=0||v<0||v>1||pitch<model.low||pitch>model.high)
      throw RangeError(label+' needs t ≥ 0, '+section+' pitch '+model.low+'–'+model.high+', velocity 0–1, positive length and numeric seed');
    if((e.section??section)!==section||(e.players??players)!==players||(e.width??width)!==width)
      throw RangeError(label+' cannot change the seating. Use section, players and width on the track');
    if(!['auto','slur','new'].includes(bow))throw RangeError(label+' bow must be auto, slur or new');
    if(!['arco','spiccato','tenuto','marcato'].includes(art))throw RangeError(label+' art must be arco, spiccato, tenuto or marcato');
    const q={t,len,pitch,v,bow,art,seed:s};
    for(const [key,[defaultValue,l,h]] of Object.entries(options)){
      const value=e[key]??defaultValue;
      if(value!==null&&(!Number.isFinite(value)||value<l||value>h))
        throw RangeError(label+' '+key+' must be in '+l+'…'+h);
      q[key]=value;
    }
    if(v)written.push(q);
  }
  written.sort((a,b)=>a.t-b.t);
  const notes=[];
  for(const [i,e] of written.entries()){
    const p=notes.at(-1);
    if(i&&I.sec(e.t)===I.sec(written[i-1].t))throw RangeError('strings parts are monophonic. Use separate tracks for divisi');
    // A plain repeated slur can be tied across barlines without resetting
    // anyone's bow, jitter or vibrato. A new dynamic still gets its own curve.
    if(e.bow==='slur'&&p&&p.pitch===e.pitch&&p.art===e.art&&p.v===e.v&&e.art!=='spiccato'&&
       Math.abs(e.t-p.t-p.len)<1e-7&&Object.keys(options).every(key=>e[key]===p[key])){
      p.len=e.t-p.t+e.len;
    }else notes.push(e);
  }
  for(let j=0;j<notes.length;j++){
    const e=notes[j],p=notes[j-1],n=notes[j+1];
    if(n)e.len=Math.min(e.len,n.t-e.t);
    const r=I.noise(stream(seed,e.seed));
    e.bounce=e.art==='spiccato';
    e.accent=e.art==='marcato';
    e.delta=p?e.pitch-p.pitch:0;
    e.connected=!!p&&e.t-p.t-p.len<=.015000001&&!e.bounce&&!p.bounce&&e.bow!=='new'&&
      (e.bow==='slur'||(!e.accent&&e.art!=='tenuto'&&(e.delta!==0||e.slide>0)));
    e.jitter=r();e.weight=r();e.lift=r();
  }
  return {section,model,players,width,expression,notes,seed};
}
function chairFor(part,index,I){
  const {seed,model:m,width,players,expression}=part;
  const deskSeed=stream(seed,1+(index>>>1)),key=stream(deskSeed,index+101);
  const r=I.noise(key),d=I.noise(deskSeed);
  const pos=players===1?0:(index+.5)/players*2-1;
  return {
    key,deskSeed,model:m,section:part.section,expression,
    position:pos*width,width,level:1+.12*r(),delay:.31*d()+.21*r(),
    bodySeed:stream(key,2017),tuning:r()*4.7,pulse:1+.18*r(),
    vibrato:1+.21*r(),rate:m.rate+.54*r(),color:r()*.092,
    point:.117+.022*r(),response:1+.19*r(),size:1+.041*r(),phase:Math.PI*r()
  };
}
function seating(part,chair,I){
  const rows=[],m=chair.model,heavy=m.weight;
  let string=0,up=false;
  for(const [i,q] of part.notes.entries()){
    const key=stream(chair.key,q.seed),r=I.noise(key),desk=I.noise(stream(chair.deskSeed,q.seed));
    const short=q.bounce||q.accent,soft=1-q.v;
    const scatter=(short?.017:.033)*(1+.28*heavy);
    const shift=scatter*(chair.delay+.18*q.jitter+.28*desk()+.53*r());
    const gap=q.t-(part.notes[i-1]?.t??-Infinity);
    const until=(part.notes[i+1]?.t??Infinity)-q.t;
    const t=q.t+clip(shift+(q.connected?-.004:.008),q.connected?Math.max(-.035,-.3*gap):0,Math.min(until*.3,q.len*.37));
    if(gap-(part.notes[i-1]?.len??0)>.28||q.accent)up=false;
    else if(!q.connected)up=!up;
    // A stopped note can sometimes stay on the darker string below.
    const choice=r();
    const previous=string;
    string=0;
    while(string<3&&m.open[string+1]<=q.pitch)string++;
    if(string&&q.pitch-m.open[string]<3&&!(q.connected&&previous===string)&&
       (choice<-.02||q.connected&&previous===string-1&&choice<.65))string--;
    const crossing=previous!==string;
    const height=(q.pitch-m.low)/(m.high-m.low);
    const low=heavy*(1-.55*height);
    const open=q.pitch===m.open[string];
    const pressure=q.v*(q.v/.61)**.4*chair.level*(1+.088*r()+.047*q.weight)*(up?.967:1.02);
    const attack=(q.bounce?.027+.017*low:q.accent?.035+.018*low:
      (.045+.091*soft+.031*low)*(q.art==='tenuto'?.8:1))*chair.response*(1+.31*r());
    const release=(q.bounce?.123+.054*low:.14+.083*low+.027*soft)*(1+.26*r());
    const delay=.121+.085*r()+.04*low;
    const movement=(1+.23*r())*chair.vibrato;
    const slide=(.013+.013*(1-smooth((Math.abs(q.delta)-1)/4)))*(1+.31*r());
    const split=q.connected&&Math.abs(q.delta)>0&&!(q.slide>0)&&(crossing||Math.abs(q.delta)>6);
    const note={
      ...q,t,key,string,open,split,pressure,low,up,
      attack:q.attack??attack,release:q.release??release,slide:q.slide??slide,
      vibratoDelay:q.vibratoDelay??delay,movement,
      rate:chair.rate+.24*r()+.33*(height-.5),
      bias:chair.tuning+5.1*r(),aim:(q.connected?clip(q.delta*1.6,-7,7):-11)+15*r()+5*q.lift,
      color:q.brightness+chair.color+.034*r()+.075*(.5-(q.pitch-m.open[string])/12),
      point:chair.point+.006*r(),arc:r()*1.15+.21,
      stop:q.t+q.len+Math.min(.18*q.len,.014)*(r()+.15),
      bounceLength:(.093+.034*low+.014*soft)*(1+.24*r())*(up?.9:1.06)
    };
    rows.push(note);
  }
  const strokes=[];
  for(let j=0;j<rows.length;j++){
    const e=rows[j],p=rows[j-1],n=rows[j+1];
    const next=n?.t??Infinity;
    if(n?.connected)e.stop=next;
    else e.stop=Math.max(e.t+.00002,Math.min(next,e.stop));
    if(e.bounce)e.stop=Math.min(e.stop,e.t+e.bounceLength);
    e.len=e.stop-e.t;
    const depth=smooth((e.len-.18)/.46)*(.4+.41*e.v)*(.96-.28*heavy)*(e.open?.1:1);
    e.depth=(e.vibrato??depth)*e.movement;
    if(e.connected&&!e.split){
      e.before=Math.min(.68*e.slide,p.len*.42);
      e.after=Math.min(.32*e.slide,e.len*.42);
      e.dip=e.delta?.14+.24*smooth(Math.abs(e.delta)/7):0;
    }else{
      if(e.split)e.attack=Math.min(e.attack,.029+.014*e.low);
      strokes.push([]);
    }
    if(n?.split)e.release=Math.min(.039+.016*e.low,e.release);
    else if(!n?.connected)e.release=Math.min(e.release,Math.max(.019,next-e.stop+(e.bounce?.046:.016)));
    strokes.at(-1).push(e);
  }
  return strokes;
}
module.exports={prepare,chairFor,seating,clip,smooth,mix,stream};

},

["../../composer/bowedlab/surface.cjs"]: function(module, exports, __scoreFile) {
// A complex pressure response for one player's two microphone arrivals.
// The stored table is a function of frequency, constructed solely from this
// instrument's dimensions, resonance poles and angles at render time.
'use strict';
const {stream,smooth,mix}=__scoreFile("../../composer/strings/players.cjs");
const tau=Math.PI*2,step=4,limit=16000;
const lowEnvelope=[[0,0],[70,.056],[135,.17],[190,.41],[235,.63],[280,1.02],
  [335,.72],[433,1.19],[537,1.07],[690,.73],[835,.82],[1040,.83],[1375,.73],[1980,.83]];
const region={violins:[1,1],violas:[.82,.945],cellos:[.374,.79],basses:[.231,.62]};
function curve(x,points){
  let j=1;
  while(j<points.length&&x>points[j][0])j++;
  const a=points[j-1],b=points[j];
  return b?mix(a[1],b[1],smooth((x-a[0])/(b[0]-a[0]))):a[1];
}
function surface(c,I){
  const [foot,neck]=region[c.section],r=I.noise(stream(c.key,902));
  const scale=foot/c.size,top=neck*(1+.058*r());
  const poles=[];
  for(let f=270,sign=1;f<limit/scale;sign*=-1){
    const gap=21+.11*Math.min(f,1100)+.031*f;
    const freq=(f+.27*r()*gap)*scale;
    const width=(5.7+.012*f)*scale*(1+.41*r());
    poles.push([freq,1/width,sign*(1+.47*r()),r()]);
    f+=gap*(1+.21*r());
  }
  const table=new Float32Array((limit/step+2)*4);
  const secondary=new Float32Array(table.length);
  const pan=.68*c.position,delta=c.position*.00019+c.space*r()*.000025;
  const floor=.00167+.0013*r(),desk=.0035+.0016*r();
  const split=.235+.112*c.distance;
  const close=.00135+.00049*r(),angle=.42+.23*r();
  for(let i=0;i<table.length;i+=4){
    const f=i*step*.25;
    const a=curve(f/scale,lowEnvelope);
    const rise=f/top;
    const breath=1+.33*Math.exp(-1*((rise-2420)/760)**2)+.52*Math.exp(-1*((rise-8340)/1130)**2);
    const roll=1/Math.sqrt(1+(rise/3540)**4.48);
    const cover=(1-.28*c.distance*smooth((f-4900)/7700))*smooth((limit-f)/2800);
    const base=a*breath*roll*cover;
    let x=.238,y=.105,u=0,v=0;
    for(const [center,q,sign,across] of poles){
      const b=(f-center)*q;
      if(Math.abs(b)>17)continue;
      const gain=sign*(1-smooth((Math.abs(b)-11)/6))/(1+b*b);
      x+=gain;y-=b*gain;
      u+=across*gain;v-=across*b*gain;
    }
    const g=base*1.86/Math.sqrt(.68+.61*(x*x+y*y));
    // The middle pickup remains coherent. The outer pair hears a laterally
    // displaced arrival plus opposite parts of the rocking bridge and floor.
    for(let j=0;j<2;j++){
      const side=2*j-1,w=-tau*f,phi=side*w*delta*.5;
      const early=w*(floor+.39*side*delta),late=w*(desk-.72*side*delta);
      const fr=1-split+split*Math.cos(phi)+.191*Math.cos(early);
      const fi=split*Math.sin(phi)+.191*Math.sin(early);
      const gr=.188*Math.cos(late)+.207*side*c.space,gi=.188*Math.sin(late);
      const b=g*Math.sqrt(1+side*pan);
      const angleF=1.06+.52*smooth(f/2430);
      secondary[i+2*j]=angleF*b*(fr*u-fi*v-.23*(fr*x-fi*y));
      secondary[i+2*j+1]=angleF*b*(fr*v+fi*u-.23*(fr*y+fi*x));
      if(c.near){
        // Same instrument, same stick-slip phase, shorter path. The spot
        // resolves the two sides of the bridge with a different balance.
        const shift=-w*(close+side*delta*.09);
        const xx=x+(angle+.066*side)*u,yy=y+(angle+.066*side)*v;
        const h=g*(.85+.15*smooth(f/1260)+.38*smooth((f-1700)/4700))*Math.sqrt(1+.35*side*pan);
        table[i+2*j]=h*(Math.cos(shift)*xx-Math.sin(shift)*yy);
        table[i+2*j+1]=h*(Math.sin(shift)*xx+Math.cos(shift)*yy);
      }else{
        table[i+2*j]=b*(fr*x-fi*y+gr*u-gi*v);
        table[i+2*j+1]=b*(fr*y+fi*x+gr*v+gi*u);
      }
    }
  }
  c.pressure=table;c.opposite=secondary;
  for(const e of c.run){
    const f=I.hz(e.pitch);
    const count=Math.max(1,Math.min(84,Math.floor(13500/f)));
    const sh=new Float32Array((count+1)*5);
    let expected=0;
    for(let h=1;h<=count;h++){
      const j=4*Math.min(limit/step,Math.round(f*h/step)),k=h*5;
      const energy=.5*(table[j]**2+table[j+1]**2+table[j+2]**2+table[j+3]**2);
      const mass= h===1?1-.316*c.heavy-.05*e.low:h<5?1+.221*c.heavy:1-.051*c.heavy;
      const slope=mass*h**(-.982-.029*e.low);
      sh[k]=slope;sh[k+1]=Math.log(h);sh[k+2]=.84+.22*e.rand();
      expected+=energy*slope*slope*sh[k+2]**2;
    }
    e.sensitivity=.285/(.28+expected)**.381;
    e.sh=sh;e.count=count;
  }
}
module.exports={surface,step,limit};

},

["../../composer/bowedlab/field.cjs"]: function(module, exports, __scoreFile) {
// Direct travelling pressure and stochastic residuals share one stereo IFFT.
// A fifth-power cosine in the analysis plane leaves a sixth-power cosine
// after overlap-add. At fourfold overlap this is flat, including detuned notes.
'use strict';
const {transform}=__scoreFile("../../composer/spectrum/index.cjs");
const {stream}=__scoreFile("../../composer/strings/players.cjs");
const size=1024,hop=size/4,half=size/2,sr=48000,df=sr/size;
const sinc=x=>x===0?1:Math.sin(Math.PI*x)/(Math.PI*x);
const radius=6,stride=radius*2,res=2048;
const wave=Float64Array.from({length:(res+1)*stride},(_,i)=>{
  const d=i%stride+1-radius-Math.floor(i/stride)/res;
  return size/64*(10*(sinc(d-.5)+sinc(d+.5))+5*(sinc(d-1.5)+sinc(d+1.5))+sinc(d-2.5)+sinc(d+2.5));
});
function field(out,I,part,frame){
  const fft=transform(size),rng=I.noise(stream(part.seed,part.near?18473:9184));
  const [l,r]=out,n=l.length;
  const scale=16*hop/(5*size*size),std=Math.sqrt(1.5*hop/size)/scale;
  const window=Float64Array.from({length:size},(_,j)=>Math.sin(Math.PI*j/size)*scale);
  const [L,U,R,V,P,X]=Array.from({length:6},()=>new Float64Array(half));
  const re=new Float64Array(size),im=new Float64Array(size);
  function add(bin,x,y,z,w){
    const lower=bin|0,end=lower+radius;
    let k=lower-radius+1,j=Math.round((bin-lower)*res)*stride;
    for(;k<=end;k++,j++){
      const g=(k&1)?-wave[j]:wave[j];
      if(k>0){L[k]+=x*g;U[k]+=y*g;R[k]+=z*g;V[k]+=w*g}
      else if(k){L[-k]+=x*g;U[-k]-=y*g;R[-k]+=z*g;V[-k]-=w*g}
      else{L[0]+=2*x*g;R[0]+=2*z*g}
    }
  }
  // Sum the expected power and first lateral moment of many independent
  // slip events BEFORE drawing the two varying pressure components at a mic.
  function scatter(bin,power,pos,width){
    const i=Math.round(bin),shadow=power*width;
    const peak=power*.5-shadow*.4,near=power*.25-shadow*.062,tail=shadow*.152,last=shadow*.11;
    for(let d=-3;d<=3;d++){
      const k=i+d;
      if(k<=0)continue;
      const a=d===0?peak:Math.abs(d)===1?near:Math.abs(d)===2?tail:last;
      P[k]+=a;X[k]+=a*pos;
    }
  }
  const mix={add,scatter,P,X,df,dt:hop/sr};
  for(let center=0;center<n+half;center+=hop){
    L.fill(0);U.fill(0);R.fill(0);V.fill(0);P.fill(0);X.fill(0);
    if(!frame(center/sr,mix))continue;
    for(let k=1;k<half;k++){
      if(P[k]>0){
        const x=X[k]/P[k],w=part.near?.147:.17+.39*part.width;
        const a=std*Math.sqrt(P[k]/(1+w*w));
        const left=a*Math.sqrt(1-.57*x),right=a*Math.sqrt(1+.57*x);
        const p=rng(),q=rng(),u=w*rng(),v=w*rng();
        L[k]+=left*(p-u);U[k]+=left*(q-v);
        R[k]+=right*(p+u);V[k]+=right*(q+v);
      }
      re[k]=L[k]-V[k];im[k]=U[k]+R[k];
      re[size-k]=L[k]+V[k];im[size-k]=R[k]-U[k];
    }
    re[0]=L[0];im[0]=R[0];re[half]=im[half]=0;
    fft(re,im,1);
    const a=center-half;
    for(let j=Math.max(0,-a),last=Math.min(size,n-a);j<last;j++){
      l[a+j]+=re[j]*window[j];r[a+j]+=im[j]*window[j];
    }
  }
}
module.exports={field,df,dt:hop/sr};

},

["../../composer/spectrum/index.cjs"]: function(module, exports, __scoreFile) {
// Transform a whole recording in overlapping Fourier frames. Only the first
// input is synthesised. Reference spectra can come from any other code track.
'use strict';
const vector=n=>new Float64Array(n),tau=2*Math.PI;
function bounded(x,lo,hi,label){
  if(!Number.isFinite(x)||x<lo||x>hi)throw Error(label+' must be between '+lo+' and '+hi);
  return x;
}
function channels(bus){
  const list=Array.isArray(bus)?bus:[bus];
  if(list.length<1||list.length>2||!list[0]?.length||list.some(x=>
    !(x instanceof Float32Array||x instanceof Float64Array)||x.length!==list[0].length))
      throw Error('A spectrum needs nonempty mono or stereo floating point channels of the same length');
  return list;
}
function transform(n){
  if(!Number.isInteger(n)||n<2||n>2**22||(n&(n-1)))throw Error('Use a power of two for FFT length, 2 through 4194304');
  const cos=vector(n/2),sin=vector(n/2),rev=new Uint32Array(n);
  for(let i=0;i<n/2;i++){sin[i]=Math.sin(tau*i/n);cos[i]=Math.cos(tau*i/n)}
  for(let i=1;i<n;i++)rev[i]=(rev[i>>1]>>1)|((i&1)*(n/2));
  return (r,q,dir)=>{
    for(let i=0;i<n;i++){
      const j=rev[i];
      if(i<j){
        const a=r[i],b=q[i];r[i]=r[j];q[i]=q[j];r[j]=a;q[j]=b;
      }
    }
    for(let m=1;m<n;m*=2){
      const step=n/(2*m);
      for(let low=0;low<n;low+=2*m){
        for(let a=low,j=0;a<low+m;a++,j+=step){
          const b=a+m,x=r[b],y=q[b],c=cos[j],s=dir*sin[j];
          const tr=x*c-y*s,ti=x*s+y*c;
          r[b]=r[a]-tr;q[b]=q[a]-ti;r[a]+=tr;q[a]+=ti;
        }
      }
    }
  };
}
function plane(count,size,bins){
  return {real:Array.from({length:count},()=>vector(size)),
          imag:Array.from({length:count},()=>vector(size)),power:vector(bins)};
}
function edit(source,config,visit){
  if(typeof config==='function'){visit=config;config={}}
  const {size:n=2048,hop=n/4,sr=48000,guides=[],padding='zero'}=config||{};
  if(!Number.isInteger(n)||n<64||n>32768||(n&(n-1)))throw Error('Use a power of two for size (64 through 32768)');
  if(!Number.isInteger(hop)||hop<=0||hop>n/2||n%hop)throw Error('hop must divide size with at least two overlapping windows');
  bounded(sr,8000,384000,'sr');
  if(typeof visit!=='function')throw Error('Supply a spectrum editing function');
  if(!['zero','reflect'].includes(padding))throw Error('padding is zero or reflect');
  if(!Array.isArray(guides))throw Error('Provide an array of guide signals');
  const inputs=[source,...guides].map(channels),length=inputs[0][0].length;
  if(inputs.some(rows=>rows[0].length!==length))throw Error('All guide signals must have the same length as the source');
  const bins=n/2+1,fft=transform(n),window=vector(n),scale=2*hop/(n*n);
  for(let i=0;i<n;i++)window[i]=Math.sin(Math.PI*(i+.5)/n);
  const spectra=inputs.map(rows=>plane(rows.length,n,bins)),output=inputs[0].map(()=>vector(length));
  const gain=vector(bins),hz=Float64Array.from(gain,(_,k)=>sr*k/n);
  const frame={source:spectra[0],guides:spectra.slice(1),hz,gain,hop,sr,size:n,bins,length,time:0,index:0};
  // At every actual sample the sum of squared sine windows is n/(2*hop),
  // including at either end of a clip that is shorter than a window.
  for(let start=hop-n;start<length;start+=hop){
    const from=Math.max(0,-start),to=Math.min(n,length-start);
    for(let j=0;j<inputs.length;j++){
      const rows=inputs[j],{real,imag,power}=spectra[j];
      power.fill(0);
      for(let side=0;side<rows.length;side++){
        const x=rows[side],r=real[side],q=imag[side];
        r.fill(0);q.fill(0);
        for(let i=from;i<to;i++)r[i]=x[start+i]*window[i];
        // Slope-preserving reflection avoids a phantom wideband event at a
        // cut through a moving waveform. Very short clips clamp the mirror.
        if(padding==='reflect'){
          for(let i=0;i<from;i++)r[i]=(2*x[0]-x[Math.min(length-1,from-i)])*window[i];
          for(let i=to;i<n;i++)r[i]=(2*x[length-1]-x[Math.max(0,length-2-(i-to))])*window[i];
        }
        fft(r,q,-1);
        for(let k=0;k<bins;k++)power[k]+=r[k]*r[k]+q[k]*q[k];
      }
      const unit=2/(n*n*rows.length);
      for(let k=0;k<bins;k++)power[k]*=unit*(k&&k<bins-1?2:1);
    }
    frame.time=(start+n/2)/sr;
    frame.start=start;gain.fill(1);visit(frame);
    for(let k=0;k<bins;k++)if(!Number.isFinite(gain[k]))throw Error('Nonfinite gain at bin '+k+' frame '+frame.index);
    for(let side=0;side<output.length;side++){
      const r=frame.source.real[side],q=frame.source.imag[side],out=output[side];
      q[0]=q[n/2]=0;r[0]*=gain[0];r[n/2]*=gain[n/2];
      for(let k=1;k<n/2;k++){r[n-k]=r[k]*=gain[k];q[n-k]=-(q[k]*=gain[k])}
      fft(r,q,1);
      for(let i=from;i<to;i++)out[start+i]+=r[i]*window[i]*scale;
    }
    frame.index++;
  }
  for(const row of output)for(let i=0;i<row.length;i++)if(!Number.isFinite(row[i]))throw Error('Nonfinite spectrum output at sample '+i);
  return Array.isArray(source)?output:output[0];
}

// Overlapping triangular bands. Partition of unity gives the same total
// energy at every resolution. The grid is linear near zero, log at the top.
function bands({hz,bins,sr,hop},count,attack,release){
  const a=vector(bins),w=vector(bins);
  for(let k=0;k<bins;k++){
    const pos=(count-1)*Math.log1p(hz[k]/200)/Math.log1p(.5*sr/200);
    a[k]=Math.min(count-2,Math.floor(pos));w[k]=pos-a[k];
  }
  const speed=t=>t===0?1:-Math.expm1(-hop/(t*sr)),up=speed(attack),down=speed(release);
  const x=vector(count),y=vector(count),env=vector(count),g=vector(count);
  return {x,y,env,g,up,down,
    collect(p,q){
      x.fill(0);y.fill(0);
      for(let k=0;k<bins;k++){
        const i=a[k],v=w[k];
        x[i]+=p[k]*(1-v);x[i+1]+=p[k]*v;
        y[i]+=q[k]*(1-v);y[i+1]+=q[k]*v;
      }
    },
    apply(gain){
      for(let k=0;k<bins;k++){
        const i=a[k];gain[k]=g[i]+w[k]*(g[i+1]-g[i]);
      }
    }
  };
}
function shape(source,key,options={},cut){
  const {bands:count=32,depth=7,attack=.009,release=cut?.081:.037,
    boost=18,floor=-76,amount=1,sensitivity=0,normalise=true,low=0,high=(options.sr??48000)/2}=options;
  if(!Number.isInteger(count)||count<2||count>512)throw Error('Choose 2 to 512 bands');
  bounded(attack,0,5,'attack');bounded(release,0,5,'release');
  bounded(depth,0,60,'depth');bounded(boost,0,60,'boost');
  bounded(sensitivity,-80,80,'sensitivity');bounded(floor,-180,0,'floor');
  bounded(low,0,(options.sr??48000)/2,'low');bounded(high,low,(options.sr??48000)/2,'high');
  const epsilon=10**(floor/10),mult=10**(sensitivity/10),limit=10**(boost/20);
  let bank;
  return edit(source,{padding:'reflect',...options,guides:[key]},f=>{
    bank??=bands(f,count,attack,release);
    const {x,y,g,env,up,down}=bank;
    bank.collect(f.source.power,f.guides[0].power);
    const time=Math.min(f.length/f.sr,Math.max(0,f.time));
    const wet=bounded(typeof amount==='function'?amount(time):amount,0,1,'amount');
    let total=0,ref=0;
    for(let j=0;j<count;j++){total+=x[j];ref+=y[j]}
    const energy=normalise?total/(ref+epsilon):1;
    // Do not react to a guide's sidelobes when both bands are very soft.
    // Absolute silence and a band forty dB below the full guide both count.
    const threshold=epsilon+mult*ref*1e-4;
    for(let j=0;j<count;j++){
      // Carving detects guide activity and estimates overlap with the source.
      // Imprinting tracks the ratio of their smooth envelopes instead.
      const target=cut?mult*y[j]/(mult*y[j]+x[j]+threshold):
        Math.min(limit,Math.sqrt(energy*y[j]/(x[j]+epsilon)));
      env[j]+=(target-env[j])*(target>=env[j]?up:down);
      g[j]=cut?10**(-depth*wet*env[j]/20):1+wet*(env[j]-1);
    }
    bank.apply(f.gain);
    if(low>0||high<f.sr/2)for(let k=0;k<f.bins;k++){
      const hz=f.hz[k],v=Math.min(1,Math.max(0,Math.min(
        low===0?1:(hz-.75*low)/(.25*low),high===f.sr/2?1:(1.25*high-hz)/Math.max(1,.25*high))));
      f.gain[k]=1+(f.gain[k]-1)*(.5-.5*Math.cos(Math.PI*v));
    }
  });
}
const carve=(bed,lead,options)=>shape(bed,lead,options,true);
const imprint=(body,guide,options)=>shape(body,guide,options,false);
function split(source,config,visit){
  const selected=edit(source,config,visit),a=channels(selected);
  const rest=channels(source).map((row,j)=>Float64Array.from(row,(v,i)=>v-a[j][i]));
  return [selected,Array.isArray(source)?rest:rest[0]];
}
module.exports={edit,split,carve,imprint};

// Linear convolution by overlap-add. Kernels, like all signals, can be
// calculated afresh from gestures or equations. Never wrap the tail around.
function convolve(x,kernel,length=x.length+kernel.length-1){
  if(!(x instanceof Float64Array||x instanceof Float32Array)||!(kernel instanceof Float64Array||kernel instanceof Float32Array)||
    !x.length||!kernel.length||!Number.isSafeInteger(length)||length<1)throw Error('convolve needs two floating point signals and a positive length');
  const n=2**Math.ceil(Math.log2(2*kernel.length));
  if(n>2**22)throw Error('Impulse exceeds the offline convolution block size');
  const fft=transform(n),r=vector(n),q=vector(n),a=vector(n),b=vector(n),out=vector(length);
  const step=n-kernel.length+1;a.set(kernel);
  fft(a,b,-1);
  for(let j=0;j<Math.min(x.length,length);j+=step){
    const len=Math.min(step,x.length-j);
    r.fill(0);q.fill(0);r.set(x.subarray(j,j+len));
    fft(r,q,-1);
    for(let i=0;i<n;i++){
      const v=a[i]*r[i]-b[i]*q[i];
      q[i]=a[i]*q[i]+b[i]*r[i];r[i]=v;
    }
    fft(r,q,1);
    for(let i=0,end=Math.min(length-j,len+kernel.length-1);i<end;i++)out[j+i]+=r[i]/n;
  }
  return out;
}
module.exports.convolve=convolve;

// Make causal, continuously timed pulses with an arbitrary magnitude
// response. Real cepstrum folding gives a minimum-phase kernel. A short
// window before the origin retains the fractional-sample interpolation.
function pulses(size=1024){
  if(!Number.isInteger(size)||size<128||size>32768||(size&(size-1)))throw Error('Use a power of two for the pulse size, 128 through 32768');
  const fft=transform(size),r=vector(size),q=vector(size),half=size/2;
  const hz=Float64Array.from({length:half+1},(_,i)=>48000*i/size);
  const mag=vector(half+1),r0=vector(half+1),q0=vector(half+1);
  const edge=Math.min(32,size>>3);
  function shape(spectrum=mag){
    if(spectrum.length!==hz.length)throw Error('One amplitude per pulse bin');
    for(let k=0;k<=half;k++){
      const v=spectrum[k];
      if(!Number.isFinite(v)||v<0)throw Error('Expected finite nonnegative amplitude at pulse bin '+k);
      r[k]=Math.log(Math.max(1e-12,v));
      if(k>0&&k<half)r[size-k]=r[k];
    }
    q.fill(0);fft(r,q,1);
    r[0]/=size;r[half]/=size;
    for(let k=1;k<half;k++){r[k]*=2/size;r[size-k]=0}
    q.fill(0);fft(r,q,-1);
    for(let k=0;k<=half;k++){
      const v=spectrum[k];
      r0[k]=v*Math.cos(q[k]);q0[k]=v*Math.sin(q[k]);
    }
    return api;
  }
  function add(out,sample,amount=1,excitation){
    if(!Number.isFinite(sample)||!Number.isFinite(amount))throw Error('Invalid pulse position or level');
    const at=Math.floor(sample),delay=sample-at+edge,angle=-tau*delay/size;
    if(excitation){
      if(excitation.length>half)throw Error('Use at most half a pulse window for the excitation');
      r.fill(0);q.fill(0);r.set(excitation);fft(r,q,-1);
    }
    for(let k=0;k<=half;k++){
      const a=Math.cos(k*angle),b=Math.sin(k*angle);
      const u=r0[k]*a-q0[k]*b,v=r0[k]*b+q0[k]*a;
      const x=excitation?r[k]:1,y=excitation?q[k]:0;
      r[k]=u*x-v*y;q[k]=u*y+v*x;
      if(k>0&&k<half){r[size-k]=r[k];q[size-k]=-q[k]}
    }
    q[0]=q[half]=0;fft(r,q,1);
    const offset=at-edge,scale=amount/size;
    for(let k=Math.max(0,-offset),n=Math.min(size,out.length-offset);k<n;k++){
      const taper=k<edge/2?2*k/edge:k>size-edge?(size-k)/edge:1;
      out[k+offset]+=scale*taper*r[k];
    }
  }
  const api={hz,mag,shape,add};
  return api;
}
module.exports.pulses=pulses;
module.exports.transform=transform;

},

["../../composer/bowedlab/coupling.cjs"]: function(module, exports, __scoreFile) {
// Vibration left in the other three strings. Contact gives them a short
// impulse. A sustained partial near a free mode drives it coherently, so it
// can stay in motion as the playing finger lands elsewhere.
'use strict';
const {stream}=__scoreFile("../../composer/strings/players.cjs");
const {step}=__scoreFile("../../composer/bowedlab/surface.cjs");
const tau=2*Math.PI;
function couple(c,part,I,dt){
  const r=I.noise(stream(c.key,6287));
  const modes=[];
  const table=c.pressure;
  for(const [s,key] of part.model.open.entries()){
    const f=I.hz(key+(c.bias+1.6*r())/100);
    for(let h=1;h<=5;h++){
      const hz=f*h*(1+.000035*h*h);
      const j=4*Math.round(hz/step);
      const a=tau*hz*dt;
      const d=Math.exp(-dt*(12+3.9*h+3*r())/(1+.34*c.heavy));
      modes.push({s,h,hz,amp:(.8+.15*r())/Math.sqrt(h),
        x:0,y:0,dx:0,dy:0,u:d*Math.cos(a),v:d*Math.sin(a),loss:1-d,
        l:table[j],q:table[j+1],r:table[j+2],w:table[j+3]});
    }
  }
  c.modes=modes;c.swing=0;
  for(const e of c.run){
    const f=I.hz(e.pitch);
    e.drive=[];e.strike=[];
    for(const m of modes){
      if(m.s===e.str)continue;
      const n=Math.max(1,Math.round(m.hz/f));
      if(n<=Math.min(e.count,8)&&Math.abs(n*f-m.hz)<.046*m.hz+4)e.drive[n]=m;
      const a=Math.PI*r(),gain=m.amp*(1+.41*r());
      e.strike.push({m,x:gain*Math.cos(a),y:gain*Math.sin(a)});
    }
    e.contactAt=e.start+Math.min(.029,e.attack*(.237+.14*r()));
    e.struck=false;
  }
}
function brush(c,e,t,strength){
  if(!e.struck&&t>=e.contactAt){
    const impulse=strength*(e.bounce?.043:e.fresh?.024:e.cross?.017:.009);
    for(const {m,x,y} of e.strike){m.x+=impulse*x;m.y+=impulse*y}
    e.struck=true;
  }
  c.swing=t+.6;
}
function release(c,mix,t){
  if(!c.swing)return 0;
  if(t>=c.swing){
    for(const m of c.modes)m.x=m.y=m.dx=m.dy=0;
    c.swing=0;
    return 0;
  }
  let live=0;
  for(const m of c.modes){
    const x=m.u*m.x-m.v*m.y+m.dx*m.loss,y=m.v*m.x+m.u*m.y+m.dy*m.loss;
    m.x=x;m.y=y;m.dx=m.dy=0;
    if(Math.abs(x)+Math.abs(y)<1e-7)continue;
    mix.add(m.hz/mix.df,m.l*x-m.q*y,m.l*y+m.q*x,m.r*x-m.w*y,m.r*y+m.w*x);
    live++;
  }
  return live;
}
module.exports={couple,brush,release};

},

["../../composer/pianolab/index.cjs"]: function(module, exports, __scoreFile) {
'use strict';
const {rate,keyScale,noise,hammer,bank,axial}=__scoreFile("../../composer/pianolab/strings.cjs");
const {frame}=__scoreFile("../../composer/pianolab/frame.cjs");
const {plate}=__scoreFile("../../composer/pianolab/plate.cjs");
const {dampers}=__scoreFile("../../composer/pianolab/resonance.cjs");
const {mechanism,impact,lid,duplex,pedalAction}=__scoreFile("../../composer/pianolab/action.cjs");
const concert=__scoreFile("../../composer/pianolab/concert.cjs");

// Public phrase API for Music Composer. All state is local to one play call.
function check(events,I,{params={}}={}){
  if(I.SR!==rate)throw RangeError('Piano expects 48000 Hz');
  if(params.voicing!=null&&!['concert','original'].includes(params.voicing))throw RangeError('Choose concert or original voicing');
  const p=params.pedal??[];
  if(!Array.isArray(p)||p.some((v,i)=>!Array.isArray(v)||v.length!==2||!v.every(Number.isFinite)||v[1]<0||v[1]>1||i&&v[0]<=p[i-1][0]))
    throw RangeError('Use increasing pedal points [beat, depth in 0–1]');
  if(params.sympathy!=null&&(!Number.isFinite(params.sympathy)||params.sympathy<0||params.sympathy>3))
    throw RangeError('Sympathy must be in 0–3');
  if(params.width!=null&&(!Number.isFinite(params.width)||params.width<0||params.width>1.6))
    throw RangeError('Width must be in 0–1.6');
  for(const item of [params,...events]){
    for(const [k,max] of [['action',3],['felt',1]]){
      if(item[k]!=null&&(!Number.isFinite(item[k])||item[k]<0||item[k]>max))throw RangeError(k+' must be in 0–'+max);
    }
  }
  for(const e of events){
    if(e.silent!=null&&typeof e.silent!=='boolean')throw TypeError('Use true or false for silent');
    if(![e.t,e.pitch,e.len,e.velocity].every(Number.isFinite)||e.t<0||e.len<0||e.pitch<21||e.pitch>108||e.velocity<0||e.velocity>1)
      throw RangeError('Use a key in 21–108, touch in 0–1 and nonnegative note times');
  }
}

function play(events,I,{duration,seed=31337,params={},time=b=>b}={}){
  if(!Number.isFinite(duration)||duration<=0)throw RangeError('Use a positive duration');
  events=events.map(e=>({felt:params.felt,action:params.action,...e})).sort((a,b)=>a.t-b.t||a.pitch-b.pitch);
  check(events,I,{params});
  const out=I.stereo(duration);
  const soft=params.voicing==='concert';
  const damp=dampers(events,duration,params,time);
  for(let i=0;i<events.length;i++){
    const e=events[i];
    if(e.t>=duration||e.silent||e.velocity<1e-12)continue;
    const scale=keyScale(e.pitch);
    const r=noise(e.seed??seed+i);
    const start=Math.round(rate*(e.t+.003+.006*(1-e.velocity)+.0016*scale.bass));
    const key=Math.round(e.pitch);
    const control=damp.plan(key,start);
    const N=control.length;
    if(N<=0)continue;
    const {modes,level}=(soft?concert.strike:hammer)(e,scale,r);
    const L=new Float64Array(N),R=new Float64Array(N);
    (soft?concert.radiate:bank)(L,R,e,scale,modes);
    axial(L,R,e,scale,modes,level*(soft?2.3:1));
    impact(L,R,e,level*(soft?.094+.11*e.velocity**2:1),scale);
    if(soft)concert.travel(L,R,e,scale);
    mechanism(out,start,e,scale,r,level*(soft?.109:1));
    duplex(out,start,scale,e,level*(soft?.143:1));
    const onset=rate*(.0055+.015*(1-e.velocity)+.0034*scale.bass)*(soft?1.27:1);
    damp.apply(key,L,R,start,control,onset);
    for(let j=0;j<N;j++){
      out[0][j+start]+=L[j];
      out[1][j+start]+=R[j];
    }
  }
  damp.resonate(out);
  if(events.some(e=>!e.silent&&e.velocity>0))pedalAction(out,params.pedal??[],(params.action??1)*(soft?.22:1),time);
  plate(out,soft?.61:.42);
  frame(out,soft?.68:.51);
  lid(out);
  const width=params.width??1;
  if(width!==1){
    const [L,R]=out;
    for(let i=0;i<L.length;i++){
      const mid=(L[i]+R[i])*.5,side=(L[i]-R[i])*.5*width;
      L[i]=mid+side;R[i]=mid-side;
    }
  }
  return out;
}
module.exports={name:'soundboard',check,play};

},

["../../composer/pianolab/strings.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// All rates refer to amplitude. Frequencies in hertz, time in seconds.
const {collision}=__scoreFile("../../composer/pianolab/felt.cjs");
const rate=48000, tau=Math.PI*2;
const bound=(x,a=0,b=1)=>Math.min(b,Math.max(a,x));
function ease(x){x=bound(x);return x*x*(3-2*x)}
function noise(seed){
  let state=(seed^0xa8dce519)|0;
  if(!state)state=1457639;
  return ()=>{state^=state<<13;state^=state>>>17;state^=state<<5;return state/2147483648};
}
function keyScale(key) {
  const rnd=noise(7130357+751*Math.round(key));
  const bass=ease((59-key)/32),high=ease((key-64)/26);
  const taper=key-69;
  const cents=(taper<0?-16:23)*(Math.abs(taper)/43)**2.4+.29*rnd();
  const fundamental=440*2**((taper+cents/100)/12);
  const B=(.000079+.000196*bass+.000183*2**((key-59)/9.6))*(1+.098*rnd());
  const position=.143-.021*bass-.034*high+.004*rnd();
  const spread=1+.12*rnd(), hardness=1+.081*rnd();
  const hz=n=>fundamental*n*Math.sqrt((1+B*n*n)/(1+B));
  return {fundamental,B,position,bass,high,hz,spread,hardness};
}

// An impulse at one bridge point projects differently onto each plate mode.
// Real part of driving-point mobility sets loss. Two other positions hear
// a different sum of complex pressures from the same bank.
function plateModes(){
  const r=noise(430051),b=[];
  for(let i=0;i<174;i++){
    const f=57+(i+.32*r())*(15+11*(i/125)**2.5);
    const width=(3.8+.011*f)*(1+.23*r());
    const cut=1/Math.sqrt(1+(width/43)**1.25);
    const p=Math.PI*r(),a=.67+.31*r();
    b.push({f,width,cut,p,l:Math.sin(p+a),r:Math.sin(p-a),k:3+i*.017+r()});
  }
  return b;
}
const plate=plateModes();
function radiation(key,f){
  const pos=(key-52)*.026;
  let re=.87,im=.02,side=0,quad=0,load=0;
  for(const m of plate){
    const x=(f-m.f)/m.width;
    if(Math.abs(x)>16)continue;
    const b=m.cut*Math.sin(m.p+pos*m.k),w=b/(1+x*x);
    const sum=.49*w*(m.l+m.r),dif=.36*w*(m.l-m.r);
    re+=sum;im-=sum*x;side+=dif;quad-=dif*x;load+=w*b;
  }
  const norm=Math.hypot(re,im)+.3;
  return {
    gain:bound(.87*norm,.6,1.53),
    phase:Math.atan2(im,re),
    side:bound((re*side+im*quad)/(norm*norm),-.33,.33),
    delay:bound((re*quad-im*side)/(norm*norm),-.43,.43),
    load:bound(.75+.44*load,.75,1.72)
  };
}

// Two strings couple only through their common velocity at the bridge.
// In the rotating frame u is that bright mode, d the difference mode.
// u' = (-a+i*z)u + i*b*d,  d' = i*b*u - h*d,  (u,d)(0)=(1,0).
// A slight detuning transfers energy out of u and back after the attack.
// Diagonalising this pair keeps decay and phase coherent over long notes.
function doublet(a,h,z,b){
  const p=(h-a)*.5,q=z*.5;
  const x=p*p-q*q-b*b,y=2*p*q;
  const r=Math.hypot(x,y),j=Math.sqrt(Math.max(0,.5*(r+x))),k=Math.sign(y)*Math.sqrt(Math.max(0,.5*(r-x)));
  if(r<1e-9)return [[a,z,1,0]];
  const u=.5*(p*j+q*k)/r,v=.5*(q*j-p*k)/r;
  return [[(a+h)*.5-j,q+k,.5+u,v],[(a+h)*.5+j,q-k,.5-u,-v]];
}

// Evaluate the same decaying sinusoid at both microphone phases. Stop
// branches at -66 dB, tapered over 8 ms to remove their truncation impulse.
function resonate(L,R,hz,loss,level,phase,side,delay,offset=0){
  if(hz>=rate*.46||hz<=0||offset>=L.length||!level)return;
  const w=tau*hz/rate,d=Math.exp(-loss/rate),a=2*d*Math.cos(w),b=d*d;
  const gl=level*(1-side),gr=level*(1+side);
  let u=gl*Math.sin(phase-delay-2*w)/b,v=gl*Math.sin(phase-delay-w)/d;
  let p=gr*Math.sin(phase+delay-2*w)/b,q=gr*Math.sin(phase+delay-w)/d;
  const stop=offset+Math.ceil(rate*7.6/loss);
  const until=Math.min(L.length,stop),full=Math.min(until,stop-384);
  let i=offset;
  for(;i<full;i++){
    const l=a*v-b*u,r=a*q-b*p;
    u=v;v=l;p=q;q=r;L[i]+=l;R[i]+=r;
  }
  for(;i<until;i++){
    const l=a*v-b*u,r=a*q-b*p,g=ease((stop-i)/384);
    u=v;v=l;p=q;q=r;L[i]+=l*g;R[i]+=r*g;
  }
}

function hammer(e,scale,rnd) {
  const {bass,high,fundamental:f0,position,hz,hardness}=scale;
  const touch=bound(e.velocity+(.5-(e.felt??.5))*.48);
  const cut=hardness*(1.15*f0+(.92+.3*high)*(426+2420*(touch**1.53)));
  const x=position+.0015*rnd();
  const slope=.87+.61*(1-bass)+.45*high-.21*touch;
  const wood=noise(313351+Math.round(e.pitch)*50071);
  const modes=[];
  let power=0;
  for(let n=1;n<125;n++){
    const f=hz(n);
    if(f>15500)break;
    const contact=(1+(f/cut)**2)**-1.07;
    const dip=Math.sin(Math.PI*n*x)/Math.sin(Math.PI*x);
    const flux=Math.hypot(dip,.18)/(n**slope);
    const air=(.14+.86/Math.sqrt(1+(66/f)**4))/(1+(f/8200)**1.6);
    const bridge=radiation(e.pitch,f);
    const voice=ease((e.pitch-41)/17)*(1-ease((e.pitch-76)/13));
    const shape=(1-.23*voice*ease((n-1)/1.83))*(1-.087*ease((n-3)/2)*bass);
    const sheen=1+2.1*(.5-(e.felt??.5))*ease((f-630)/4300);
    const presence=Math.max(.22,sheen)*(1+1.26*ease((f-1170)/2560)+.94*ease((f-4720)/1670));
    const shade=shape*air*(1+.37*wood())*(.37+.63*bridge.gain)*presence;
    const a=flux*contact*shade;
    const p=bridge.phase+1.72*wood();
    power+=a*a;modes.push({f,n,a,p,bridge,shade});
  }
  collision(e.pitch,scale,touch,modes,x);
  let measured=0;
  for(const m of modes){
    m.felt=m.pressure*m.shade*m.n**(-.464+.385*touch+.051*bass-.213*high);
    measured+=m.felt*m.felt;
    m.p+=m.origin;
  }
  const level=.143*(e.velocity**1.27)*(1-.21*high+.016*bass)*(1+.014*rnd());
  for(const m of modes){
    const edge=(.003+.006*touch)*Math.sqrt(Math.min(1,f0/260))*
      (.34+Math.abs(Math.sin(Math.PI*m.n*x)))*ease((m.f-1110)/1070)/(1+(m.f/4650)**2);
    m.a=level*Math.sqrt(.86*m.felt*m.felt/measured+.14*m.a*m.a/power+edge*edge*m.shade);
  }
  return {modes,level};
}

function bank(L,R,e,scale,modes){
  const {fundamental:f0,high,spread}=scale;
  const wood=noise(341179+Math.round(e.pitch)*50119);
  const pan=bound((e.pitch-58)*.0094,-.245,.25);
  for(const m of modes){
    const {f,n,a,p,bridge}=m;
    const angle=wood(),color=wood(),depth=wood(),tilt=wood();
    if(n>7&&a<.000015)continue;
    const width=1.22;
    const side=width*(pan+1.14*bridge.side+.103*angle);
    const delay=width*(1.14*bridge.delay+.44*color)*(.35+.65*ease((f-100)/530));
    const loss=(.64+.00171*f0+.61*(f/820)**1.21+.133*(n-1)**1.1)*(1+.13*angle);
    const slow=.195+.000801*f0+.2*(f/1100)**1.19+.058*(n-1)**.91;
    const decay=loss*bridge.load;
    const b=spread*(.45+.00475*f**.962)*(1+.39*color);
    const z=(.49+.0013*f)*(.88+.24*depth);
    const center=.25*tilt+.05;
    // Wound bass strings have no detuned partner. Horizontal motion still
    // radiates after a delay through the bridge, with a slower energy loss.
    const pair=e.pitch<31||n>16 ? [[decay,z*.54,1,0]] : doublet(decay,slow,z,b);
    for(const [loss,off,re,im] of pair){
      resonate(L,R,f+(off+center)/tau,loss,a*.8*Math.hypot(re,im),p+Math.atan2(im,re),side,delay);
    }
    if(n<14){
      const ortho=f*(1-.00016-.00047*tilt);
      resonate(L,R,ortho,slow,a*(.316+.075*depth),p+.79+1.08*angle,side*.62,delay*.5+width*.59*tilt);
    }
    // Dispersing short waves near each harmonic. The soundboard scatters
    // some energy to nearby frequencies, before the long unisons dominate.
    if(n<=7){
      const low=6.4+.18*n+2.8*high;
      const g=a*(.242+.117*e.velocity);
      resonate(L,R,f*(.995+.0021*angle),low,g,p+2.67*depth,
        side*.73+width*.17*color,delay*.5+width*.51*angle);
      resonate(L,R,f*(1.004+.0027*color),low*.91,g*.88,p+2.84*angle,
        side*.51-width*.25*depth,delay*.51-width*.47*tilt);
    }
    if(n<=4){
      const splash=a*(.22+.218*e.velocity);
      resonate(L,R,f*(1.0144+.0063*angle),16+2.1*n,splash,p+2.8*tilt,
        width*.29*depth,delay+width*.51*color);
      resonate(L,R,f*(.9791+.0077*depth),17+2.3*n,splash,p+2.93*color,
        width*.42*color,delay-width*.6*depth);
    }
    // The near field of the first travelling waves disperses quickly.
    const transient=(.49+.5*e.velocity)*(f/1430)**.51;
    resonate(L,R,f*(1.0016+.0038*angle),15+2.7*n+.0039*f,
      a*transient,p+1.1*color,side*.55,delay*.6+width*.13*depth);
  }
}
// Stretch of the string introduces sum and difference frequencies. Their
// spacing follows the true bent partials, which leaves slow beats against
// the transverse spectrum. The longitudinal force is proportional to slope².
function axial(L,R,e,scale,modes,level){
  const r=noise(731575*Math.round(e.pitch));
  const depth=(.076+.137*e.velocity)*(.46+.68*scale.bass);
  for(const m of modes.slice(0,3)){
    for(const v of modes.slice(m.n-1,7)){
      const strength=depth*(.85+.29*r())*m.a*v.a/level;
      const loss=.89+.0014*(m.f+v.f)+.073*(m.n+v.n);
      const pan=.54*r(),delay=.44*r();
      resonate(L,R,v.f+m.f,loss,strength,m.p+v.p,pan,delay);
      if(m.n!==v.n)resonate(L,R,v.f-m.f,loss,strength*.68,m.p-v.p,pan*.7,delay*.8);
    }
  }
}
module.exports={axial,rate,tau,bound,ease,noise,keyScale,radiation,resonate,hammer,bank,doublet};

},

["../../composer/pianolab/felt.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// Compression of a felt hammer against the moving strings. Displacement is
// stored as angular frequency times metres to keep the state well-scaled.
// Resolve contact at 144 kHz. The subsequent free vibration runs at 48 kHz.
const tau=2*Math.PI;
function collision(key,scale,velocity,modes,point) {
  const f0=scale.fundamental;
  const length=Math.min(2.04,.658*2**((60-key)/12.7));
  const tension=759+67*scale.bass;
  const choir=key<31?1:key<43?2:3;
  const mass=tension*choir/(4*length*f0*f0);
  const hammer=.0083*2**((57-key)/58);
  const dt=1/144000, stiffness=scale.hardness*(7.24e10+1.25e11*velocity**2);
  const patch=.00232/length;
  for(const m of modes){
    const omega=tau*m.f;
    const spatial=Math.sin(Math.PI*point*m.n)*Math.exp(-.5*(Math.PI*patch*m.n)**2);
    m.k=spatial/omega;
    m.participation=spatial;
    m.gain=2*spatial/mass;
    m.cs=Math.cos(omega*dt);m.sn=Math.sin(omega*dt);
    m.x=0;m.v=0;
  }
  let z=0,speed=.19+4.14*velocity**1.47,t=0;
  for(let i=0;i<1296;i++){
    let surface=0,across=0;
    for(const m of modes){surface+=m.k*m.x;across+=m.participation*m.v}
    const dent=z-surface;
    // Loss in the felt on rebound. A travelling wave may reach the hammer
    // again while it is still close enough to compress it a second time.
    const drag=1+.29*Math.tanh((speed-across)*1.1);
    const impulse=dent<=0?0:Math.min(220,stiffness*dent**2.58*drag)*dt;
    speed-=impulse/hammer;z+=speed*dt;
    for(const m of modes){
      const v=m.v+impulse*m.gain;
      const x=m.x;
      m.x=x*m.cs+v*m.sn;
      m.v=v*m.cs-x*m.sn;
    }
    t+=dt;
    if(z<-.00078&&speed<0)break;
  }
  for(const m of modes){
    m.pressure=Math.hypot(m.x,m.v)*m.n*f0/m.f;
    m.origin=Math.atan2(m.x,m.v)-tau*m.f*t;
  }
}
module.exports={collision};

},

["../../composer/pianolab/frame.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// Fast propagation and diffusion around a curved rim. Two transverse
// inputs and eight short, unequal runs. Orthogonal scattering preserves
// wave energy until absorption in the wood and the radiating surface.
function frame([L,R],amount){
  const lengths=[43,67,103,139,179,219,277,337];
  const lines=lengths.map(n=>new Float64Array(n));
  const index=new Uint32Array(8),state=new Float64Array(8);
  const decay=lengths.map(n=>Math.exp(-6.9078*n/8400));
  let low=0;
  for(let i=0;i<L.length;i++){
    const a=L[i],b=R[i],mid=(a+b)*.5;
    low+=.0108*(mid-low);
    let left=0,right=0,energy=0;
    for(let j=0;j<8;j++){
      const sample=lines[j][index[j]];
      state[j]+=.64*(sample-state[j]);
      energy+=state[j];
      left+=state[j]*(j&1?-1:1);
      right+=state[j]*(j&2?-1:1);
    }
    energy*=.25;
    for(let j=0;j<8;j++){
      const send=(j&4?-1:1)*.32*((j&1?a:b)-low);
      const line=lines[j],k=index[j];
      line[k]=send+(energy-state[j])*decay[j];
      index[j]=k+1===line.length?0:k+1;
    }
    L[i]=a*(1-.18*amount)+.321*amount*left;
    R[i]=b*(1-.18*amount)+.321*amount*right;
  }
}
module.exports={frame};

},

["../../composer/pianolab/plate.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// Pressure on a shared resonant plate. Most modes are poorly heard at one
// microphone and stronger at the other. The local concentration of poles
// rises as the board becomes subdivided by ribs.
const {noise,rate,tau,ease}=__scoreFile("../../composer/pianolab/strings.cjs");
function plate([L,R],amount){
  if(!amount)return;
  const force=new Float64Array(L.length),a=force.slice(),b=force.slice();
  for(let i=0;i<L.length;i++)force[i]=(L[i]+R[i])*.5;
  const random=noise(810317);
  for(let f=68;f<12500;){
    const spacing=10+f*.024;
    const hz=f+.28*spacing*random();
    const width=(7+f*.026)*(1+.38*random());
    const r=Math.exp(-Math.PI*width/rate),w=tau*hz/rate;
    const c=2*r*Math.cos(w),d=r*r;
    const focus=ease((hz-125)/995);
    const g=(1-r)*(.64+.27*random());
    const phi=random()*.64+.52*Math.sin(3.4*Math.log(hz));
    const cos=Math.cos(phi),sin=Math.sin(phi);
    const side=random()*(.38+.82*focus);
    const polarity=random()>.32?-1:1;
    const l=(1-side)*g*polarity,rgt=(1+side)*g*polarity;
    const j=(1-r)*(1-r),x=2*r*(1-Math.cos(w));
    const adj=Math.max(.002,j+x);
    const direct=cos+sin*(1-r)/Math.sqrt(adj);
    const even=sin*Math.sqrt(adj);
    let u=0,v=0,m=0,n=0;
    for(let i=0;i<force.length;i++){
      const pressure=force[i];
      const y=c*v-d*u+direct*(pressure-n)+even*(pressure+m);
      u=v;v=y;n=m;m=pressure;
      a[i]+=l*y;b[i]+=rgt*y;
    }
    f+=spacing;
  }
  for(let i=0;i<L.length;i++){
    L[i]=L[i]*(1-.21*amount)+amount*.48*a[i];
    R[i]=R[i]*(1-.21*amount)+amount*.48*b[i];
  }
}
module.exports={plate};

},

["../../composer/pianolab/resonance.cjs"]: function(module, exports, __scoreFile) {
'use strict';
const {rate,tau,ease,bound,keyScale,noise}=__scoreFile("../../composer/pianolab/strings.cjs");

// 1 ms controller intervals. Unlike a longer gate, releasing and catching the
// pedal can only preserve energy that is still present at the second catch.
const tick=48,sub=4,down=rate/sub,step=tick/sub;
const stop=88; // permanent open strings above this point
function prepare(events,ticks,points,time){
  const fingers=Array.from({length:109},()=>[]);
  for(const e of events)if(e.velocity>0)fingers[Math.round(e.pitch)].push(e);
  const command=points.map(([beat,x])=>[Math.round(time(beat)*1000),x]);
  const pedal=new Float64Array(ticks);
  let aim=0,k=0,travel=0;
  for(let i=0;i<ticks;i++){
    while(k<command.length&&i>=command[k][0])aim=command[k++][1];
    travel+=(aim-travel)*(aim>travel?.13:.073);
    pedal[i]=travel;
  }
  const cache=new Map();
  function contacts(key){
    if(cache.has(key))return cache.get(key);
    const close=new Float32Array(ticks);
    const fromStrike=new Float32Array(ticks);
    const loss=new Float64Array(ticks);
    // Fingers lift a damper just ahead of contact, and landing takes time.
    for(const e of fingers[key]){
      const first=Math.round(e.t*1000),last=Math.round((e.t+e.len)*1000)+10;
      for(let i=first;i<Math.min(ticks,last+52);i++){
        close[i]=Math.max(close[i],i<last?1:1-ease((i-last)/52));
      }
      if(!e.silent){
        for(let i=first;i<Math.min(ticks,first+3);i++)fromStrike[i]+=(.5+.94*e.velocity)/3;
      }
    }
    const damp=(16.4-8*ease((60-key)/32))*(1-ease((key-81)/7));
    let total=0;
    for(let i=0;i<ticks;i++){
      const weight=1-Math.max(close[i],pedal[i]);
      close[i]=damp*weight**1.43;
      loss[i]=total;
      total+=.001*close[i]+fromStrike[i];
    }
    const result={close,loss};
    if(fingers[key].length)cache.set(key,result);
    return result;
  }
  return {contacts,fingers,pedal};
}

// Sympathetic receivers use a lower sample rate. Integrate the moving bridge
// force from all keys EXCEPT the receiving key. This excludes self-resonance.
// A symmetric decimator and matching interpolator keep the overhead small.
const mid=18,win=new Float64Array(2*mid+1);
for(let i=-mid;i<=mid;i++){
  const s=tau*4920/rate;
  const w=.42+.5*Math.cos(Math.PI*i/mid)+.08*Math.cos(tau*i/mid);
  win[mid+i]=w*(i===0?s:Math.sin(s*i)/i)/Math.PI;
}
function pickup(L,R,at,total){
  const first=Math.ceil((at+mid)/sub),last=Math.floor((at+L.length-1-mid)/sub);
  const y=new Float64Array(Math.max(0,last-first+1));
  for(let i=0;i<y.length;i++){
    let v=0;
    const j=(first+i)*sub-at-mid;
    for(let z=0;z<win.length;z++)v+=win[z]*(L[j+z]+R[j+z]);
    y[i]=v*.5;total[first+i]+=y[i];
  }
  return {first,y};
}
function receiver(force,left,right,closed,f,loss,level,phase,side,first){
  const w=tau*f/down,c=Math.cos(w),s=Math.sin(w);
  const diffuse=Math.min(.88,.13+f/4500);
  const lm=(1-side)*Math.cos(phase-diffuse),ln=(1-side)*Math.sin(phase-diffuse);
  const rm=(1+side)*Math.cos(phase+diffuse),rn=(1+side)*Math.sin(phase+diffuse);
  let u=0,v=0;
  for(let i=first*step;i<force.length;i+=step){
    const damp=closed[i/step];
    const decay=Math.exp(-(loss+damp*1.7)/down);
    const a=c*decay,b=s*decay,g=level/(down*(1+.3*damp));
    const end=Math.min(force.length,i+step);
    for(let j=i;j<end;j++){
      const x=a*u-b*v+g*force[j];
      v=b*u+a*v;u=x;
      left[j]+=lm*u-ln*v;
      right[j]+=rm*u-rn*v;
    }
  }
}

function dampers(events,duration,params,time){
  const n=Math.round(rate*duration), ticks=Math.ceil(n/tick)+2;
  const curve=params.pedal??[], amount=params.sympathy??1;
  const {contacts,fingers,pedal}=prepare(events,ticks,curve,time);
  const force=new Float64Array(Math.ceil(n/sub));
  const strokes=Array.from({length:109},()=>[]);
  function plan(key,at){
    const {loss}=contacts(key);
    const start=Math.ceil(at/tick);
    const sustain=.17+.00065*keyScale(key).fundamental;
    let j=start;
    while(j<ticks-1&&loss[j]-loss[start]+(j-start)*.001*sustain<8.5)j++;
    const length=Math.min(Math.max(0,n-at),Math.max(0,j*tick-at));
    return {loss,start,length};
  }
  function apply(key,L,R,at,control,onset){
    const {loss,start}=control;
    let a=1,b=1;
    const value=i=>Math.exp(Math.min(0,loss[start]-loss[i]));
    for(let i=0,j=Math.floor(at/tick);i<L.length;j++){
      const first=j*tick-at,until=Math.min(L.length,first+tick);
      a=b;b=value(j+1);
      const slope=(b-a)/tick;
      for(;i<until;i++){
        const vol=(i<onset?ease(i/onset):1)*(a+slope*(i-first));
        L[i]*=vol;R[i]*=vol;
      }
    }
    if(amount)strokes[key].push(pickup(L,R,at,force));
  }
  function resonate(bus){
    if(!amount)return;
    const left=new Float64Array(force.length),right=left.slice(),x=force.slice();
    const pedalAt=pedal.findIndex(v=>v>0);
    for(let k=21;k<=108;k++) {
      const press=fingers[k][0]?.t??Infinity;
      const first=k>=stop?0:Math.floor(1000*Math.min(press,pedalAt<0?Infinity:pedalAt*.001));
      if(first>=ticks)continue;
      const {close}=contacts(k),scale=keyScale(k);
      const r=noise(660491+k*15323);
      x.set(force);
      for(const {first,y} of strokes[k])for(let i=0;i<y.length;i++)x[i+first]-=y[i];
      for(let j=1;j<=(k<42?10:5);j++){
        const f=scale.hz(j);if(f>4450)break;
        const high=k>=stop;
        const loss=.81+.00142*f+.19*j;
        const drive=amount*(high?8.5:2.61)*(1+.23*r())/j**.43;
        const phase=.4+1.96*r();
        const side=bound((k-60)*.009,-.32,.32)+.21*r();
        receiver(x,left,right,close,f,loss,drive,phase,side,first);
      }
    }
    for(let i=mid;i<n-mid;i++){
      let l=0,r=0;
      for(let j=(i-mid)%sub;j<win.length;j+=sub){
        const k=(i+mid-j)/sub;
        l+=left[k]*win[j];r+=right[k]*win[j];
      }
      bus[0][i]+=sub*l;bus[1][i]+=sub*r;
    }
  }
  return {plan,apply,resonate};
}
module.exports={dampers};

},

["../../composer/pianolab/action.cjs"]: function(module, exports, __scoreFile) {
'use strict';
const {rate,tau,ease,bound,noise,resonate}=__scoreFile("../../composer/pianolab/strings.cjs");

// Friction against wood, cloth and felt is impulsive and correlated within
// each action. The two channels receive unequal projections of a shared force.
function rub(L,R,at,amp,r,p,release){
  const stop=Math.min(L.length,at+Math.ceil((release?.14:.079)*rate));
  const a=Math.exp(-1/((release?.020:.009)*rate)),b=Math.exp(-1/((release?.006:.0019)*rate));
  let x=0,y=0,z=0,w=0,u=0,v=0,fast=1,slow=1;
  for(let i=at;i<stop;i++){
    const k=r()*amp*(slow-fast);
    slow*=a;fast*=b;
    x+=.48*(k-x);y+=.21*(x-y);z+=.121*(y-z);w+=.023*(z-w);
    const brush=.46*(x-y)+.68*(y-z)+1.09*(z-w);
    u+=.44*(brush-u);v+=.55*(u-v);
    L[i]+=(1-p)*(brush+.42*v);
    R[i]+=(1+p)*(.9*u+.5*brush);
  }
}

// Escapement and the hammer striking the string. Filtering one force into
// the body and a separate nearby air path keeps the wash tied to each blow.
function flight(L,R,at,e,amp,r,pan){
  const n=Math.min(L.length-at,Math.ceil(rate*.085));
  const pole=Math.exp(-1/(rate*(.0075+.007*(1-e.velocity))));
  const attack=Math.exp(-1/(rate*(.00084+.001*(1-e.velocity))));
  let a=1,b=1;
  let u=0,v=0,z=0,d=0,h=0,j=0,p=0,q=0;
  const cf=.48+.22*e.velocity+.055*r();
  const resonance=1.78*Math.cos(tau*(1850+460*r())/rate);
  const frequency=1.64*Math.cos(tau*(5350+940*r())/rate);
  for(let i=0;i<n;i++){
    const input=r()*amp*(a-b);
    a*=pole;b*=attack;
    u+=cf*(input-u);v+=.64*(u-v);z+=.21*(v-z);d+=.053*(z-d);
    const rough=v-z;
    const top=frequency*h-.77*j+rough;
    j=h;h=top;
    const m=resonance*p-.84*q+z-d;
    q=p;p=m;
    const strike=(.121*m+.59*rough+.21*top);
    L[at+i]+=(1-pan)*strike;
    R[at+i]+=(1+pan)*(.68*strike+.039*q+.23*(u-z)+.044*j);
  }
}
function mechanism(out,start,e,scale,r,level){
  const {high}=scale,amount=e.action??1;
  if(!amount)return;
  const pan=bound((e.pitch-59)*.008,-.32,.32);
  const loud=level*amount;
  const t0=Math.max(0,start-Math.round(rate*(.006+.008*(1-e.velocity))));
  rub(...out,t0,loud*(.49+.24*(1-e.velocity)),r,pan,false);
  flight(...out,start,e,loud*(.43+.35*e.velocity),r,pan);
  const hit=start+Math.round(rate*(.005+.002*r()));
  for(const [f,g,q] of [[97,.72,27],[139,.78,34],[218,.46,39],[323,.39,44],[476,.23,63],[712,.18,70],[1028,.12,94]]){
    const a=loud*(.106+.041*high)*g*(.8+.52*r());
    resonate(...out,f*(1+.009*r()),q,a,0,pan,.12*r(),hit);
  }
  const drop=Math.round(rate*(e.t+e.len+.009+.004*r()));
  const hand=amount*.0036*e.velocity**.71*(1+.18*r());
  rub(...out,drop,hand,r,pan,true);
  if(drop>=out[0].length)return;
  for(const [f,g,q] of [[104,.57,28],[168,.55,36],[243,.42,48],[371,.32,49],[827,.12,75]]){
    resonate(...out,f*(1+.01*r()),q,hand*.22*g*(1+.24*r()),0,pan,.21*r(),drop);
  }
}

// Impact travels across the plate before the stable harmonic motion arrives.
// The eigenfrequencies are fixed for the instrument, the residues depend on
// where the hammer hit. These short modes are also useful above the dampers.
function impact(L,R,e,level,scale){
  const pb=noise(121401),r=noise(Math.round(e.pitch)*49121);
  const {fundamental:f0,high}=scale;
  const pan=bound((e.pitch-55)*.006,-.25,.25);
  const strength=level*(.209+.081*high+.041*e.velocity);
  for(let i=0;i<80;i++){
    const f=69*2**((i+.32*pb())/11);
    const loss=9.7+f*.0078+5*pb();
    const arrival=pb()*Math.PI;
    const relation=.48+.52*Math.cos(Math.PI*f/f0)**4;
    const radiation=(.27+.72*ease((f-110)/330))/(1+(f/(3030+1200*e.velocity))**1.04);
    const amp=strength*relation*radiation*(.76+.6*r());
    resonate(L,R,f,loss,amp,arrival+1.4*r(),pan+.42*r(),r()*.53);
  }
}

// The short lengths beyond the playing bridge are never stopped by the
// damper. Their response is strongest near a harmonic of the sounding note.
function duplex(out,at,scale,e,level){
  const h=scale.fundamental,r=noise(21157+Math.round(e.pitch)*29097);
  const first=Math.ceil(1790/h),stride=Math.max(1,Math.round(440/h));
  const offset=at+Math.round(rate*.003);
  for(let j=first;j<first+stride*12;j+=stride){
    const f=scale.hz(j);
    if(f>12300)break;
    const a=level*(.012+.021*e.velocity)*(.8+.43*r())/(1+(f/5400)**1.2);
    const loss=15+f*.003+4*r();
    const side=.63*r();
    const delay=.65*r();
    resonate(...out,f*2**((18*r()+4)/1200),loss,a,0,side,delay,offset);
  }
}

// Short nonrepeating paths between the frame, the lid and the microphones.
// The sends use both channels. There is no room tail on the dry bus.
function lid(bus){
  const [l,r]=bus;
  const left=l.slice(),right=r.slice();
  const rand=noise(48733);
  for(let j=0;j<34;j++){
    const time=.00114+(j+.43*rand())*.000464;
    const gain=(rand()<0?-1:1)*(.174+.061*rand())*Math.exp(-time/.0087);
    const delay=Math.round(time*rate),other=delay+Math.round(29*rand());
    const qa=.5+.38*rand(),qb=.49+.38*rand();
    const flip=rand()<-.47?-1:1;
    let low=0,low2=0;
    const c=.82-.26*(time/.017);
    for(let i=0;i<l.length-Math.max(delay,other);i++){
      low+=c*(qa*left[i]+(1-qa)*right[i]-low);
      low2+=c*(qb*right[i]+(1-qb)*left[i]-low2);
      l[i+delay]+=gain*low;
      r[i+other]+=flip*gain*low2;
    }
  }
}
// The damper rail moves as one assembly when the sustain pedal is pressed.
// A low thud and a short felt brush end with the movement of the foot.
function pedalAction(bus,pedal,amount,time){
  let before=0;
  for(const [beat,depth] of pedal){
    const change=depth-before;
    before=depth;
    if(!change||!amount)continue;
    const t=Math.round(rate*time(beat));
    if(t<0||t>=bus[0].length)continue;
    const r=noise(7431+t);
    const soft=amount*Math.abs(change)**1.35*(change>0?.0023:.0036);
    rub(...bus,t,soft,r,.09*r(),true);
    const start=t+Math.round(rate*(.018+.003*r()));
    for(const [f,a] of [[66,.71],[119,.48],[157,.62],[248,.17],[339,.13]]){
      resonate(...bus,f*(1+.02*r()),22+5*r(),a*soft*(1+.11*r()),0,.1*r(),.08*r(),start);
    }
  }
}
module.exports={mechanism,impact,lid,duplex,pedalAction};

},

["../../composer/pianolab/concert.cjs"]: function(module, exports, __scoreFile) {
// A hammer voicing for an acoustic piano part. The shape and duration of
// the pressure at contact decide which modes survive the impact.
'use strict';
const {hammer,noise,bound,ease,rate,tau,doublet,resonate}=__scoreFile("../../composer/pianolab/strings.cjs");
function strike(e,scale,r){
  const {fundamental:f0,bass,high,hardness}=scale;
  const {modes,level}=hammer(e,scale,r);
  const v=e.velocity,soft=e.felt??.5;
  const force=bound(v+.33*(.5-soft));
  const contact=hardness*(.44*f0+378+1280*force**1.74+1620*force**5);
  const bridge=noise(34013+Math.round(e.pitch)*15183);
  // The strike spectrum is the combination of a finite compression
  // footprint, mobility of the bridge and the felt collision model.
  let power=0;
  for(const m of modes){
    const {f,n}=m;
    const patch=1/Math.sqrt(1+(f/contact)**4.1);
    const cutoff=1/Math.sqrt(1+(f/(2050+1930*force**2))**3.1);
    const coupling=(.32+.68*Math.min(1,(f/249)**1.03))*(.89+.16*bridge());
    const frequency=Math.max(1,f/f0),contactAtStrike=Math.sin(Math.PI*scale.position*n);
    const mobility=.71+.29*m.bridge.gain;
    const body=mobility*coupling*Math.hypot(.08,contactAtStrike)/Math.sin(Math.PI*scale.position);
    const wave=body/(frequency**(1.35+.12*high-.12*bass-.23*force));
    const transfer=Math.hypot(.86*wave,.48*coupling*m.a/level);
    const ring=ease((f0-189)/163)*(1-.24*high)*(1-ease((force-.56)/.4));
    const definition=.065+.068*force;
    const bright=n===2 ? 1-ring*.52 : n===1 ? 1+.22*ring : 1;
    const skirt=definition*mobility*Math.abs(contactAtStrike)/(frequency**.64)*
      ease((f-1090)/1710)/Math.sqrt(1+(f/(3460+1670*force))**7);
    m.a=Math.hypot(bright*patch*cutoff*transfer,skirt);
    power+=m.a*m.a;
  }
  // The hammers in the bottom register carry more mass. Softer strikes
  // travel proportionally less distance and excite less transverse motion.
  const present=ease((e.pitch-44)/24),lift=1-.19*high;
  const strength=.153*v**1.61*(.41+.59*present+.14*bass)*lift;
  for(const m of modes)m.a*=strength/Math.sqrt(power);
  return {modes,level:strength};
}
function radiate(L,R,e,scale,modes){
  const {fundamental:f0,spread,high}=scale;
  const board=noise(55173+Math.round(e.pitch)*79313);
  const pos=bound((e.pitch-64)*.026,-.81,.81);
  for(const m of modes){
    const {n,p,f,a,bridge}=m;
    const angle=board(),plane=board(),speed=board(),mix=board();
    if(n>7&&a<.000006)continue;
    const side=.31*pos+.84*bridge.side+.125*angle;
    // Distance and direction change across the vibrating soundboard.
    const dt=.00036*pos+.00029*speed+.00012*plane;
    const delay=dt*f*Math.PI+.91*bridge.delay;
    const neck=1+angle*.103;
    const slow=(.21+.000595*f0+.16*(f/1060)**1.11+.040*(n-1)**.94)*neck;
    const loss=(.93+.00228*f0+.69*(f/900)**1.28+.11*(n-1)**1.09)*neck*bridge.load;
    const b=spread*(.31+.00291*f**.96)*(1+.28*speed);
    const z=(.61+.00093*f)*(.95+.21*plane);
    const pair=e.pitch<31||n>14?[[loss,z*.45,1,0]]:doublet(loss,slow,z,b);
    for(const [decay,off,re,im] of pair){
      resonate(L,R,f+off/tau,decay,.83*a*Math.hypot(re,im),p+Math.atan2(im,re),side,delay);
    }
    // Horizontal movement emerges through a slower and differently
    // directed bridge admittance after the vertical mode dies away.
    if(n<=17){
      const ortho=f*(1-.00019-.00043*mix);
      resonate(L,R,ortho,slow,a*(.26+.057*plane),p+.96+.89*angle,
        side*.48-.13*mix,delay*.75+.73*plane);
    }
    if(n<=9){
      const short=6.8+.32*n+2.2*high;
      const amount=a*(.119+.082*e.velocity);
      resonate(L,R,f*(.996+.0021*mix),short,amount,p+1.31*plane,side-.22*angle,delay+.65*mix);
      resonate(L,R,f*(1.003+.002*angle),short*.87,amount*.9,p+1.62*mix,side+.18*plane,delay-.57*speed);
    }
  }
}
// Contact reaches the near and far faces of the soundboard at different
// times. A soft spreading front avoids the enormous initial click produced
// by treating every partial as a newly plucked string.
function travel(L,R,e,scale){
  const cutoff=1440+2250*e.velocity**2+1.19*scale.fundamental;
  const a=1-Math.exp(-tau*cutoff/rate);
  for(const x of [L,R]){
    let u=0,v=0;
    for(let i=0;i<x.length;i++){u+=a*(x[i]-u);v+=a*(u-v);x[i]=v}
  }
}
module.exports={strike,radiate,travel};

},

["pressure.cjs"]: function(module, exports, __scoreFile) {
'use strict';
// Cavity drums, a struck low string, air and a wide bowed electronic chord.
// All envelopes and modes use the event's physical time and tuning.
const {sin,cos,exp,PI,min,max,sqrt}=Math;
const TW=2*PI;
module.exports={name:'pressure',play(events,I,{duration,params}){
 const y=I.stereo(duration),sr=48000;
 for(const e of events){
   const f=440*2**((e.pitch-69)/12),k=TW*f,v=e.velocity,r=I.noise(e.seed),offset=Math.round(sr*e.t);
   const p=params.voice,d=e.len,stop=min(y[0].length-offset,Math.ceil(d*sr));
   const width=e.wide||1,where=e.where||0;
   let a=0,b=0,c=0,j=0,u=0,h=0;
   for(let i=0;i<stop;i++){
    const t=i/sr,x=t/d;
    let L=0,R=0;
    if(p==='hide'){
      const flex=k*(t+.006*(1-exp(-t/.031))+.0048*(1-exp(-t/.0026)));
      a+=.136*(r()-a);b+=.032*(a-b);
      const body=sin(flex)+.56*sin(flex*1.521+.46)*exp(-6*t)+.35*sin(flex*2.087-.28)*exp(-7*t)+.26*sin(flex*2.913)*exp(-10*t)+.174*sin(flex*3.646+.35)*exp(-16*t)+.136*sin(flex*5.313)*exp(-28*t);
      const strike=(a-b)*(2.4*exp(-19*t)+3.6*exp(-167*t))+.17*r()*exp(-121*t);
      const m=.192*v*min(1,t/.0011)*exp(-3.85*x)*min(1,(1-x)*17)*(body+strike);
      L=m*sqrt(1-where);R=m*sqrt(1+where);
    }else if(p==='floor'){
      const bend=k*(t+.0055*(1-exp(-t/.006)));
      const m=.151*v*(1-exp(-t/.008))*min(1,(1-x)*5.45)*exp(-1.36*x)
        *(sin(bend)+.28*sin(bend*2)*exp(-1.4*x)+.175*sin(bend*3)*exp(-2.2*x));
      L=R=m;
    }else if(p==='air'){
      const value=e.rise?x:1-x,cut=.017+.43*value**2;
      a+=cut*(r()-a);b+=cut*(r()-b);c+=.022*(a-c);j+=.022*(b-j);
      u+=.0052*(c-u);h+=.0052*(j-h);
      const m=.096*v*value**2.5*min(1,t/.009,(d-t)/.014);
      L=m*((a-c)+3.6*(c-u));R=m*((b-j)+3.6*(j-h));
    }else if(p==='halo'){
      const m=.06*v*(1-exp(-t/(e.attack||.12)))*min(1,(1-x)*3.9);
      const q=k*t+.047*sin(12.1*t);
      const bell=z=>sin(z)+.47*sin(2*z+.46*sin(z))+.21*sin(3*z+.9)+.125*sin(5*z)+.053*sin(7*z);
      L=m*(bell(q*.9974)+bell(q*1.0015+.54)+.5*bell(q*.501));
      R=m*(bell(q*1.0029)+bell(q*.9985-.31)+.5*bell(q*.499));
    }else if(p==='snap'){
      a+=.63*(r()-a);b+=.116*(a-b);c+=.17*(r()-c);j+=.029*(c-j);
      const m=.085*v**1.4*exp(-6*x)*min(1,t/.001,(d-t)/.009);
      L=m*((a-b)*.69+(c-j)*1.6+.81*sin(k*t*1.027)*exp(-15*x))*sqrt(1-where);
      R=m*((a-b)*.57+(c-j)*1.63+.8*sin(k*t)*exp(-15*x))*sqrt(1+where);
    }
    y[0][i+offset]+=L;y[1][i+offset]+=R;
   }
 }
 return y;
}};

}
});
