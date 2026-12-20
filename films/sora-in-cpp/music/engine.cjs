// Synthesis engine for Node and the offline score editor.
// Browser entry point
'use strict';const bundle=[];
bundle[3]=(()=>{const module={exports:{}};
// Sound from Code. Plain JavaScript for Node or a browser worker. No recorded audio.
// All times in seconds except the score, which uses beats. Pitch is in MIDI semitones.
'use strict';
const Instrument = (() => {
const SR = 48000, TAU=2*Math.PI;
const clip=(x,lo=0,hi=1)=>Math.max(lo,Math.min(hi,x));
const lerp=(a,b,u)=>a+(b-a)*u;
function ease(x){ x=clip(x); return x*x*(3-2*x); }
const rise=(t,a,b)=>ease((t-a)/(b-a));
const arch=(t,a,b,c,d)=>rise(t,a,b)*(1-rise(t,c,d));
const hz=p=>440*2**((p-69)/12);
const sec=t=>Math.round(t*SR);
function noise(seed){
  let state=seed>>>0 || 451;
  return ()=>{state^=state<<13;state^=state>>>17;state^=state<<5;return (state>>>0)/2147483648-1};
}
function namespaced(seed,stream){return (Math.imul(0x9e3779b1,stream+1) ^ seed)>>>0}
function samples(duration){return new Float64Array(sec(duration))}
function add(out, signal, start=0, gain=1){
  const j=sec(start), n=Math.min(signal.length,out.length-j);
  for(let i=Math.max(0,-j);i<n;i++)out[i+j]+=gain*signal[i];
  return out;
}
function stereo(seconds){return [samples(seconds),samples(seconds)]}
function pan(out,signal,time,gain,position){
  add(out[0],signal,time,gain*Math.sqrt(1-position));
  add(out[1],signal,time,gain*Math.sqrt(1+position));
}
function wav(bus){
  let ch=bus.length,n=bus[0].length,buf=new ArrayBuffer(44+2*n*ch),view=new DataView(buf);
  function text(i,str){for(let c of str)view.setUint8(i++,c.charCodeAt(0))}
  const d=(i,x)=>view.setUint32(i,x,true), w=(i,x)=>view.setUint16(i,x,true);
  text(0,'RIFF');d(4,buf.byteLength-8);text(8,'WAVEfmt ');d(16,16);w(20,1);w(22,ch);d(24,SR);
  d(28,SR*2*ch);w(32,2*ch);w(34,16);text(36,'data');d(40,buf.byteLength-44);
  let k=44;
  for(let i=0;i<n;i++)for(let c=0;c<ch;c++){
    const x=bus[c][i];
    if(!Number.isFinite(x))throw Error('Non-finite sample at '+i);
    view.setInt16(k,Math.round(32767*clip(x,-1,1)),true);k+=2;
  }
  return new Uint8Array(buf);
}
// A small pronunciation lexicon. Each entry describes an onset, a vowel trajectory
// and a release. Underscore means silence. Movement, duration and pitch come later.
const words={
  stay:'st EY _',wait:'w EY t',with:'w IH th',me:'m IY _',see:'s IY _',say:'s EY _',
  you:'y UW _',i:'_ AY _',we:'w IY _',my:'m AY _',home:'h OW m',come:'k AH m',
  no:'n OW _',go:'g OW _',let:'l EH t',so:'s OW _',slow:'sl OW _',low:'l OW _',
  fly:'fl AY _',high:'h AY _',how:'h AW _',your:'y OR _',now:'n AW _',free:'fr IY _',
  sing:'s IH ng',the:'dh UH _',and:'_ AE nd',in:'_ IH n',on:'_ AA n',us:'_ AH s',
  to:'t UW _',too:'t UW _',for:'f OR _',one:'w AH n',run:'r AH n',still:'st IH l',
  from:'fr AH m',far:'f AR _',hear:'h IR _',hold:'h OW ld',love:'l AH v',be:'b IY _',
  miss:'m IH s',out:'_ AW t',leave:'l IY v',time:'t AY m',shine:'sh AY n',light:'l AY t',
  moon:'m UW n',night:'n AY t',all:'_ AWL l',fall:'f AWL l',rain:'r EY n',can:'k AE n',
  move:'m UW v',find:'f AY nd',make:'m EY k',new:'n UW _',way:'w EY _',day:'d EY _',
  take:'t EY k',yes:'y EH s',as:'_ AE z',here:'h IR _',warm:'w OR m',sun:'s AH n',
  when:'w EH n',snow:'sn OW _',feel:'f IY l',blue:'bl UW _',please:'pl IY z',
  why:'w AY _',hand:'h AE nd',goes:'g OW z',last:'l AE st',call:'k AWL l',wake:'w EY k',waves:'w EY vz',
  a:'_ UH _',oh:'_ OW _',ah:'_ AA _',oo:'_ UW _',ee:'_ IY _',la:'l AA _',hmm:'_ M _'
};
// Approximate resonance targets in Hz and a level trim. No measured speech frames.
const F={
  AA:[764,1190,2540,3420,4390,1.03], AE:[680,1710,2520,3370,4390,.94],
  AH:[648,1255,2510,3330,4330,1.02], EH:[598,1785,2555,3380,4400,1.04],
  EH2:[488,2010,2630,3440,4430,1.04], IH:[418,1940,2640,3420,4430,1.16],
  IY:[300,2330,2950,3560,4500,1.39], OH:[481,903,2440,3320,4290,1.05],
  AWL:[580,910,2520,3370,4340,1.04], UW:[336,765,2250,3290,4290,1.32],
  UH:[464,1370,2410,3400,4310,1.13], R:[420,1260,1640,3260,4190,.87],
  L:[357,1250,2710,3560,4250,1.00], W:[294,656,2130,3040,4100,1.16],
  Y:[272,2430,3030,3570,4450,1.15], M:[260,910,2100,3280,4340,1.13],
  N:[297,1600,2380,3240,4420,1.08], NG:[310,1850,2250,3330,4450,1.18],
  D:[407,1770,2520,3480,4370,.9], B:[314,990,2250,3290,4300,.9],
  K:[399,1690,2180,3180,4110,.92]
};
const glide={AY:['AA','IH',.23],EY:['EH2','IY',.37],AW:['AA','UW',.25],OW:['OH','UW',.48],
             OR:['AWL','R',.24],IR:['IH','R',.21],AR:['AA','R',.21]};
const phoneNames={AA:'ah',AE:'a',AH:'uh',EH:'eh',IH:'ih',IY:'ee',EY:'ay',AW:'ow',AY:'eye',OW:'oh',UW:'oo',UH:'uh',AWL:'aw',OR:'or',AR:'ar',IR:'ear',M:'m'};
const lengths={st:.176,s:.129,z:.096,sh:.132,th:.083,dh:.100,v:.116,f:.098,r:.099,l:.115,y:.072,
  n:.085,ng:.095,m:.133,w:.122,h:.083,b:.076,t:.082,d:.068,g:.111,k:.098,p:.073,_:0};
const parts=code=>code==='_'?[]:code.match(/sh|th|dh|ng|./g);
function splitPhones(code,final){
  const phones=parts(code);
  return phones.map((key,j)=>{
    let duration=lengths[key];
    if(duration==null)throw Error('Unknown consonant '+key);
    if(phones.length>1)duration*=.82;
    if(final && 'tdkpbg'.includes(key))duration*=key==='d'?1.43:1.03;
    return {key,duration}
  });
}
const basicScore={
  seed:731, bpm:84, transpose:0, words:'stay with me',
  notes:[[60,1],[64,1],[62,.75],[60,2.1]], groups:[2,1,1],
  expression:.88, air:.28, fracture:0, scale:1.04, intensity:.69, vibrato:1
};
// A vowel lands on the nominal beat. Initial consonants are sung before it.
// A change of tempo stretches the vowels first. Consonants have their own time budget.
function plan(options={}){
  const s={...basicScore,...options};
  const lexicon=s.lexicon?{...words,...s.lexicon}:words;
  if(!(s.bpm>=32&&s.bpm<=212))throw Error('Tempo out of range');
  const beat=60/s.bpm, text=s.words.toLowerCase().trim().split(/\s+/);
  let ts=.26, notes=s.notes.map(([key,len])=>{
    if(!(len>=.125&&len<=24&&key+s.transpose>=28&&key+s.transpose<=86))throw Error('Bad note');
    const n={p:key+s.transpose,start:ts,dur:len*beat};ts+=n.dur;return n;
  });
  if(text.length!==s.groups.length||s.groups.reduce((a,b)=>a+b,0)!==notes.length||s.groups.some(n=>!Number.isInteger(n)||n<1))throw Error('Each syllable must have notes');
  const syll=[],events=[];
  let index=0;
  for(let j=0;j<text.length;j++){
    const word=text[j];
    if(!Object.hasOwn(lexicon,word))throw Error('No pronunciation for '+word);
    const [head,vowel,end]=lexicon[word].trim().split(/\s+/);
    if(!head||!end||!(Object.hasOwn(F,vowel)||Object.hasOwn(glide,vowel)))throw Error('Check the three phonetic fields for '+word);
    const start=notes[index].start;
    index+=s.groups[j];
    const stop=notes[index]?.start??ts;
    const onset=splitPhones(head,false),coda=splitPhones(end,true);
    syll.push({word,vowel,start,stop,onset,coda});
  }
  for(let j=0;j<syll.length;j++){
    const a=syll[j],b=syll[j+1];
    const gap=a.stop-a.start;
    const joint=[...a.coda,...(b?.onset||[])];
    const duration=joint.reduce((sum,d)=>sum+d.duration,0);
    const factor=duration?Math.min(1,.56*gap/duration):1;
    for(const d of joint)d.duration*=factor;
  }
  for(const a of syll){
    a.begin=a.start-a.onset.reduce((v,d)=>v+d.duration,0);
  }
  for(let i=0;i<syll.length;i++){
    const a=syll[i],next=syll[i+1];
    const end=(next?.begin??ts);
    a.end=end-a.coda.reduce((v,d)=>v+d.duration,0);
    const emit=(cs,start)=>{
      for(const c of cs){events.push({key:c.key,start,end:start+c.duration,word:a.word,type:'consonant'});start+=c.duration}
    };
    emit(a.onset,a.begin);
    events.push({key:a.vowel,start:a.start,end:a.end,word:a.word,type:'vowel'});
    emit(a.coda,a.end);
  }
  return {s,notes,syll,events,ts,duration:ts+.30};
}
// Target resonance tracks, voicing, oral turbulence, nasal coupling. Overlap
// neighboring gestures to stop the vocal tract teleporting at a phone boundary.
function gesture(ev,t,prev,next){
  const {key,start,end,type}=ev,span=end-start,q=clip((t-start)/span);
  const g={mouth:null,gain:1,breath:0,nasal:0,source:0,turb:0,voice:1};
  if(type==='vowel'){
    const path=glide[key];
    if(path){
      const w=rise(t,end-Math.min(span*.54,path[2]),end-Math.min(span*.075,.062));
      g.mouth=F[path[0]].map((v,j)=>lerp(v,F[path[1]][j],w));
    }else g.mouth=F[key];
    if(key==='M')g.nasal=.95;
    return g;
  }
  const atEnd=prev && prev.word===ev.word && prev.type==='vowel';
  let neighbor=atEnd?prev:next;
  if(!neighbor||neighbor.type!=='vowel')neighbor=prev?.type==='vowel'?prev:null;
  const near=neighbor?.key;
  const base=F[glide[near]?.[atEnd?1:0]??near]||F.UH;
  switch(key){
    case 'l': case 'r': case 'w': case 'y':
      g.mouth=F[key.toUpperCase()];g.gain=key==='w'?.57:.69;break;
    case 'm':case 'n':case 'ng':
      g.mouth=F[key.toUpperCase()];g.nasal=1;g.gain=.92-.14*rise(q,.72,.97);break;
    case 's':case 'z':case 'sh':
      g.mouth=base;g.gain=key==='z'?.27:0;g.voice=g.gain;
      g.source=key==='sh'?3350:6280;g.turb=(key==='sh'?.60:key==='s'?.52:.42)*(.78+.22*Math.sin(Math.PI*q));break;
    case 'th': case 'dh': case 'v': case 'f':
      g.mouth=base;g.gain=key==='dh'||key==='v'?.52:.038;g.source=key==='v'?1750:key==='f'?3900:4760;
      // Interdental fricatives have diffuse noise rather than an S-like whistle.
      g.turb=({v:.95,dh:.11,f:.42,th:.108})[key];
      if(key==='th'||key==='dh'){
        const voiced=key==='dh';
        g.source=voiced?2610:2970;
        g.gain=voiced?.57:.23;
        g.voice=voiced?.86:.62;
        g.turb=voiced?.31:.267*(.68+.42*Math.sin(q*Math.PI));
        g.breath=voiced?.18:.39;
      }
      if(key==='v')g.mouth=F.B;
      if(key==='th'||key==='dh')g.mouth=key==='dh'?[308,1675,2420,3330,4310,.86]:F.D;
      break;
    case 'h':g.mouth=base;g.breath=.85;g.voice=.035+.21*rise(q,.6,1);g.gain=.87;break;
    default:{
      const voiced='bdg'.includes(key),labial='bp'.includes(key),dental='dt'.includes(key);
      g.mouth=labial?F.B:dental?F.D:F.K;
      if(key==='g'&&base[1]<1460)g.mouth=[300,1340,2110,3260,4170,1.03];
      g.voice=voiced?.73:.002;g.gain=voiced?.31:.18;g.nasal=voiced?.77:0;
      // A final alveolar release needs time to sound before the closing fade.
      const releasedD=key==='d' && (!next || next.word!==ev.word);
      const after=t-(start+span*(releasedD?.46:voiced?.71:.51));
      g.source=labial?1660:releasedD?3770:dental?5310:2160;
      const kburst=labial?1.55:dental?.76:2.6;
      if(key==='g')g.source=base[1]<1450?1430:2060;
      g.turb=(voiced?.98:1.08)*kburst*rise(after,0,.002)*Math.exp(-Math.max(0,after)/.014);
      g.breath=voiced?.15:1.23*rise(after,0,.007);
      if(releasedD){
        g.turb*=1.71;
        g.nasal*=1-rise(after,-.005,.008);
        g.gain*=.84+.50*arch(after,-.008,.005,.011,.032);
        g.breath+=.67*arch(after,-.001,.005,.013,.031);
      }
      if(key==='g'){
        g.turb*=1.40;
        g.breath+=.49*arch(after,-.003,.001,.004,.021);
        g.gain*=.48+.52*rise(q,.56,.86);g.voice+=.19*rise(q,.68,.81);
      }
    }
  }
  return g;
}
function emission(evts,idx,t){
  let g=gesture(evts[idx],t,evts[idx-1],evts[idx+1]);
  let i=(t-evts[idx].start < evts[idx].end-t)?idx-1:idx;
  if(i>=0&&i<evts.length-1){
    const a=evts[i],b=evts[i+1];
    const quick=/^(?:m|ng|n|b|d|k|p|g|t|s|z|sh|f|th)$/.test(a.key)||/^(?:b|d|k|p|g|t|s|z|sh|f|th)$/.test(b.key);
    const width=Math.min(.45*(a.end-a.start),.45*(b.end-b.start),quick?.014:.054);
    const delta=t-b.start;
    if(Math.abs(delta)<width){
      const x=gesture(a,t,evts[i-1],b),y=gesture(b,t,a,evts[i+2]),w=ease(.5+.5*delta/width);
      g.mouth=x.mouth.map((v,k)=>lerp(v,y.mouth[k],w));
      for(const k of ['gain','breath','nasal','turb','voice'])g[k]=lerp(x[k],y[k],w);
      g.source=x.source&&y.source?lerp(x.source,y.source,w):x.source||y.source;
    }
  }
  return g;
}
// The same score can be delivered straight, phrased or with a brief loss of
// vocal-fold closure. Keep that last event local to the final sustained vowel.
function performing(p){
  const {s,notes,syll,events,ts}=p,x=s.expression,soft=s.air,base=s.intensity;
  const frame=.001, blocks=Math.ceil(p.duration/frame)+1;
  const phaseNoise=noise(namespaced(s.seed,1)), phi=phaseNoise()*Math.PI, rate=5.04+.14*phaseNoise();
  const cues=[];
  let ni=0,ei=0,wi=0;
  const last=syll.at(-1), dip=lerp(last.start,last.end,.47),width=Math.min(.165,(last.end-last.start)*.28);
  for(let j=0;j<blocks;j++){
    const t=j*frame;
    while(ni+1<notes.length && notes[ni+1].start<t)ni++;
    while(ei+1<events.length && events[ei].end<t)ei++;
    while(wi+1<syll.length && syll[wi+1].begin<t)wi++;
    const n=notes[ni],a=syll[wi], g=emission(events,ei,t);
    let p0=n.p;
    for(const k of [ni,ni+1]){
      const cur=notes[k],pre=notes[k-1];
      if(!pre||!cur)continue;
      const gap=cur.p-pre.p, w=Math.min(.42*pre.dur,.38*cur.dur,.008+x*(.102+.018*Math.abs(gap)));
      const dt=t-cur.start;
      // A sung transition anticipates the new beat, then settles.
      if(dt>=-.6*w&&dt<=.4*w)p0=pre.p+gap*rise(dt,-.6*w,.4*w);
      p0+=x*Math.sign(gap)*.226*arch(dt,.008,.068,.073,.156);
    }
    const bend=s.fracture*arch(t,dip-width,dip-.24*width,dip,dip+width);
    const progress=clip((t-a.start)/(a.end-a.start));
    const since=Math.max(0,t-n.start);
    const vibrato=rise(since,.138,.49)*(1-rise(t,n.start+n.dur-.150,n.start+n.dur-.011))
      *(1.04+.15*Math.sin(7*t+phi));
    const offset=.064*Math.sin(t*14.61+phi)+.029*Math.sin(27.88*t-phi)+.081*Math.sin(4.52*t+phi);
    const pitch=p0+x*(offset+.178*s.vibrato*vibrato*Math.sin(TAU*rate*t+.26*Math.sin(7.17*t)+phi)
      -1.67*(1-rise(t,notes[0].start-.054,notes[0].start+.144))-1.55*rise(t,ts-.180,ts-.025))
      +bend*(.67+.16*Math.sin(167*t));
    const phrasing=.78+.29*Math.sin(progress*2.85)+.085*Math.sin(4.19*t-1.7)+.035*(p0-60)
      -.25*rise(progress,.69,1)+.121*Math.sin(t*7.25+phi)-.051*Math.sin(16.22*t);
    const force=clip(base*lerp(1,phrasing,x),.12,1);
    const amp=windowEnv(t,events[0].start,ts,events.at(-1).type==='consonant',x);
    const sh=progress*2-1;
    const size=s.scale*(1+x*(.006*Math.sin(9*t+phi)+.008*Math.sin(12.36*t-phi)+.011*sh-.019*(force-.5)));
    const form=g.mouth.map((v,k)=>k===5?v:v*size);
    const opening=arch(progress,0,.22,.65,1.0);
    form[0]+=x*(22*opening+17*Math.sin(3.4*t)+41*(force-.6));
    form[1]+=x*(34*Math.cos(4.0*t+.8)+25*sh);
    const heart=x*Math.sin(2*Math.PI*1.173*t+phi);
    const flutter=Math.sin(7.07*t+phi)*.33+Math.sin(9.43*t-phi*.7)*.24+Math.cos(16.99*t-phi*.3)*.14;
    form[0]+=x*(23*flutter+18*Math.sin(6.2*t));
    form[1]+=x*(67*flutter+30*Math.sin(7.2*t));
    form[2]+=x*(89*flutter-53*Math.sin(4.5*t));
    form[3]+=x*(94*flutter+47*Math.cos(8.7*t));
    const afterM=a.onset.at(-1)?.key==='m'?arch(t,a.start-.024,a.start+.008,a.start+.027,a.start+.084):0;
    form[1]-=afterM*345;
    g.nasal=clip(g.nasal+afterM*.37);
    // Place-of-articulation cues continue into the vowel, especially after a stop.
    const head=a.onset.at(-1)?.key, tail=a.coda[0]?.key;
    if(events[ei].type==='vowel'){
      const color=(c,weight)=>{
        if(!c||weight<=0)return;
        const limit=({k:F.K,g:(form[1]<1450?[294,1350,2170]:F.K),d:F.D,t:F.D,b:F.B,p:F.B,v:F.B,l:F.L,w:F.W,y:F.Y,th:F.D,dh:F.D})[c];
        if(limit){
          form[0]=lerp(form[0],limit[0],weight*.79);
          form[1]=lerp(form[1],limit[1],weight*.93);
          form[2]=lerp(form[2],limit[2],weight*.75);
        }
      };
      const width=Math.min((a.end-a.start)*.36,.078);
      color(head,1-rise(t,a.start-.008,a.start+(head==='g'?.66:1)*width));
      color(tail,rise(t,a.end-width,a.end+.009));
      if(head)g.gain*=1-(head==='g'?.06:.24)*(1-rise(t,a.start,a.start+.050));
      if(tail)g.gain*=1-.31*rise(t,a.end-width,a.end);
      if(a===last&&tail)g.gain*=1-.29*x*rise(t,a.end-.21,a.end);
    }
    g.gain*=1+.055*heart+.035*x*Math.sin(21*t+phi);
    if(events[ei].type==='vowel'){
      g.gain*=1+x*(.09*Math.sin(5.7*t+.27)-.085+.09*Math.sin(progress*3.14));
      if(a===syll[0]&&notes.length>1&&a.end>notes[1].start){
        const leg=notes[1]?.start??a.end;
        g.gain*=1-.22*x*arch(t,leg-.136,leg-.018,leg+.009,leg+.132);
      }
      if(a===last){
        g.gain*=1-x*.28*rise(progress,.55,1);
        g.breath+=x*.33*rise(progress,.57,.985);
      }
      g.gain*=1+.074*x*Math.sin(6.2*t+phi);
      g.breath+=x*.19*(1-rise(t,a.start,a.start+.111));
    }

    // Open the lowest resonance out of the way as the top of the range approaches.
    form[0]=Math.max(form[0],hz(pitch)*1.053);
    cues.push({t,pitch,force,bend,amp,form,phone:events[ei].key,word:a.word,
      magnitude:g.gain*form[5]*(.62+.53*force)*amp*(1-.54*bend),

      source:g.source||5100,turb:g.turb*amp,voice:g.voice, nasal:g.nasal,
      air:soft+.63*(1-force)+.93*bend+1.8*g.breath+.05*x*(1-vibrato)});
  }
  return cues;
}
function windowEnv(t,start,end,consonant,x){
  const front=lerp(.013,.046,x),back=consonant?.055:lerp(.059,.287,x);
  return arch(t,start,start+front,end-back,end+.012);
}
class Resonator{
  constructor(){this.x=0;this.y=0;this.a=0;this.b=0;this.g=0}
  set(f,w){
    const r=Math.exp(-Math.PI*w/SR);
    this.a=2*r*Math.cos(TAU*f/SR); this.b=-r*r; this.g=1-this.a-this.b;
  }
  tick(input){
    const z=this.g*input+this.a*this.y+this.b*this.x;
    this.x=this.y; this.y=z; return z;
  }
}
// Analytic differentiated airflow pulse. Set the peak and end of the open
// phase, then solve its integral so the returning flow reaches zero at closure.
const pulses=[];
function pulseShape(tension){
  const id=Math.round(clip(tension)*320);
  if(pulses[id])return pulses[id];
  const a=id/320, e=.764-.31*a, p=e/(1.48-.245*a), w=Math.PI/p;
  const time=.081-.071*a, tail=Math.exp((e-1)/time);
  const area=(time*(1-tail)-tail*(1-e))/(1-tail);
  const sin=Math.sin(w*e),cos=Math.cos(w*e);
  // Unit negative peak at e, positive area equal to one.
  let lo=-3,hi=26;
  for(let i=0;i<32;i++){
    const b=(lo+hi)/2;
    const before=-(b*sin-w*cos+w*Math.exp(-b*e))/(sin*(b*b+w*w));
    if(before>area)lo=b;else hi=b;
  }
  const b=(lo+hi)/2;
  const k=(b*b+w*w)/(w*(1+Math.exp(b*p)));
  const scale=k*Math.exp(b*e)*sin/(1-tail);
  return pulses[id]={b,e,w,p,k,time,tail,scale};
}
function sing(p,mode='voice'){
  const {s}=p,frames=performing(p),out=samples(p.duration);
  const turbulence=noise(namespaced(s.seed,2)), jitter=noise(namespaced(s.seed,3));
  const tract=Array.from({length:5},()=>new Resonator()), hiss=new Resonator();
  const widths=[116,130,162,180,254];
  const ring=new Resonator(),second=new Resonator(),upper=new Resonator(),nasalBand=new Resonator();
  let lastWind=0,lipAir=0,airHP=0,airPrev=0;
  const nasalFront=new Resonator(),nasalRear=new Resonator();
  nasalBand.set(280,111);nasalFront.set(1150,180);nasalRear.set(2310,250);
  let phase=0,period=1,level=1,wind=0,nasal=0,lastHiss=0,high=0,old=0;
  let amplitude=1, pulse=pulseShape(.42);
  for(let f=0,i=0;i<out.length;f++){
    const g=frames[f],h=frames[f+1];
    const pitch=hz(g.pitch), delta=(hz(h.pitch)-pitch)/48;

    for(let k=0;k<5;k++)tract[k].set(g.form[k],widths[k]*(1+.45*g.air+.09*g.bend-.17*g.force+.11*s.expression*Math.sin(12.85*g.t+k)));
    hiss.set(g.source,g.source*.48);
    ring.set(g.form[2],182+62*g.air);
    second.set(g.form[1],135+45*g.air);
    upper.set(g.form[3],244+48*g.air);
    for(let j=0;j<48&&i<out.length;j++,i++){
      const u=j/48,deltaP=(pitch+j*delta)/SR;
      phase+=period*deltaP;
      if(phase>=1){
        phase-=1;
        period=1+jitter()*(s.expression*.0054+.096*g.bend);
        level=1+jitter()*(s.expression*.079+.52*g.bend);
        pulse=pulseShape((.331+.73*g.force-.41*g.air+.042*Math.sin(28*g.t))*g.voice+
          .022*s.expression*jitter()+.23*g.bend);
      }
      const open=phase<pulse.p?.5-.5*Math.cos(Math.PI*phase/pulse.p):
          phase<pulse.e?.5+.5*Math.cos(Math.PI*(phase-pulse.p)/(pulse.e-pulse.p)):0;
      const gas=level*(phase<pulse.e?
        pulse.k*Math.exp(pulse.b*phase)*Math.sin(pulse.w*phase):
        pulse.scale*(Math.exp((pulse.e-phase)/pulse.time)-pulse.tail));
      const r=turbulence();
      wind=.72*wind+.28*r;
      const air=wind*(open+.27)*7.14*lerp(g.air,h.air,u);
      const src=gas*lerp(g.voice,h.voice,u)+air;
      airHP=.91*(airHP+r-lastWind);lastWind=r;
      lipAir+=.46*(airHP-lipAir);
      const rasp=(.12+g.air*1.01)*lipAir*(.14+.95*open);
      const bright=(src+.96*rasp)-airPrev;airPrev=src+.96*rasp;
      const highForm=ring.tick(bright),midForm=second.tick(bright),topForm=upper.tick(bright);
      let v=src;
      for(let k=0;k<5;k++)v=tract[k].tick(v);
      nasal+=.027*(v-nasal);
      const oral=(midForm*1.21-highForm*.97+topForm*.58)*(.73+.30*g.force);
      v+=oral*clip((g.form[1]-720)/555,.73,1.18);
      const hum=nasalBand.tick(src)+nasalFront.tick(bright)*.63+nasalRear.tick(bright)*.24;
      v=lerp(v,nasal*.45+hum*.57,lerp(g.nasal,h.nasal,u));
      const filtered=hiss.tick(r);
      const friction=(filtered-lastHiss)*9.1*lerp(g.turb,h.turb,u);
      lastHiss=filtered;
      const gain=lerp(g.magnitude,h.magnitude,u);
      let sound=v*gain+friction+(.75*gain)*(rasp);
      if(mode==='source')sound=src*gain*4.4;
      if(mode==='consonants')sound=friction;
      high=sound-old+.997*high; old=sound;
      amplitude=.9994*amplitude+.0006*high*high;
      const comp=1/Math.sqrt(1+amplitude*.0038);
      out[i]=.012*high*comp;
    }
  }
  return out;
}
return {SR,clip,rise,arch,hz,sec,noise,samples,stereo,pan,add,wav,basicScore,plan,words,phoneNames,performing,sing};
})();
if(typeof module!=='undefined')module.exports=Instrument;

return module.exports})();
bundle[4]=(()=>{const module={exports:{}};
// Two-edge glottal oscillator with inertial airflow and source-loading resonances.
// Usage: Folds.sing(plan, Instrument.performing(plan)). No samples or fitted weights.
const Folds=(()=>{
'use strict';
const sr=48000, tau=2*Math.PI;
const clamp=(v,a=0,b=1)=>Math.min(b, Math.max(a,v));
const lerp=(a,b,t)=>a+(b-a)*t;
const hz=midi=>440*2**((midi-69)/12);
function random(seed,n){
  let x=Math.imul(n+1,0x9e3779b1)^seed;
  return ()=>{x^=x<<13;x^=x>>>17;x^=x<<5;return (x>>>0)/2147483648-1};
}
class Resonance {
  constructor(){this.x=this.y=this.p=this.q=0}
  set(freq,width){
    const r=Math.exp(-Math.PI*width/sr);
    this.a=2*r*Math.cos(tau*freq/sr);this.b=-r*r;
    this.dc=1-this.a-this.b;this.band=.5*(1+this.b);
  }
  tick(s){
    const z=this.dc*s+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=z;return z;
  }
  pressure(s){
    const z=this.band*(s-this.q)+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=z;this.q=this.p;this.p=s;return z;
  }
}
function aperture(a,b,k){
  // Smooth lesser opening of the lower and upper margins. The two surfaces
  // differ by a small phase delay. Negative displacement indicates contact.
  const v=.5*(a+b-Math.sqrt((a-b)**2+k*k));
  return .5*(v+Math.sqrt(v*v+k*k));
}
function sing(p,frames,opts={}){
  const {s}=p;
  const {airiness=.92,contact=.63,loading=.63,opening=-.095,widths=1.09,skew=1.22,shimmer=1,
    projection=1.1,tone=.88,level=1.08,edge=1.33,spill=.21,airOral=.88,noiseLevel=1,
    mode='voice',express=.84,adduct=.88,breathFloor=.15,murmur=1.34,output=1.1,head=0,clear=1}=opts;
  const out=new Float64Array(Math.round(p.duration*sr));
  const fric=random(s.seed,2),vibrate=random(s.seed,7),turb=random(s.seed,8);
  const vowels=[0,1,2,3,4].map(()=>new Resonance()),width=[127,141,168,205,255];
  const trachea=new Resonance(),load1=new Resonance(),load2=new Resonance();
  const oral2=new Resonance(),oral3=new Resonance(),oral4=new Resonance();
  const nasal1=new Resonance(),nasal2=new Resonance(),nasal3=new Resonance(),jet=new Resonance();
  nasal1.set(280,114);nasal2.set(1150,173);nasal3.set(2280,236);
  trachea.set(635*s.scale,157);
  let phase=0,delta=1,amp=1,target=1,shift=0,slide=0;
  let u=0,P=0,prev=0,smooth=0,jetState=0,wind=0,hs=0,vs=0;
  let smoothed=frames[0].pitch,tick=0,nidx=0,sidx=0,breath=0,nasal=0,old=0,hp=0,sq=1,slew=0;
  for(let n=0,i=0;i<out.length;n++){
    const g=frames[n],h=frames[n+1];
    const start=hz(g.pitch),end=hz(h.pitch);
    const t=g.t;
    while(nidx+1<p.notes.length && p.notes[nidx+1].start<t)nidx++;
    while(sidx+1<p.syll.length && p.syll[sidx+1].start<t)sidx++;
    const note=p.notes[nidx],syll=p.syll[sidx],at=t-note.start,left=note.dur-at;
    const ex=s.expression*express;
    const begin=1-clamp(at/.18),late=1-clamp(left/.25);
    const arch=Math.sin(Math.PI*clamp(at/note.dur));
    smoothed+=.014*(g.pitch-smoothed);
    const pitchDiff=clamp(g.pitch-smoothed,-2,2);
    tick+=.00520*tau*(1+.056*Math.sin(3*t+.35)+.041*Math.sin(18.6*t-.14));
    const roll=Math.sin(tick-.56)*clamp((at-.23)/.41)*clamp((left-.06)/.28);

    const load=.17*Math.sin(4.19*t+.21)+.24*Math.sin(8.3*t+1.84)+.42*Math.sin(1.71*t-.66);
    const animated=ex*(.15*pitchDiff+.17*arch-.18*late+.075*roll+.145*load);
    const e=clamp(g.force+animated,.08,1);
    const v=g.form.slice(),vowel=/^[A-Z]/.test(g.phone);
    for(let k=0;k<5;k++)v[k]*=1+head*[.06,.085,.118,.105,.12][k];

    const jaw=ex*(.47*load+.32*arch-.19*late+.27*pitchDiff+.055*roll)*clamp(Math.min((t-syll.start)*23,(syll.end-t)*23));
    if(vowel){
      v[0]=Math.max(start*1.025,v[0]+jaw*135);
      v[1]+=jaw*.16*(1650-v[1]);v[2]+=jaw*82;v[3]-=jaw*62;
    }
    const magnitude=1+ex*(-.30*late-.16*begin+.09*arch+.125*load+.076*roll);
    const wavering=ex*(.090*roll-.14*begin+.08*load+.082*pitchDiff);
    const multiplier=2**(wavering/12);
    const escape=ex*(.17*late+.12*begin+.24*(1-e));
    const pressure=ex*(.51*e+.18*arch+.126*load+.12*roll-.22*late);

    const force=g.force,soft=g.air;
    for(let m=0;m<5;m++)vowels[m].set(v[m],width[m]*widths*(1+.38*soft-.125*force));
    oral2.set(v[1],145+54*soft);oral3.set(v[2],198+63*soft);oral4.set(v[3],224+68*soft);
    jet.set(g.source,.48*g.source);
    load1.set(v[0],118+100*soft);load2.set(v[1],158+105*soft);
    for(let j=0;j<48&&i<out.length;j++,i++){
      const a=j/48,f=lerp(start,end,a)*multiplier,power=e,asp=lerp(g.air,h.air,a)+escape;
      const voice=lerp(g.voice,h.voice,a),ampGain=lerp(g.magnitude,h.magnitude,a)*(vowel?magnitude:1);
      const bend=lerp(g.bend,h.bend,a);
      phase+=f/sr*delta;
      if(phase>=1){
        phase-=1;
        delta=1+vibrate()*(.006*s.expression*clear+.094*bend);
        target=1+vibrate()*shimmer*(.073*s.expression+.52*bend);
        slide=vibrate()*(.014*s.expression*clear+.126*bend);
      }
      amp+=.009*(target-amp);
      shift+=.013*(slide-shift);
      const fNorm=clamp((f-145)/275);
      const elasticity=clamp(.51+power*.43-.46*asp-.21*fNorm+.032*s.expression*Math.sin(18*g.t)+shift,.03,.975);
      const lag=.043+.052*elasticity;
      const angle=tau*(phase-.46);
      const phi=angle+skew*(.14+.27*elasticity)*Math.cos(angle);
      const gap=clamp(.85-.53*elasticity+opening+adduct*(.31-pressure),-.13,.98);
      const d=tau*.5*lag;
      const lower=gap+Math.cos(phi+d),upper=gap+Math.cos(phi-d);
      const o=aperture(lower,upper,.095*contact)/(1+gap);
      const area= (.20+(.42*asp+.38*bend)**2)+(14.5-3.4*fNorm)*o*amp; // mm²
      // Flow in mL/s. jet speed U/A comes out in m/s, pressure in pascal.
      // Backward Euler for L dU/dt + R U + K |U| U = ΔP, solved analytically.
      const lung=(318+825*power)*(1-.42*bend);
      const mass=.0012*2.25/area+.000079; // Pa per (mL/s²)
      const linear=.35+29/(area*area*area);
      const loss=.756/(area*area);
      const rhs=Math.max(0,lung-P+mass*sr*u);
      const B=linear+mass*sr;
      const newU=2*rhs/(B+Math.sqrt(B*B+4*loss*rhs));
      const turn=(newU-u)*sr/f/385;
      u=newU;
      P=loading*(1.89*load1.pressure(u)+.825*load2.pressure(u)+.73*trachea.pressure(u));
      // Pressure derivative drives a resonant filter. Incomplete closure softens
      // the high harmonics and increases aspiration during the open phase.
      slew+=(.24+.33*elasticity)*(turn-slew);
      const raw=turb();wind+=.32*(raw-wind);hs=.93*(hs+raw-vs);vs=raw;
      breath+=.48*(hs-breath);
      const noise=lerp(1,airiness,voice)*asp*(breathFloor+1.28*o);
      const flare=(.58+.80*elasticity)*(turn-slew);
      const core=level*voice*(slew+edge*(.5+elasticity)*flare);
      const excitation=core+noise*wind*5.8;
      const exciteOral=core+airOral*noise*(wind*5.8+breath*.9);
      const bright=exciteOral-prev;prev=exciteOral;
      let val=excitation;
      for(const filter of vowels)val=filter.tick(val);
      nasal+=.027*(val-nasal);
      const radiation=(oral2.tick(bright)*1.06-oral3.tick(bright)*.87+oral4.tick(bright)*.44)
        *(.69+.35*power)*clamp((v[1]-720)/555,.73,1.17);
      val+=projection*radiation+spill*core;
      const hum=nasal1.tick(excitation)+nasal2.tick(bright)*.60+nasal3.tick(bright)*.24;
      const nas=lerp(g.nasal,h.nasal,a);
      val=lerp(val,nasal*.45+hum*.58,nas)*(1+(murmur-1)*nas);
      const hiss=jet.tick(fric()),friction=(hiss-jetState)*9.1*lerp(g.turb,h.turb,a);
      jetState=hiss;
      smooth+=.31*(val-smooth);
      const wave=lerp(smooth,val,tone)+noiseLevel*noise*breath*.61;
      let mix=ampGain*wave+friction*output;
      if(mode==='source')mix=4.4*excitation*ampGain;
      if(mode==='consonants')mix=friction;
      hp=mix-old+.997*hp;old=mix;
      sq+=.0006*(hp*hp-sq);
      out[i]=.012*hp/Math.sqrt(1+sq*.0038);
    }
  }
  return out;
}
const pure={"airiness":0.2,"clear":0.17,"shimmer":0.16,"contact":1,"opening":0.11,"skew":0.77,"widths":1.16,"loading":0.38,"tone":0.48,"projection":0.88,"level":1.22,"edge":0.15,"spill":0.21,"airOral":0.63,"express":0.45,"adduct":0.32,"head":0.98};
const clear={"airiness":0.18,"clear":0.17,"shimmer":0.19,"contact":0.56,"opening":-0.1,"skew":1.27,"widths":1.02,"loading":0.49,"tone":0.76,"projection":1.33,"level":1.2,"edge":0.89,"spill":0.15,"airOral":0.74,"express":0.87,"adduct":0.5,"head":1.2};
return {sing,pure,clear};
})();
if(typeof module!=='undefined')module.exports=Folds;

return module.exports})();
bundle[2]=(()=>{const module={exports:{}};
// The score and the mouth gestures are shared. Change the way air excites the tract.
// Calibrations are fixed so editing the end of a phrase leaves its beginning alone.
'use strict';
function makeSinger(base,Folds){
  const light=Folds.pure;
  const clear={};
  for(const k of Object.keys(light))clear[k]=.39*light[k]+.61*Folds.clear[k];
  // Sharpen the distinction between the two speakers without doubling a note.
  clear.head=.76;
  const variants={light,clear,grain:null};
  function sing(p,mode='voice'){
    const tone=p.s.tone||'clear';
    if(!Object.hasOwn(variants,tone))throw Error('Choose light, clear or grain');
    if(!variants[tone])return base.sing(p,mode);
    return Folds.sing(p,base.performing(p),{...variants[tone],mode});
  }
  return {...base,sing};
}
if(typeof module!=='undefined')module.exports=makeSinger(bundle[3],bundle[4]);

return module.exports})();
bundle[5]=(()=>{const module={exports:{}};
// Dry mono instruments. Every oscillator and noise stream belongs to this note.
'use strict';
const TAU=2*Math.PI;
const names=Object.freeze(['tine','bass','snap','tick','kick','snare','hat','swell','pluck','pad']);
const peaks={tine:.165,bass:.20,snap:.16,tick:.09,kick:.275,snare:.22,hat:.11,swell:.105,pluck:.17,pad:.087};
const unit=x=>Math.max(0,Math.min(1,x));
const ease=x=>{x=unit(x);return x*x*(3-2*x)};
const value=(x,d)=>Number.isFinite(x)?x:d;
const cap=(x,l,h)=>Math.max(l,Math.min(h,x));

// A single, exponentially decaying mode, updated in quadrature.
function mode(x,sr,f,g,decay,phase=0,delay=0){
  if(f>sr*.422||!g)return;
  const w=TAU*f/sr,r=Math.exp(-1/(sr*decay)),a=r*Math.cos(w),b=r*Math.sin(w);
  let u=g*Math.cos(phase),v=g*Math.sin(phase);
  const n=Math.min(x.length,Math.ceil(delay+sr*decay*10));
  for(let i=delay;i<n;i++){
    x[i]+=v;
    const q=a*u-b*v;v=b*u+a*v;u=q;
  }
}
// Two poles and zeros at DC and Nyquist. Used for shells, metallic edges and air.
function band(sr,f,width){
  const w=TAU*cap(f,30,.424*sr)/sr,r=Math.exp(-Math.PI*width/sr);
  const a=2*r*Math.cos(w),b=-r*r,c=.5*Math.sqrt(1-r*r);
  let y0=0,y1=0,x0=0,x1=0;
  return x=>{
    const y=a*y0+b*y1+c*(x-x1);
    y1=y0;y0=y;x1=x0;x0=x;return y;
  };
}
function string({x,sr,f,v,b,r},tine){
  const life=cap((300/f)**.33,.55,1.55);
  if(tine){
    // A short FM attack recedes into the inharmonic ringing modes.
    const scatter=.35*r(), hammer=(.36+.42*v+.39*b);
    const modes=[[1,1,1.16],[2.002,.23,.40],[3.014,.125,.39],[4.15,.08,.19],
      [4.46,.19,.23],[6.28,.28,.21],[9.71,.19,.116],[11.79,.092,.072]];
    for(const [ratio,level,d] of modes){
      const touch=ratio===1?1:hammer**(1+.095*ratio);
      mode(x,sr,f*ratio,level*touch,life*d,scatter+1.3*r());
    }
    mode(x,sr,f*1.0063,.28,.79*life,1.26);
    mode(x,sr,f*2.017,.16,.41*life,-1.08);
    mode(x,sr,f*2.741,.24*hammer,.081*life,.7);
    const w=TAU*f/sr;
    if(f<1240)for(let i=0;i<Math.min(x.length,.39*sr);i++){
      const t=i/sr;
      x[i]+=.61*Math.exp(-t/.087)*Math.sin(i*w+1.18*hammer*Math.exp(-t/.038)*Math.sin(2.04*w*i));
    }
  }else{
    // Shorter high modes and two string polarizations soften the ringing tail.
    const point=.235+.065*r(),roll=1.57-.44*b-.20*v;
    const strength=.96+.054*r(),loss=.20+.47*b+.22*v;
    for(let h=1;h<=36;h++){
      const freq=f*h*Math.sqrt(1+.000041*h*h);
      if(freq>.422*sr)break;
      const form=1+.43/(1+((freq-380)/80)**2)+.31/(1+((freq-1270)/195)**2);
      const level=form*Math.sin(Math.PI*h*point)/Math.sin(Math.PI*point)*h**(-roll);
      const decay=life*strength*(.56/(1+.28*h*h)+.19/(1+.91*h));
      mode(x,sr,freq,level,decay,.14*r());
      if(h<7)mode(x,sr,freq*(1.0037+r()*.00067),level*.27,decay*.84,1.25+.26*r(),Math.round(.004*sr));
      if(h<17)mode(x,sr,freq*1.0012,loss*.72*Math.pow(h,-.67),.050*life,.84*r());
    }
    for(const [f0,z,d]of [[162,.13,.042],[267,.09,.058],[476,.10,.025],[914,.067,.021]])
      mode(x,sr,f0*(1+.003*r()),z,d,.64*r());
  }
  const contact=band(sr,1470+3660*b,2200),body=band(sr,460+180*b,177);
  for(let i=0;i<Math.min(x.length,sr*.16);i++){
    const t=i/sr,n=r();
    x[i]+=((.38+.69*b)*contact(n)*Math.exp(-t/.009)+.43*body(n)*Math.exp(-t/.014))*(tine?.33:1.04)*(.54+v);
  }
}
function bass({x,sr,f,b,e,v}){
  const hit=unit(value(e.punch,.43))*(.66+.43*v);
  const bend=Number.isFinite(e.glideFrom)?2**((cap(e.glideFrom,21,108)-e.pitch)/12)-1:0;
  const slide=cap(value(e.glide,.088),.002,1);
  let ph=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr;
    const freq=f*(1+bend*(1-ease(t/slide)))*(1+hit*.32*Math.exp(-t/.016));
    ph+=TAU*freq/sr;
    const bite=Math.exp(-t/.095)*hit,even=(.12+.30*b+.46*bite)*(f<46?1.26:1);
    let y=Math.sin(ph)+even*Math.sin(2*ph+.1);
    if(freq*3<18500)y+=(.046+.15*b+.26*bite)*Math.sin(3*ph+.17);
    if(freq*5<18500)y+=(.058*b+.14*bite)*Math.sin(5*ph+.22);
    if(freq*8<18500)y+=.19*bite*Math.sin(8*ph+.19);
    x[i]=(.75+.25*Math.exp(-t/.31)+.29*hit*Math.exp(-t/.045))*y;
  }
}
function drums({x,sr,b,r,v,name,tune:q}){
  const crisp=band(sr,(3500+2900*b)*q,3700),fizz=band(sr,(7100+3200*b)*q,5000);
  const shell=band(sr,(1190+1070*b)*q,960),wires=band(sr,2510*q,2250);
  const fall=1/Math.sqrt(q);
  if(name==='kick'){
    const f=51*q;
    for(let i=0;i<x.length;i++){
      const t=i/sr,phi=TAU*(f*t+q*(1.62*(1-Math.exp(-t/.014))+.44*(1-Math.exp(-t/.0026))));
      const ring=Math.sin(phi)+.19*Math.sin(2*phi)*Math.exp(-t/.066);
      const n=r();
      x[i]=Math.tanh(ring*1.63)*Math.exp(-t/(.173*fall))
        +((.088+.32*b)*crisp(n)+.19*shell(n))*Math.exp(-t/.0036);
    }
  }else if(name==='snap'){
    for(const [f,a,d]of [[621,.34,.014],[943,.21,.021],[1575,.13,.011]])mode(x,sr,f*q,a,d);
    const p=t=>t>0?ease(t/.0006)*Math.exp(-t/.006):0;
    const d1=.0075+.001*r(),d2=.015+.0013*r();
    for(let i=0;i<x.length;i++){
      const t=i/sr,n=r(),s=p(t)+.78*p(t-d1)+1.27*p(t-d2);
      x[i]+=shell(n)*s*.99+(.23+.22*b)*crisp(n)*Math.exp(-t/.044);
    }
  }else if(name==='snare'){
    const edge=band(sr,1090*q,543);
    for(const [f,a,d]of [[191,1,.074],[314,.48,.055],[517,.31,.032],[832,.16,.019],[1433,.096,.023]])
      mode(x,sr,f*q,a,d*fall,r()*.39);
    const wireDelay=.005+.0012*r();
    for(let i=0;i<x.length;i++){
      const t=i/sr,n=r();
      const snap=1+.51*Math.exp(-t/.004),air=.39+.48*b+.23*v;
      const loose=.48+.91*ease((t-wireDelay)/.004)+.26*ease((t-.018)/.003);
      const hit=.63*edge(n)*Math.exp(-t/.019)+.53*shell(n)*Math.exp(-t/.006);
      x[i]+=hit+snap*(.54*wires(n)+loose*(air*crisp(n)+.46*b*fizz(n)))*Math.exp(-t/(.087*fall));
    }
  }else{
    const short=name==='tick';
    if(!short){
      for(const f of [4117,5325,6223,7671,8193,9387,11730,13840]){
        mode(x,sr,f*q,.13+.07*b,.041+.015*r(),r()*Math.PI);
        mode(x,sr,f*q*(1.014+.006*r()),.062,.067+.011*r(),r()*Math.PI);
      }
    }
    for(let i=0;i<x.length;i++){
      const t=i/sr,n=r();
      if(short)x[i]=(.41*shell(n)+.69*crisp(n)+b*fizz(n))*Math.exp(-t/.013);
      else{
        const attack=.78+.45*Math.exp(-t/.014)+.38*ease((t-.011)/.005);
        x[i]+=attack*(.27*crisp(n)+(.48+.56*b)*fizz(n))*Math.exp(-t/(.082*fall));
      }
    }
  }
}
function air({x,sr,b,f,r,dur}){
  const body=band(sr,f,Math.max(50,.18*f)),mist=band(sr,2400+4300*b,2700);
  let l=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,w=ease(t/dur),n=r();
    l+=(.015+.83*w*w)*(n-l);
    x[i]=(.34*body(n)+(.21+.83*b)*mist(l)+.38*l)*(.032+.968*w*w);
  }
}
function pad({x,f,sr,b,r,e}){
  const motion=unit(value(e.motion,.42));
  // Update the slow motion of each moving partial once per 96 samples.
  for(const [off,depth]of [[0,1],[.0052,.58],[-.0047,.64]]){
    const rate=.19+.12*r(),drift=TAU*rate/sr;
    for(let k=1;k<=9;k++){
      if(f*k>sr*.414)break;
      const g=depth*k**(-2.06+.92*b);
      const start=r()*Math.PI,offset=r()*Math.PI;
      const w=TAU*f*(1+off*motion*1.84)*k/sr;
      let u=Math.cos(start),v=Math.sin(start),gain=g;
      for(let j=0;j<x.length;j+=96){
        const t=j*drift+offset;
        const p=w*(1+.0021*motion*Math.sin(t));
        const a=Math.cos(p),h=Math.sin(p),hi=Math.min(j+96,x.length);
        const step=(g*(1+.61*motion*Math.sin(t*1.59+start))-gain)/96;
        for(let n=j;n<hi;n++){
          const tmp=u*a-v*h;v=v*a+u*h;u=tmp;
          gain+=step;x[n]+=gain*v;
        }
      }
    }
  }
}
function play(name,e,I){
  if(!names.includes(name))throw new RangeError('Unknown instrument '+name);
  if(!Number.isFinite(e.pitch)||e.pitch<21||e.pitch>108||!Number.isFinite(e.dur)||e.dur<=0)
    throw new RangeError('Expected pitch 21..108 and duration in seconds > 0');
  const sr=I.SR,dur=e.dur,b=unit(value(e.brightness,.5)),v=unit(value(e.velocity,.7));
  const natural={tine:.32,pluck:.14,bass:.083,snap:.050,tick:.021,kick:.09,snare:.095,hat:.034,swell:.15,pad:.72};
  const attack={tine:.0023,pluck:.0013,bass:.005,snap:.0007,tick:.0005,kick:.00076,snare:.00067,hat:.0007,swell:.023,pad:.26};
  const life={tine:9,pluck:5,kick:.88,snap:.27,tick:.088,snare:.68,hat:.61};
  const a=cap(value(e.attack,attack[name]),.00025,dur);
  const release=cap(value(e.release,natural[name]),.003,5);
  const n=Math.max(3,Math.round(sr*Math.min(dur+release,life[name]??Infinity)));
  const x=new Float64Array(n);
  if(!v)return x;
  const ctx={x,sr,e,b,v,dur,name,r:I.noise(e.seed>>>0),f:I.hz(e.pitch),tune:cap(2**((e.pitch-60)/28),.59,1.68)};
  if(name==='tine'||name==='pluck')string(ctx,name==='tine');
  else if(name==='bass')bass(ctx);
  else if(name==='pad')pad(ctx);
  else if(name==='swell')air(ctx);
  else drums(ctx);
  const tail=Math.max(0,Math.min(n-1,dur*sr,n-1-Math.min(release*sr,.02*sr)));
  let peak=0;
  for(let i=0;i<n;i++){
    const env=ease(i/(sr*a))*(1-ease((i-tail)/(n-1-tail)));
    x[i]*=env;peak=Math.max(peak,Math.abs(x[i]));
  }
  const gain=peaks[name]*(v/.7)**1.09/Math.max(peak,1e-8);
  for(let i=0;i<n;i++)x[i]*=gain;
  return x;
}
module.exports={names,play};

return module.exports})();
bundle[6]=(()=>{const module={exports:{}};
// Cello. One bow drives a changing speaking length and a shared resonant body.
// All positions in the performance engine are in seconds at 48 kHz.
'use strict';
const sr=48000,tau=2*Math.PI,hop=64;
const clip=(x,l=0,h=1)=>Math.min(h,Math.max(l,x));
const ease=x=>{x=clip(x);return x*x*(3-2*x)};
const blend=(a,b,t)=>a+(b-a)*t;
// A player eases up on resonant notes and leans into quieter ones. Fixed
// dB trims from a sweep of this model, with interpolation for fractional MIDI.
const trim=[
  1,1,.5,1,0,.5,-.5,-1.5,0,.5,1,.5,
  .5,.5,0,0,-.5,-.5,-.5,-.5,0,-2,-1,-.5,
  1,0,0,1,-1.5,2.5,-1,-1,0,1,-2,1.5,
  0,.5,-1,.5,-3.5
];
const options={
  brightness:[.5,0,1],grain:[.5,0,1],vibrato:[null,0,1],vibratoDelay:[null,0,4],
  swell:[0,-24,12],ending:[0,-36,12],entry:[0,-200,200],fall:[0,-200,200],
  slide:[null,0,1],attack:[null,.003,1],release:[null,.005,1],pan:[0,-1,1]
};
function prepare(events,I,params,seed){
  const notes=[];
  for(const [i,n] of events.entries()){
    const e={...params,...n};
    const {t,pitch,velocity:v,seed:s=seed+i}=e,len=e.len??e.dur;
    const label='cello note '+i+(n.beat==null?'':' at beat '+n.beat);
    if(![t,pitch,len,v,s].every(Number.isFinite)||t<0||pitch<36||pitch>76||len<=0||v<0||v>1)
      throw RangeError(label+' needs t ≥ 0, pitch 36–76, positive length, velocity 0–1 and numeric seed');
    if(!v)continue;
    const r=I.noise(s^0x42a1720b);
    const q={t,len,v,pitch,seed:s,bow:e.bow??'auto',autoAttack:e.attack==null};
    if(!['auto','slur','new'].includes(q.bow))throw RangeError(label+' bow must be auto, slur or new');
    for(const [key,[d,l,h]] of Object.entries(options)){
      const value=e[key]??d;
      if(value!==null&&(!Number.isFinite(value)||value<l||value>h))
        throw RangeError(label+' '+key+' must be in '+l+'…'+h);
      q[key]=value;
    }
    const key=Math.floor(pitch)-36;
    q.trim=blend(trim[key],trim[key+1]??trim[key],pitch%1);
    const low=ease((60-pitch)/25);
    q.rate=5.18+.35*r()-.56*low;
    q.color=.056*r();
    q.tune=3.5*r();
    q.point=.109+.014*r();
    // Draw each variation even when its control is overridden. Changing the
    // vibrato delay must leave the attack and release choices intact.
    const delay=.135+.056*r(),attack=.028+.025*low+.02*(1-v)+.011*r();
    const release=.104+.04*low+.023*r();
    q.vibratoDelay??=delay;
    q.attack??=attack;
    q.release??=release;
    notes.push(q);
  }
  notes.sort((a,b)=>a.t-b.t);
  const phrases=[];
  for(let i=0;i<notes.length;i++){
    const e=notes[i],p=notes[i-1],n=notes[i+1];
    if(p&&I.sec(p.t)===I.sec(e.t))throw RangeError('cello is monophonic. Split simultaneous notes across tracks');
    const tied=p&&e.t-(p.t+p.len)<=.012+1e-9;
    const join=tied&&e.bow!=='new'&&(e.pitch!==p.pitch||e.bow==='slur'||e.slide>0);
    if(!join)phrases.push([]);
    const run=phrases.at(-1);
    if(join){
      p.len=e.t-p.t;
      const d=Math.abs(e.pitch-p.pitch);
      const glide=e.slide??(.014+.018*(1-ease((d-1)/4)));
      e.before=Math.min(.66*glide,.4*p.len);
      e.after=Math.min(.34*glide,.4*e.len);
      e.dip=d?ease(d/7)*.31+.17:0;
      e.lift=(e.pitch-p.pitch)*2.3;
    }else if(p){
      p.len=Math.min(e.t-p.t,p.len);
      p.release=Math.min(p.release,Math.max(.021,e.t-(p.t+p.len)+.009));
      if(tied&&e.autoAttack)e.attack*=.64;
    }
    e.len=Math.min(e.len,(n?.t??Infinity)-e.t);
    e.vibrato??=ease((e.len-.32)/.47)*(.32+.33*e.v);
    run.push(e);
  }
  return phrases;
}
// At the fingerboard. A shift anticipates the written arrival. Bow speed and
// pressure take longer to transfer between notes than the change in pitch.
function gesture(e,t){
  const u=clip(t/e.len),arch=Math.sin(Math.PI*u),entry=1-ease(t/Math.min(.145,e.len*.44));
  const depth=ease((t-e.vibratoDelay)/.23)*(1-.72*ease((u-.82)/.2))*e.vibrato;
  const cents=e.tune+entry*(e.entry+(e.lift??-5))+e.fall*ease((u-.67)/.33);
  const db=arch*e.swell+ease(u)*e.ending;
  const speed=e.v*10**(db/20);
  return {pitch:e.pitch+cents*.01,speed,depth,rate:e.rate,color:e.brightness+e.color,
    point:e.point,grain:e.grain,trim:e.trim};
}
function at(run,k,t){
  const e=run[k],p=run[k-1],n=run[k+1];
  const a=t-e.t,v=gesture(e,a),past=p&&a<e.len*.5;
  const right=past?e:n,left=past?p:e;
  v.dip=0;v.tap=0;
  if(right){
    const x=t-right.t;
    const d=Math.min(.076,.4*left.len,.4*right.len);
    if(x>=-Math.max(d,right.before)&&x<=Math.max(d,right.after)){
      const l=gesture(left,t-left.t),r=gesture(right,x);
      const u=ease((x+d)/(2*d));
      for(const key of ['speed','depth','rate','point','color','grain','trim'])v[key]=blend(l[key],r[key],u);
      v.pitch=blend(l.pitch,r.pitch,right.before+right.after>0?
        ease((x+right.before)/(right.before+right.after)):Number(x>=0));
      v.dip=right.dip*(1-ease(Math.abs(x)/Math.min(d,.024)));
      v.tap=right.dip?1-ease(Math.abs(x)/.012):0;
    }
  }
  return v;
}
// Fractional delay. Split the round trip at the bow itself.
function read(x,i){
  const n=Math.floor(i),a=i-n;
  return x[n&4095]*(1-a)+a*x[(n+1)&4095];
}
function excite(run,I,bridge,begin,seed){
  const l=new Float64Array(4096),r=new Float64Array(4096);
  let bridgePath=0,nutPath=0;

  const first=run[0],last=run.at(-1),finish=last.t+last.len;
  const start=I.sec(first.t),stop=Math.min(bridge.length+begin,I.sec(finish+last.release));
  const noise=I.noise(seed^first.seed^0x63458ec),slow=I.noise(first.seed^0x87618dc);
  const dur=finish-first.t,attack=Math.min(dur*.67,first.attack);
  let bend=slow()*Math.PI,wander=0,sway=0,weight=0,grit=0;
  const hand=slow();
  const hair=new Float64Array(4096),front=new Float64Array(4096);
  let grain=0,growl=0,ping=0,body=0;
  let filtered=0,lip=0,scratch=0,tap=0,rough=0,k=0;
  // Sample the player's gestures at 750 Hz. Drift, pressure and vibrato keep
  // moving across the finger changes. The string updates at every sample.
  function control(frame){
    const t=frame/sr,a=t-first.t,left=finish-t;
    while(k+1<run.length&&t>=run[k+1].t)k++;
    const v=at(run,k,t);
    const bite=(1-ease(a/(attack+.04))),loose=ease((-left)/last.release);
    const stroke=ease(a/attack)*(1-loose);
    const grab=ease(a/.017)*(1-loose);
    wander+=.015*(slow()-wander);sway+=.003*(slow()-sway);
    weight+=.018*(slow()-weight);grit+=.128*(slow()-grit);
    bend+=tau*hop/sr*(v.rate+.32*Math.sin(tau*.72*a)+1.8*sway);
    const quiver=v.depth*Math.sin(bend+.14*Math.sin(2*bend))*(1.04+.8*weight);
    const offset=35*quiver+51*wander+56*sway+grit*(8+29*bite+48*v.dip);
    const pitch=v.pitch+.01*(offset-11*loose);
    const effort=clip(.15+.55*v.color+.32*v.speed+.06*quiver+.28*weight-.24*loose+.17*bite);
    const vel=v.speed<=.9?v.speed:.9+.32*(1-Math.exp(-3.125*(v.speed-.9)));
    const amp=.171*vel*(1+.31*ease((54-v.pitch)/22))*(1+.05*quiver+.59*weight+.069*grit+.056*Math.sin(tau*.87*a+hand));
    const rub=(.02+.21*v.grain)*(.81+.58*effort);
    const color=clip(v.color+.23*(v.speed-.65)+.09*bite-.14*loose+.05*quiver);
    return {step:I.hz(pitch)/sr,gain:amp*stroke*(1-v.dip),
      tone:.32+.68*(2*color)**1.16,trim:10**((v.trim-2.9*(color-.5))/20),
      flex:.1+.49*effort**2,point:v.point+.05*(.5-effort)+.04*weight+.0047*grit+.009*Math.sin(tau*1.24*a+hand),
      hiss:amp*rub*grab*(1+1.4*bite+1.2*loose+3.2*v.dip),
      knock:amp*(v.tap*.74+.61*bite*grab)};
  }
  // Settle the feedback loop silently before the attack so a short low note
  // speaks on time. No pre-roll samples enter the output.
  const warm=hop*Math.ceil(Math.min(.42,14/I.hz(first.pitch))*sr/hop);
  let v=control(start-warm);
  for(let base=start-warm;base<stop;base+=hop){
    const w=control(base+hop),hi=Math.min(stop,base+hop);
    for(let i=base;i<hi;i++){
      const u=(i-base)/hop,step=blend(v.step,w.step,u);
      const dep=blend(v.point,w.point,u),cut=blend(v.flex,w.flex,u);
      const rnd=noise();
      rough+=.019*(rnd-rough);
      scratch+=.56*(rnd-scratch);
      tap+=.057*(rnd-tap);
      const level=blend(v.gain,w.gain,u);
      const period=1/step;
      // Divide the round trip at the contact point. Account for the delay
      // of the lossy reflection at each end when setting the path lengths.
      const br=.68+.32*cut;
      const incL=read(l,i-Math.max(1,period*dep-1/br+1));
      const incR=read(r,i-Math.max(1,period*(1-dep)-.04));
      bridgePath+=br*(incL-bridgePath);
      nutPath+=.96*(incR-nutPath);
      const L=-.989*bridgePath,R=-.998*nutPath;
      // A string moving at nearly the bow speed sticks. As the mismatch
      // rises the grip gives way and the two travelling waves pass through.
      const rel=.018+.047*level+.017*rough+.0072*scratch-L-R;
      const slope=Math.min(1,1/((Math.abs(rel)*(6.82-3.7*cut)+.81)**4));
      const slip=rel*slope;
      l[i&4095]=R+slip;
      r[i&4095]=L+slip;
      const air=(scratch-.69*rough)*(.55+2*(1-slope));
      lip+=.055*(bridgePath-lip);
      const pressure=lip+(.58+2.14*cut)*(bridgePath-lip);
      const src=blend(v.hiss,w.hiss,u);
      // Two lossy paths let the scrape follow the sounding pitch. Their
      // unequal delays spread the energy around the locked harmonics.
      grain+=.47*(read(hair,i-period*1.006+1.1)-grain);
      hair[i&4095]=.886*grain+air;
      growl+=.127*(read(front,i-period*.993+6.8)-growl);
      front[i&4095]=.901*growl+rnd;
      ping+=.13*((grain+growl)-ping);
      body+=.36*(pressure-body);
      const energy=7.9*level*body+(1.48*air+1.57*grain+1.31*growl-.62*ping)*src+tap*blend(v.knock,w.knock,u)*.59;
      if(i<start)continue;
      const j=i-begin;
      filtered+=.073*(energy-filtered);
      const x=blend(filtered,energy,blend(v.tone,w.tone,u));
      bridge[j]+=x*blend(v.trim,w.trim,u)*ease((stop-1-i)/(sr*.009));
    }
    v=w;
  }
}
// Center frequency, bandwidth, radiation at the bridge, stereo projection.
const modes=[
  [97,11,.79,-.04],[113,15,.52,.16],[143,13,-1.09,.2],[173,23,1.1,-.13],[193,12,.84,.08],
  [226,16,-.91,.22],[257,22,.88,-.28],[284,21,.91,-.11],[344,29,-1.11,.29],
  [382,27,.96,.24],[423,23,-1.14,-.26],[473,26,.8,-.15],[524,30,1.05,.16],
  [321,25,.83,-.16],[559,26,-.74,.19],
  [584,24,-1.29,.29],[657,32,.97,-.25],[751,35,1.34,.19],[846,33,-1.43,-.26],
  [934,39,1.24,.27],[1065,54,-1.54,-.3],[1133,76,1.58,-.23],[1226,58,.85,-.33],
  [701,29,-.78,.25],[795,34,.87,.23],[973,39,.89,-.18],
  [1283,62,-1.21,.38],[1403,69,1.11,.42],[1563,75,-1.24,-.29],
  [1686,101,1.24,-.36],[1828,78,-1.17,.2],[2026,112,1.33,-.42],
  [2249,124,-1.17,.32],[2413,136,.86,.2],[2655,148,1.04,.41],
  [2951,188,-.93,-.45],[3354,234,.92,.31],[3604,218,-.67,-.31],
  [4125,386,.84,-.48],[4675,408,-.57,-.32],[5430,820,.52,.33],[6690,1410,.32,-.26],
  [65.41,3.6,.18,.17],[98,4.6,.11,-.25],[146.83,5.4,.13,.12],[220,6.2,-.19,-.32]
];
function project(bridge,notes,out,from){
  const [L,R]=out,n=bridge.length;
  let low=0,top=0,bottom=0;
  for(let j=0;j<n;j++){
    const i=from+j;
    low+=.0077*(bridge[j]-low);bottom+=.0056*(bridge[j]-low-bottom);
    const high=bridge[j]-low-bottom;
    bridge[j]=high;
    top+=.26*(high-top);
    L[i]=R[i]=.12*top;
  }
  for(const [f,bw,g,s] of modes){
    const a=Math.sin(tau*f/sr)*bw*(f<240?.96:.70)/(2*f);
    const k=a*g/(1+a),c=2*Math.cos(tau*f/sr)/(1+a),d=(1-a)/(1+a);
    let y=0,z=0,p=0,q=0;
    for(let j=0;j<n;j++){
      const x=bridge[j],v=c*y-d*z+k*(x-q);
      z=y;y=v;q=p;p=x;
      L[from+j]+=v*(1+s);R[from+j]+=v*(1-s);
    }
  }
  // The back plate couples to the top along four differently damped paths.
  const a=new Float64Array(83),b=new Float64Array(131),c=new Float64Array(179),d=new Float64Array(269);
  let ia=0,ib=0,ic=0,id=0,A=0,B=0,C=0,D=0,lp=0;
  for(let j=0;j<n;j++){
    const i=j+from,u=L[i],v=R[i];
    A+=.46*(a[ia]-A);B+=.51*(b[ib]-B);C+=.61*(c[ic]-C);D+=.53*(d[id]-D);
    const z=.5*(A+B+C+D);
    lp+=.049*(.5*(u+v)-lp);
    a[ia]=u-lp+.69*(z-A);b[ib]=v-lp+.67*(z-B);
    c[ic]=-v+lp+.73*(z-C);d[id]=u-lp+.74*(z-D);
    if(++ia===a.length)ia=0;if(++ib===b.length)ib=0;
    if(++ic===c.length)ic=0;if(++id===d.length)id=0;
    L[i]=.79*u+.23*A+.19*B+.2*C-.23*D;
    R[i]=.79*v+.11*A+.21*B+.27*C-.16*D;
  }
  // Short diffuse reflections broaden the two microphone perspectives.
  const port=new Float64Array(2011);
  let in1=0,in2=0;
  for(let j=0;j<n;j++){
    const i=j+from,u=L[i],v=R[i];
    const q=port[(j+2011-347)%2011],r=port[(j+2011-547)%2011],t=port[(j+2011-877)%2011];
    const w=port[(j+2011-1291)%2011],z=port[(j+2011-1573)%2011];
    in1+=.51*(.5*(u+v)-in1);
    in2+=.035*(in1-in2);
    port[j%2011]=(in1-.7*in2)+.243*(q-r+t-w*.43);
    L[i]=.78*u+.18*q-.24*r+.12*t-.22*w+.17*z;
    R[i]=.78*v-.23*q+.14*r-.12*t+.21*w+.11*z;
  }
  // Hold the last position through the ringing tail. Ease the change of
  // perspective between notes, including a new bow after a short gap.
  let k=0;
  const limit=Math.min(.016*sr,n-1);
  for(let j=0;j<n;j++){
    const t=(j+from)/sr;
    while(k+1<notes.length&&t>=notes[k+1].t)k++;
    const e=notes[k],p=notes[k-1];
    const m=p&&p.pan!==e.pan?blend(p.pan,e.pan,ease((t-e.t)/Math.min(.022,e.len))):e.pan;
    const g=ease((n-1-j)/Math.max(1,limit));
    L[from+j]*=g*Math.sqrt(1-m);R[from+j]*=g*Math.sqrt(1+m);
  }
}
function play(events,I,{duration,seed=846,params={}}={}){
  if(I.SR!==sr)throw RangeError('cello expects 48 kHz');
  if(!Number.isFinite(seed))throw RangeError('Invalid cello seed');
  const phrases=prepare(events,I,params,seed);
  const last=phrases.at(-1)?.at(-1);
  duration??=last?last.t+last.len+last.release+.64:0;
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid cello duration');
  const out=I.stereo(duration);
  if(!last)return out;
  // Long rests cost no extra resonator work. Adjacent strokes share the
  // same body until even the open strings have had time to die out.
  let start=0;
  for(let i=0;i<phrases.length;i++){
    const q=phrases[i].at(-1),tail=q.t+q.len+q.release+.64;
    if(i+1<phrases.length&&phrases[i+1][0].t<tail)continue;
    const begin=I.sec(phrases[start][0].t),end=Math.min(out[0].length,I.sec(tail));
    if(end<=begin)break;
    const bridge=new Float64Array(end-begin);
    for(let j=start;j<=i&&phrases[j][0].t<duration;j++)excite(phrases[j],I,bridge,begin,seed);
    project(bridge,phrases.slice(start,i+1).flat(),out,begin);
    start=i+1;
  }
  return out;
}
module.exports={name:'cello',play};

return module.exports})();
bundle[7]=(()=>{const module={exports:{}};
// Plan a performance in score time. Each player sees the written parts, its
// own earlier phrases and the current choices of players who went before it.
'use strict';
const valid=/^[A-Za-z][A-Za-z0-9_-]*$/;
function ensemble(h,spec){
  const {seed=1,bars,beats=4,start=0,written={},players}=spec;
  if(!Number.isInteger(bars?.length)||!Array.isArray(bars)||!bars.length||!players||!Object.keys(players).length)
    throw Error('Give ensemble a list of bars and named players');
  const parts=Object.create(null),moves=[],owners=new Map(),states=new Map();
  const byTime=(a,b)=>a[0]-b[0];
  const own=(id,writer)=>{
    if(!valid.test(id))throw Error('Bad ensemble part name '+id);
    if(owners.has(id)&&owners.get(id)!==writer)throw Error('Two players wrote '+id);
    owners.set(id,writer);parts[id]??=[];
  };
  const copy=(ev,b=ev[0])=>[b,Array.isArray(ev[1])?[...ev[1]]:ev[1],...ev.slice(2).map(x=>x&&typeof x==='object'?{...x}:x)];
  function validate(e,id){
    if(!Array.isArray(e)||e.length<3||!Number.isFinite(e[0])||!Number.isFinite(e[2])||e[2]<=0)
      throw Error('Expected [beat, note, length, ...] in '+id);
  }
  for(const [id,events] of Object.entries(written)){
    own(id,null);
    for(const e of events){validate(e,id);parts[id].push(copy(e))}
    parts[id].sort(byTime);
  }
  const order=Object.entries(players);
  for(const [id,fn] of order)if(!valid.test(id)||typeof fn!=='function')
    throw Error('Use named player functions');
  let at=start;
  for(const [bar,cue] of bars.entries()){
    const length=cue?.beats??beats;
    if(!Number.isFinite(at)||!Number.isFinite(length)||length<=0)throw Error('Invalid meter at bar '+bar);
    // Relative to this bar. Negative indices reveal an earlier phrase.
    function hear(part,from=0,to=length,held=false){
      if(!owners.has(part))throw Error('No part '+part+' yet. Put its player first or use an empty opening bar.');
      const out=[];
      for(const e of parts[part]){
        const b=e[0]-at;
        if(b>=to-1e-9)break;
        if(e[3]===0||(held?b+e[2]<=from+1e-9:b<from-1e-9))continue;
        out.push(copy(e,Math.abs(b)<1e-9?0:b));
      }
      return out;
    }
    function gaps(ids,min=.25){
      const notes=[].concat(ids).flatMap(id=>hear(id,0,length,true)).sort(byTime);
      const free=[];let point=0;
      for(const [t,,d] of notes){
        if(t-point>=min-1e-9)free.push([point,t-point]);
        point=Math.max(point,t+d);
      }
      if(length-point>=min-1e-9)free.push([point,length-point]);
      return free;
    }
    for(const [id,play] of order){
      const rand=label=>h.rng(['ensemble',seed,id,cue?.key??bar,label].join('/'));
      const data=play({bar,at,beats:length,cue,next:bars[bar+1],previous:bars[bar-1],state:states.get(id),
        hear,gaps,rand,random:rand('main'),variant:h.variant});
      const action=Array.isArray(data)?{events:data}:data;
      if(!action||(!action.parts&&!Array.isArray(action.events))||(action.parts&&action.events))
        throw Error(id+' bar '+bar+' must return events or named parts');
      const wrote={};
      for(const [partName,events] of Object.entries(action.parts??{[id]:action.events})){
        own(partName,id);
        if(!Array.isArray(events))throw Error('Expected event list for '+partName);
        const block=[];
        for(const ev of events){
          validate(ev,partName);
          if(ev[0]<0||ev[0]>=length)throw Error(id+' bar '+bar+' needs local onsets in [0,'+length+')');
          block.push(copy(ev,ev[0]+at));
        }
        parts[partName].push(...block.sort(byTime));wrote[partName]=events.length;
      }
      if(Object.hasOwn(action,'state'))states.set(id,action.state);
      moves.push({bar,at,beats:length,player:id,wrote,why:action.why??''});
    }
    at+=length;
  }
  return {parts,moves,end:at};
}
module.exports={ensemble};

return module.exports})();
bundle[8]=(()=>{const module={exports:{}};
// Dry acoustic kit for a 48 kHz score. The plate geometry is shared, never its
// playing state. A note can be rendered in isolation or anywhere in a phrase.
'use strict';
const names=Object.freeze(['ride','brush','chick','feather']);
const SR=48000,TAU=2*Math.PI,maxTune=1.34,maxRing=3.28;
const cap=(x,a=0,b=1)=>Math.min(b,Math.max(a,x));
const opt=(x,d)=>Number.isFinite(x)?x:d;
const ease=x=>{x=cap(x);return x*x*(3-2*x)};
const decay=t=>Math.exp(-1/(SR*t));

// Short local resonances for the stick, drumheads and bell.
function ring(x,f,amp,d,phase,offset=0){
  if(!amp||f>20400)return;
  const w=TAU*f/SR,l=decay(d),a=2*l*Math.cos(w),b=l*l;
  let y=amp*Math.sin(phase),z=amp*Math.sin(phase-w)/l;
  const n=Math.min(x.length,offset+Math.ceil(d*SR*7));
  for(let i=offset;i<n;i++){
    x[i]+=y;
    const u=a*y-b*z;z=y;y=u;
  }
}
// Damped band with zeros at both ends of the spectrum.
function band(f,width){
  const l=decay(1/(Math.PI*width)),a=2*l*Math.cos(TAU*f/SR),b=l*l,g=.5*Math.sqrt(1-b);
  let y=0,z=0,u=0,v=0;
  return x=>{
    const s=a*y-b*z+g*(x-v);
    z=y;y=s;v=u;u=x;return s;
  };
}

// A hand-voiced spectrum of irregularly spaced modes and close doublets.
// Sum the modes in bulk via an unscaled inverse FFT. Only the real part is
// needed. The resulting phase evolution lasts longer than the longest note,
// so no segment ever has to loop. Each strike picks new phases per register.
const span=1<<18;
// Leave space for a whole ring even when writing a short note. Extending
// that note later keeps its initial phases and the character of the attack.
const phaseRoom=span-4-maxRing*SR*maxTune;
let metal;
function register(r,groups){
  const x=new Float64Array(span),y=new Float64Array(span);
  let energy=0;
  function line(hz,gain){
    const k=Math.round(span*hz/SR),angle=Math.PI*r();
    x[k]+=gain*Math.cos(angle);y[k]+=gain*Math.sin(angle);
    energy+=gain*gain*.5;
  }
  for(const [lo,hi,count,weight] of groups){
    for(let i=0;i<count;i++){
      const f=lo+(hi-lo)*(.5+.5*r()),g=weight*(.44+.56*r())**2;
      line(f,g);
      if(r()<.33)line(f+2.5+7*(1+r()),g*(.57+.31*r()));
    }
  }
  for(let i=1,j=0;i<span;i++){
    let bit=span>>1;
    while(j&bit){j^=bit;bit>>=1}
    j|=bit;
    if(i<j){
      let z=x[i];x[i]=x[j];x[j]=z;
      z=y[i];y[i]=y[j];y[j]=z;
    }
  }
  for(let width=2;width<=span;width*=2){
    const h=width/2,c=Math.cos(TAU/width),s=Math.sin(TAU/width);
    for(let start=0;start<span;start+=width){
      let u=1,v=0;
      for(let j=start;j<start+h;j++){
        const k=j+h,p=x[k]*u-y[k]*v,q=x[k]*v+y[k]*u;
        x[k]=x[j]-p;y[k]=y[j]-q;x[j]+=p;y[j]+=q;
        const w=c*u-s*v;v=s*u+c*v;u=w;
      }
    }
  }
  const norm=1/Math.sqrt(energy);
  for(let i=0;i<span;i++)x[i]*=norm;
  return x;
}
function plate(I){
  if(!metal){
    const r=I.noise(0x9959ed21);
    metal=[
      register(r,[[270,635,19,.58],[594,888,35,1.1],[840,1350,45,.93],[1250,1690,23,.65]]),
      register(r,[[1040,1860,84,.76],[1590,2600,98,1],[2460,3060,50,.63],[2910,4450,93,.92]]),
      register(r,[[3270,4630,92,.71],[4410,6450,176,1],[6100,8600,145,.78],[8340,10500,58,.50]]),
      register(r,[[7210,9710,230,1],[9000,12300,220,.93],[11600,15150,165,.60],[14600,15700,60,.38]])
    ];
  }
  return metal;
}
// Different rise and decay times across the plate. A signed initial transient
// allows a voice to bloom softly or to speak brightly and then settle back.
function bronze({x,q,r},bank,amp,start,tau,settle){
  const speed=decay(tau),speed2=speed*decay(settle);
  let level=amp,tick=amp*start;
  const from=1+Math.floor(phaseRoom*(.5+.5*r()));
  if(q===1){
    for(let i=0;i<x.length;i++){
      x[i]+=(level+tick)*bank[from+i];level*=speed;tick*=speed2;
    }
  }else{
    let t=from;
    for(let i=0;i<x.length;i++){
      const k=t|0,frac=t-k;
      x[i]+=(level+tick)*(bank[k]+frac*(bank[k+1]-bank[k]));
      level*=speed;tick*=speed2;t+=q;
    }
  }
}
function ride(ctx){
  const {x,e,I,r,q,v,b}=ctx,[bow,middle,shine,air]=plate(I);
  const bell=cap(opt(e.bell,0)),wash=cap(opt(e.wash,.45));
  const edge=.25+.68*b+.60*v,body=(.34+1.29*wash)*(.77+.48*v)*(1-.15*bell);
  const fall=(.65+.91*wash)*(1+.094*r())/Math.sqrt(q);
  bronze(ctx,bow,.182*body,-.85,.676*fall,.047);
  bronze(ctx,middle,.148*body,-.54,.537*fall,.022);
  bronze(ctx,shine,.156*body*edge,-.63,.435*fall,.031);
  bronze(ctx,air,.125*body*edge*edge,-.86,.322*fall,.018);

  // The stick vibrates only for a few milliseconds. A slightly different
  // contact spot favours a different group of ringing modes on every stroke.
  const size=q*(1+.044*r());
  for(const [f,g,d]of [[467,.14,.006],[603,.21,.0049],[986,.29,.0054],[1370,.51,.0072],[1629,.57,.0068],
    [1949,.72,.0048],[2672,.53,.0038],[3229,.34,.0024],[4492,.32,.0034]]){
    ring(x,f*size*(1+.023*r()),g*(1+.16*r())*(f>2200?edge:1),d,.54*r());
  }
  const spot=.8+1.2*r();
  for(const [f,g,d]of [[337,.041,.139],[410,.044,.158],[491,.059,.112],[525,.069,.137],[610,.08,.106],
    [754,.075,.129],[903,.091,.117],[1107,.113,.082],[1339,.128,.063],[1539,.092,.058],[1827,.088,.046],
    [2420,.072,.039],[2643,.067,.026],[3315,.074,.034],[3748,.077,.042],[4876,.068,.053]]){
    const a=(f>2150?edge:1)*g*(1+.22*Math.sin(.005*f+spot))*(1-bell*.62);
    ring(x,q*f*(1+.003*r()),a*(1+.36*r()),d/q,Math.PI*r());
    ring(x,q*(f+4+3*r()),a*(.56+.23*r()),d/q,Math.PI*r());
  }
  for(const [f,g,d]of [[716,.21,.178],[872,.23,.174],[1091,.32,.231],[1273,.29,.178],[1580,.24,.157],
    [1869,.24,.118],[2127,.28,.112],[2204,.19,.105],[2540,.22,.119],[3002,.23,.138],[3309,.30,.107],
    [3792,.23,.093],[4590,.23,.088],[5330,.24,.088],[6620,.26,.082],[7076,.18,.086]]){
    const amp=(.061+.63*bell)*g*(1+.31*r())*(f>2100?edge:1);
    ring(x,q*f*(1+.0008*r()),amp,d,Math.PI*r());
    ring(x,q*(f+9+8*r()),amp*.57,d*1.09,Math.PI*r());
  }
  const tip=band(2210*size,1540),edgeNoise=band(6860*size,4310),w=decay(.0043);
  for(let i=0,g=1;i<Math.min(x.length,1500);i++,g*=w){
    const s=r();
    x[i]+=g*(.77*tip(s)+1.24*edge*edgeNoise(s));
  }
}
function brush({x,r,q,v,b,e}){
  const swish=cap(opt(e.swish,0)),tap=1-swish;
  const bright=.23+.89*b+.55*v;
  const touch=1+.015*r(),fall=(.94+.15*r())/Math.sqrt(q);
  for(const [f,g,d]of [[217,.41,.057],[263,.28,.049],[333,.32,.045],[412,.26,.045],[511,.19,.039],
    [632,.17,.030],[770,.15,.026],[912,.17,.024],[1132,.12,.019],[1676,.086,.018]]){
    ring(x,f*q*touch*(1+.009*r()),tap*g*(1+.25*r()),d*fall,.87*r(),Math.round(21*(r()+1)));
  }
  const skin=band(408*q,227),grain=band(1020*q,646),wires=band(2270*q,1450);
  const whisk=band(5230*q,2870),dust=band(9470*q,4130);
  const delay=.005+.0026*r(),turn=.69+.10*r(),arc=Math.max(.003,e.dur);
  const da=decay((.013+.005*r())*fall),db=decay(.067*fall),dc=decay(.048*fall);
  let a=1,h=1,c=1,flutter=0,patch=0;
  // Uneven clusters of wire ends fall against the head as the fan lands.
  let tufts=0,grainAmp=0,gather=0;
  for(let i=0;i<x.length;i++){
    const t=i/SR,u=t/arc;
    if(--tufts<=0){
      tufts=Math.round(56+49*r());
      grainAmp=.85+.58*r();
    }
    gather+=.079*(grainAmp-gather);
    const speed=ease(u/turn),sweep=swish*ease(u/.19)*(1-ease((u-turn)/(1-turn)));
    const rebound=ease((t-delay)/.0046);
    flutter=.983*flutter+.133*r();
    patch=.9986*patch+.053*r();
    const s=r(),n=.66*r()+.34*s;
    const tapNoise=tap*(1.33*a+.55*c)*gather*ease(t/.0031);
    const snare=tap*rebound*h*(1+.38*flutter+.13*patch);
    const drag=sweep*(.41+.74*speed)*(1+.26*patch+.17*flutter)*(.32+.72*gather);
    const grit=s*(tapNoise+.61*drag);
    const wire=n*(snare*1.11+tapNoise*.37+.44*drag);
    x[i]+=.69*skin(grit)+1.07*grain(grit)+1.29*wires(wire)
      +bright*(.94*whisk(grit+.51*wire)+.56*dust(grit+.45*wire))*(1-.76*sweep*(1-speed));
    if(t<2){a*=da;h*=db;c*=dc}
    else a=h=c=0;
  }
}
function chick(ctx){
  const {x,q,r,v,b,e,I}=ctx,[,mid,high,air]=plate(I);
  const hold=cap(opt(e.open,0)),edge=.32+.75*b+.44*v;
  const life=(1+.16*r())*(1+2.7*hold)/Math.sqrt(q);
  bronze(ctx,mid,.318,.69,.017*life,.006);
  bronze(ctx,high,.482*edge,-.48,.025*life,.003);
  bronze(ctx,air,.48*edge*edge,-.61,.026*life,.003);
  // The edges meet first. The rest of the two plates close against one
  // another a few milliseconds later, choking the upper bands.
  const close=.007+.0028*r();
  for(const f of [1023,1465,1944,2782,2943,3921,4767,5120,6674,7995,9243,12057]){
    ring(x,f*q*(1+.016*r()),(.124+.071*r())*(f>2900?edge:1),(.020+.009*r())*life,r()*Math.PI);
  }
  const jaw=band(1320*q,830),bite=band(4270*q,3620),sizzle=band(9940*q,5400);
  for(let i=0;i<x.length;i++){
    const t=i/SR,n=r(),dt=t-close;
    const clap=Math.exp(-t/.0069)+(dt>0?1.43*ease(dt/.001)*Math.exp(-dt/.0063):0);
    x[i]+=clap*(.97*jaw(n)+1.12*bite(n)+1.48*edge*sizzle(n));
  }
}
function feather({x,q,v,b,r}){
  const f=q*(68+1.7*r()),edge=.28+.81*b+.48*v;
  for(const [ratio,g,d]of [[1.27,.44,.11],[1.73,.29,.076],[2.12,.23,.062],[2.54,.15,.047],
    [3.22,.14,.033],[3.89,.12,.028],[4.86,.091,.03],[7.16,.077,.022]]){
    ring(x,f*ratio*(1+.012*r()),g*(ratio>3?edge:1)*(1+.12*r()),d/Math.sqrt(q),.49*r());
  }
  const skin=band(305*q,270),beater=band(1030*q,784),cloth=band(2990*q,2190);
  // A light felt touch briefly raises head tension. Let it recover gently.
  const k=decay(.014),head=decay(.117/Math.sqrt(q)),bounce=decay(.021);
  let phase=.1*r(),level=1,bend=.087+.071*v+.028*r(),g=1;
  for(let i=0;i<x.length;i++){
    const s=r();
    phase+=TAU*f*(1+bend)/SR;
    x[i]+=level*Math.sin(phase)+g*(.79*skin(s)+.48*edge*beater(s)+.18*edge*edge*cloth(s));
    level*=head;bend*=bounce;g*=k;
  }
}
// Generator, reference peak at .7, attack, release, natural limit in seconds.
const voices={
  ride:[ride,.112,.00028,1.33,maxRing],brush:[brush,.17,.00072,.095,.51],
  chick:[chick,.11,.00062,.070,.55],feather:[feather,.232,.0014,.14,.79]
};
function play(name,e,I){
  if(!names.includes(name))throw new RangeError('Unknown kit voice '+name);
  if(I.SR!==SR)throw new RangeError('The acoustic kit needs 48 kHz');
  if(!Number.isFinite(e.pitch)||e.pitch<21||e.pitch>108||!Number.isFinite(e.dur)||e.dur<=0)
    throw new RangeError('Expected pitch 21..108 and duration in seconds > 0');
  const [voice,peak,attack,release,life]=voices[name];
  const v=cap(opt(e.velocity,.7)),b=cap(opt(e.brightness,.5));
  const q=cap(2**((e.pitch-60)/35),.67,maxTune);
  const a=cap(opt(e.attack,attack),.0002,e.dur)*SR;
  const tail=cap(opt(e.release,release),.003,5);
  const max=name==='brush'&&opt(e.swish,0)>0?Math.max(life,e.dur+.08):life;
  const n=Math.max(3,Math.round(SR*Math.min(max,e.dur+tail)));
  const x=new Float64Array(n);
  if(!v)return x;
  const r=I.noise(Math.imul(e.seed>>>0,0x9e3779b1)^0x286bd143);
  voice({x,q,v,b,r,e,I});
  const off=Math.max(0,Math.min(e.dur*SR,n-1-SR*Math.min(.044,tail)));
  let p=0;
  for(let i=0;i<n;i++){
    const env=ease(i/a)*(1-ease((i-off)/(n-1-off)));
    x[i]*=env;p=Math.max(p,Math.abs(x[i]));
  }
  const gain=peak*(v/.7)**1.09/Math.max(1e-8,p);
  for(let i=0;i<n;i++)x[i]*=gain;
  return x;
}
module.exports={names,play};

return module.exports})();
bundle[9]=(()=>{const module={exports:{}};
// Pizzicato double bass. A pluck sets two planes of the string moving. A
// change of finger can carry that vibration across a written note boundary.
'use strict';
const sr=48000,tau=2*Math.PI,block=64;
const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
const ease=x=>{x=clamp(x);return x*x*(3-2*x)};
const mix=(a,b,u)=>a+(b-a)*u;
const bounds={
  brightness:[.5,0,1],mute:[.1,0,1],noise:[.45,0,1],position:[null,.08,.46],
  release:[null,.008,.45],entry:[0,-200,200],fall:[0,-200,200],slide:[null,0,.5],pan:[0,-1,1]
};
// Fixed dB trims from a chromatic sweep. Keep the personality of resonant
// notes without pushing a change of string to the front of the mix.
const trim=[
  1,2.5,2,.5,0,-1,-.5,-.5,1.5,1,
  0,0,0,.5,1,.5,-.5,0,0,0,
  2.5,1,2,-1,0,0,1.5,1.5,.5,0,
  1,1.5,3.5,0,3.5,5,2.5,3.5,4.5,4
];

function prepare(events,I,params,seed){
  const notes=[];
  for(const [i,n] of events.entries()){
    const e={...params,...n},label='upright note '+i+(e.beat==null?'':' at beat '+e.beat);
    const {t,velocity:v,pitch,seed:s=seed+i,stroke='pluck'}=e,len=e.len??e.dur;
    if(![t,v,pitch,s,len].every(Number.isFinite)||t<0||v<0||v>1||pitch<28||pitch>67||len<=0)
      throw RangeError(label+' needs t ≥ 0, pitch 28–67, positive length, velocity 0–1 and numeric seed');
    if(!['pluck','legato','ghost'].includes(stroke))throw RangeError(label+' stroke must be pluck, legato or ghost');
    const q={t,v,pitch,len,seed:s,stroke,ghost:stroke==='ghost'};
    for(const [key,[d,l,h]] of Object.entries(bounds)){
      const value=e[key]??d;
      if(value!==null&&(!Number.isFinite(value)||value<l||value>h))
        throw RangeError(label+' '+key+' must be in '+l+'…'+h);
      q[key]=value;
    }
    if(!v)continue;
    const r=I.noise(Math.imul(0x58a30c4f,s)^seed^0x8b783f);
    q.string=clamp(Math.floor((pitch-28)/5),0,3);
    q.open=pitch===28+5*q.string;
    q.tune=r()*(q.open?.7:4.3);q.finger=.5+.5*r();q.place=r()*(q.open?0:11);
    q.color=clamp(q.brightness+.25*(v-.65)+.04*r());
    const point=.346-.158*q.color+.024*r(),release=.076+.028*r();
    q.position??=point;q.release??=release;
    q.attack=.021-.009*q.color+.004*r();
    const j=Math.floor(pitch)-28;
    const pull=Math.min(1,(Math.sin(Math.PI*q.position)/.64)**.78);
    q.level=.129*v**1.04*pull*(1+.041*r())*10**(mix(trim[j],trim[j+1]??trim[j],pitch%1)/20);
    notes.push(q);
  }
  notes.sort((a,b)=>a.t-b.t);
  const runs=[];
  for(const [i,n] of notes.entries()){
    const p=notes[i-1];
    if(p&&I.sec(p.t)===I.sec(n.t))throw RangeError('upright is monophonic. Split simultaneous notes across tracks');
    const join=p&&n.t-p.t-p.len<=.012+1e-9&&n.stroke==='legato'&&!p.ghost;
    if(join){
      p.len=n.t-p.t;
      const slide=n.slide??.019;
      n.before=Math.min(.7*slide,.4*p.len);
      n.after=Math.min(.3*slide,.4*n.len);
      p.next=n;
    }else{
      runs.push([]);
      if(p){
        p.len=Math.min(p.len,n.t-p.t);
        const gap=n.t-p.t-p.len;
        p.release=Math.min(p.release,gap+(p.string===n.string?.024:.046));
      }
    }
    n.len=Math.min(n.len,(notes[i+1]?.t??Infinity)-n.t);
    runs.at(-1).push(n);
  }
  return runs;
}

// Sample the left hand every 64 frames. The string relaxes slightly after
// the initial pull. An incoming shift starts before the new beat.
function hand(run,k,t,I){
  const q=run[k],p=run[k-1],a=t-q.t;
  const l=p&&a<q.after?p:q,r=l.next;
  const u=r&&t>=r.t-r.before?ease((t-r.t+r.before)/Math.max(1/sr,r.before+r.after)):0;
  function pitch(e){
    const x=t-e.t;
    const relax=(e.entry+e.place)*(1-ease(x/.109));
    const drift=e.open?0:2.8*Math.sin((2.7+e.finger)*tau*x)*(1-ease((x-.24)/.53));
    return e.pitch+.01*(e.tune+relax+drift+e.fall*ease((x/e.len-.74)/.26));
  }
  const first=run[0],age=t-first.t;
  const tension=(.038+.167*first.v**2)*Math.exp(-age/.042);
  const f=I.hz((u?mix(pitch(l),pitch(r),u):pitch(l))+tension);
  const loss=e=>(e.open?.83:1)*(1+12*e.mute**2)+(e.ghost?27:0);
  return {f,loss:u?mix(loss(l),loss(r),u):loss(l),level:u?mix(l.level,r.level,u):l.level};
}

function excite(run,I,bridge,start,seed){
  const n=run[0],last=run.at(-1);
  const begin=I.sec(n.t)-start,end=I.sec(last.t+last.len+last.release)-start;
  const stop=Math.min(bridge.length,end),r=I.noise(n.seed^seed^0x7072148);
  const data=[];
  for(let i=begin,k=0;i<stop+block;i+=block){
    const t=(i+start)/sr;
    while(k+1<run.length&&t>=run[k+1].t)k++;
    data.push(hand(run,k,t,I));
  }
  // Fourier series of a string pulled at one point, softened by the width
  // of the finger. Stiffness stretches upper modes on a short speaking length.
  const f=I.hz(n.pitch),point=Math.PI*n.position;
  const stiffness=[.000051,.000038,.000028,.000021][n.string]*2**((n.pitch-28-5*n.string)/9);
  const color=n.color,cut=600+2350*color**2;
  const modes=Math.min(52,Math.floor(5400/f));
  const x=new Float64Array(stop-begin),board=new Float64Array(stop-begin);
  for(let h=1;h<=modes;h++){
    const ratio=h*Math.sqrt(1+stiffness*(h*h-1));
    const roll=(1+(f*h/cut)**2)**(-.72);
    const area=Math.sin(point*h)/Math.sin(point)*h**(-1.25+.52*color);
    const level=area*roll*(1+.093*r())*(n.ghost?.57:1);
    const phase=Math.PI/2+.195*r()*Math.min(7,h);
    const loss=(1.10+.29*(h-1)**.86+.0027*h*f+2.95*(f*h/880)**1.64)*(1+.19*r());
    // Two polarizations beat slowly. Keep each phase alive through a slide.
    function plane(amplitude,offset,split,rate){
      let a=Math.cos(phase+offset)*amplitude,b=Math.sin(phase+offset)*amplitude;
      for(let j=0,i=0;i<x.length;j++){
        const hi=Math.min(i+block,x.length),u=data[j],v=data[j+1];
        const angle=tau*ratio*split*(u.f+v.f)*.5/sr;
        const damp=Math.exp(-loss*rate*u.loss/sr);
        const c=damp*Math.cos(angle),s=damp*Math.sin(angle);
        const g=clamp((Math.PI*.85-angle)*4);
        for(;i<hi;i++){
          x[i]+=g*b;board[i]+=(h%2?1:-1)*g*b;
          const t=a*c-b*s;
          b=a*s+b*c;a=t;
        }
        if(a*a+b*b<1e-12)break;
      }
    }
    plane(level,0,1,1);
    if(h<=9)plane(level*(.208+.091*r()),1.89+1.19*r(),1.0031+.0025*r(),.77+.2*r());
  }
  const finish=I.sec(last.t+last.len)-start;
  // At the opposite end, partials alternate sign. The largest excursions
  // brush the fingerboard. String-length delays color that short rough sound.
  const rub=new Float64Array(2048),skin=new Float64Array(2048),rough=I.noise(n.seed^seed^0x8ad89d);
  let boardLow=0,res=0,metal=0,air=0,breath=0;
  for(let i=begin;i<stop;i++){
    const j=i-begin,k=Math.floor(j/block),age=j/sr;
    const gain=mix(data[k].level,data[k+1].level,(j%block)/block);
    const hit=Math.max(0,board[j]-(1.36-.59*n.v));
    const buzz=.075*hit+.108*Math.sqrt(hit);
    const period=sr/data[k].f,noise=rough();
    boardLow+=.079*(noise-boardLow);
    const grip=noise*.42+boardLow*.58;
    res+=.31*(rub[(j-Math.round(period*1.013-2))&2047]-res);
    metal+=.17*(skin[(j-Math.round(period*.986-5))&2047]-metal);
    breath+=.27*(noise-breath);
    const lift=(.89+1.7*hit)*(.64+.42*Math.abs(board[j]));
    rub[j&2047]=.827*res+grip*lift;
    skin[j&2047]=.874*metal+noise*lift;
    air+=.043*(metal+res-air);
    const grit=n.noise*(.39*res+.57*metal+.239*breath-.58*air)*Math.exp(-age/.172);
    bridge[i]+=gain*((x[j]+buzz)*ease(age/n.attack)+grit*ease(age/.008))*ease((end-i-1)/Math.max(1,end-finish));
  }

  // Finger noise and the brief knock of the string against the board.
  function contact(q,t,d,g){
    const k=I.sec(t)-start,rand=I.noise(q.seed^seed^Math.floor(d*sr));
    let skin=0,wood=0,rub=0;
    for(let j=0;j<d*sr*7&&j+k<bridge.length;j++){
      const a=j/sr,n=rand();
      skin+=.47*(n-skin);
      wood+=.035*(n-wood);
      rub+=.17*(skin-rub);
      const v=wood*1.8+rub*.55+(skin-rub)*(.07+.21*q.color);
      if(j+k>=0)bridge[j+k]+=g*q.level*q.noise*v*Math.exp(-a/d)*ease(a/.0045);
    }
  }
  contact(n,n.t,.024,n.ghost?4.3:3.84);
  for(let i=1;i<run.length;i++)if(run[i].pitch!==run[i-1].pitch)contact(run[i],run[i].t,.009,.64);
  contact(last,last.t+last.len,.017,.3*Math.exp(-(last.t+last.len-n.t)*2.4));
}

// Radiation from the cavity and plates. Lowest modes project nearly in mono.
// Frequency, bandwidth, signed gain at resonance, left/right difference.
const body=[
  [59,14,.93,.015],[81,15,.59,-.035],[102,17,.95,.04],[123,13,.92,.055],[157,19,1.13,-.065],
  [177,22,1.04,.065],[212,26,1.05,-.081],[239,22,.95,.085],[279,27,1.05,.13],[338,24,.9,-.19],
  [398,32,1.07,.2],[457,32,-1.21,.17],[502,34,1.32,-.23],[557,37,.74,.13],[638,37,1.38,.21],
  [737,42,-1.34,-.23],[844,54,1.22,-.13],[955,62,1.42,.22],[1090,80,-1.29,.2],
  [1275,92,1.4,-.35],[1469,115,1.43,.26],[1680,122,-1.46,-.25],[1931,132,1.26,.21],
  [2248,168,1.15,-.33],[2642,171,-1.12,-.25],[3120,243,.96,.33],[3654,305,.68,-.28],
  [4587,481,-.65,.26],
  [41.2,4.4,.29,.06],[55,3.9,.41,-.055],[73.42,4.9,.38,.089],[98,5.6,.29,-.078]
];
function radiate(bridge,notes,[L,R],start){
  const n=bridge.length;
  let dc=0,top=0;
  for(let j=0;j<n;j++){
    dc+=.0032*(bridge[j]-dc);
    top+=.46*(bridge[j]-dc-top);
    bridge[j]=top;
    L[start+j]=R[start+j]=.367*top;
  }
  for(const [f,bw,g,s] of body){
    const w=tau*f/sr,a=.5*Math.sin(w)*bw/f;
    const coeff=2*Math.cos(w)/(1+a),d=(1-a)/(1+a),k=.83*a*g/(1+a);
    let y=0,z=0,p=0,q=0;
    for(let j=0;j<n;j++){
      const x=bridge[j],v=coeff*y-d*z+k*(x-q);
      z=y;y=v;q=p;p=x;
      L[start+j]+=v*(1+s);R[start+j]+=v*(1-s);
    }
  }
  // Only the upper range spreads appreciably between microphone positions.
  // Reuse the bridge buffer for short reflections with a decaying return.
  let k=0,low=0;
  for(let j=0;j<n;j++){
    const i=start+j,t=i/sr;
    while(k+1<notes.length&&t>=notes[k+1].t)k++;
    const e=notes[k],p=notes[k-1];
    const pan=p&&p.pan!==e.pan?mix(p.pan,e.pan,ease((t-e.t)/.018)):e.pan;
    const mid=(L[i]+R[i])*.5;
    low+=.017*(mid-low);
    bridge[j]=mid-low;
    const a=bridge[j-83]||0,b=bridge[j-177]||0,c=bridge[j-386]||0,d=bridge[j-691]||0;
    const fade=ease((n-1-j)/(.014*sr));
    const tailA=bridge[j-893]||0,tailB=bridge[j-1124]||0,tailC=bridge[j-1577]||0;
    bridge[j]+=.262*(tailA-tailB+.53*tailC);
    const left=L[i]+.091*a-.111*b+.068*c-.047*d+.143*tailA-.094*tailB+.068*tailC;
    const right=R[i]-.103*a+.102*b-.059*c+.052*d+.111*tailA-.088*tailB-.079*tailC;
    // A linked soft knee leaves normal notes alone and keeps hard strikes
    // at extreme positions below full scale even with hard note panning.
    const peak=Math.max(Math.abs(left),Math.abs(right));
    const gain=peak>.43?(.43+.22*Math.tanh((peak-.43)/.22))/peak:1;
    L[i]=left*Math.sqrt(1-pan)*gain*fade;
    R[i]=right*Math.sqrt(1+pan)*gain*fade;
  }
}
function play(events,I,{duration,seed=742,params={}}={}){
  if(I.SR!==sr)throw RangeError('upright expects 48 kHz');
  if(!Number.isFinite(seed))throw RangeError('Invalid upright seed');
  const runs=prepare(events,I,params,seed);
  const last=runs.at(-1)?.at(-1),tail=e=>e.t+e.len+e.release+.5;
  duration??=last?tail(last):0;
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid upright duration');
  const out=I.stereo(duration);
  // Nearby notes share the body and the ringing open strings. Skip long rests.
  let from=0;
  for(let j=0;j<runs.length;j++){
    const end=tail(runs[j].at(-1));
    if(runs[j+1]?.[0].t<end)continue;
    const begin=I.sec(runs[from][0].t),stop=Math.min(out[0].length,I.sec(end));
    if(stop<=begin)break;
    const bridge=new Float64Array(stop-begin);
    for(let k=from;k<=j&&I.sec(runs[k][0].t)<stop;k++)excite(runs[k],I,bridge,begin,seed);
    radiate(bridge,runs.slice(from,j+1).flat(),out,begin);
    from=j+1;
  }
  return out;
}
module.exports={name:'upright',play};

return module.exports})();
bundle[11]=(()=>{const module={exports:{}};
// Transparent track and room processing for offline 48 kHz stereo.
// strip edits its buffers. space is a separate send and never includes the dry bus.
'use strict';
const sr=48000,tau=2*Math.PI;
const bound=(x,d,a,b)=>Number.isFinite(x)?Math.max(a,Math.min(b,x)):d;
const presets={
  // high pass (Hz), low shelf, mid (Hz), mid gain, air, threshold, ratio, attack, release, de-ess, width
  dry:    [  0,  0,  900,   0,  0,   0,  1,.020,.125,   0,1],
  vocal:  [ 75,  0, 2700, 1.1,1.8, -23,2.5,.012,.110, .57,1],
  piano:  [ 36,  0,  335,-1.1,1.2, -20,1.6,.037,.200,   0,1.05],
  bass:   [ 25, .5,  830, 1.3,  0, -21,2.6,.023,.135,   0, .45],
  drums:  [ 24, .7,  380,-1.2,1.2, -19,2.1,.027,.110,   0,1],
  bright: [ 42,  0,  430, -.7,2.2, -20,1.5,.023,.130,   0,1],
  glue:   [  0,  0,  950,   0,  0, -17,1.5,.028,.185,   0,1]
};
function check(bus){
  if(!Array.isArray(bus)||bus.length!==2||!(bus[0] instanceof Float64Array)||
     !(bus[1] instanceof Float64Array)||bus[0].length!==bus[1].length)
    throw TypeError('Expected two Float64Array channels of equal length');
}
// Normalised second-order IIR coefficients. Shelf slope is unity.
function coeff(kind,hz,db=0,Q=Math.SQRT1_2){
  const w=tau*hz/sr,c=Math.cos(w),a=Math.sin(w)/(2*Q),g=10**(db/40);
  let v;
  if(kind==='hp')v=[(1+c)/2,-1-c,(1+c)/2,1+a,-2*c,1-a];
  else if(kind==='lp')v=[(1-c)/2,1-c,(1-c)/2,1+a,-2*c,1-a];
  else if(kind==='peak')v=[1+a*g,-2*c,1-a*g,1+a/g,-2*c,1-a/g];
  else{
    const s=kind==='low'?1:-1,p=g+1,q=g-1,k=2*Math.sqrt(g)*a;
    v=[g*(p-s*q*c+k),2*g*(s*q-p*c),g*(p-s*q*c-k),p+s*q*c+k,-2*(s*q+p*c),p+s*q*c-k];
  }
  return [v[0]/v[3],v[1]/v[3],v[2]/v[3],v[4]/v[3],v[5]/v[3]];
}
function eq(bus,[b0,b1,b2,a1,a2]){
  for(const x of bus){
    let u=0,v=0;
    for(let i=0;i<x.length;i++){
      const y=b0*x[i]+u;
      u=b1*x[i]-a1*y+v;v=b2*x[i]-a2*y;x[i]=y;
    }
  }
}
// Split the top band with a complementary one-pole pair. Act only when the
// hiss has appreciable energy both in absolute level and relative to the voice.
function deEss([L,R],amount){
  const g=Math.tan(Math.PI*5150/sr),a=g/(1+g);
  const at=1-Math.exp(-1/(sr*.00078)),rel=1-Math.exp(-1/(sr*.047));
  const sense=1-Math.exp(-1/(sr*.0018));
  let left=0,right=0,power=0,top=0,cut=0;
  for(let i=0;i<L.length;i++){
    const l=L[i],r=R[i],dl=a*(l-left),dr=a*(r-right);
    const hl=l-left-dl,hr=r-right-dr;
    left+=2*dl;right+=2*dr;
    power+=sense*((l*l+r*r)*.5-power);
    top+=sense*((hl*hl+hr*hr)*.5-top);
    const fraction=top/(power+.000003);
    const target=amount*.97*Math.max(0,Math.min(1,(fraction-.112)*2.48))*top/(top+.000014);
    cut+=(target-cut)*(target>cut?at:rel);
    L[i]=l-cut*hl;R[i]=r-cut*hr;
  }
}
// Stereo-linked RMS side chain. The smoothed gain has no automatic makeup.
function compressor([L,R],threshold,ratio,attack,release,knee){
  const detector=1-Math.exp(-1/(sr*.0045));
  const at=1-Math.exp(-1/(sr*attack)),rel=1-Math.exp(-1/(sr*release));
  let power=0,gain=1,target=1;
  for(let i=0;i<L.length;i++){
    const l=L[i],r=R[i];
    power+=detector*((l*l+r*r)*.5-power);
    if((i&15)===0){
      const x=10*Math.log10(power+1e-22)-threshold;
      const over=x<=-knee*.5?0:x>=knee*.5?x:(x+.5*knee)**2/(2*knee);
      target=10**(-over*(1-1/ratio)/20);
    }
    gain+=(target-gain)*(target<gain?at:rel);
    L[i]=l*gain;R[i]=r*gain;
  }
}
function strip(bus,opts={}){
  check(bus);
  const name=opts.preset??'dry';
  if(!Object.hasOwn(presets,name))throw RangeError('Unknown mix preset '+name);
  const p=presets[name],e=opts.eq??{},c=opts.compression??{};
  if(bus[0]===bus[1])bus[1]=bus[1].slice();
  if(e!==false){
    const lc=bound(e.lowCut,p[0],0,8000),bass=bound(e.bass,p[1],-18,18),
      mid=bound(e.mid,p[3],-18,18),air=bound(e.air,p[4],-18,18);
    if(lc>=1)eq(bus,coeff('hp',lc));
    if(bass)eq(bus,coeff('low',bound(e.bassHz,120,25,1000),bass));
    if(mid)eq(bus,coeff('peak',bound(e.midHz,p[2],30,18000),mid,bound(e.q,.82,.15,10)));
    if(air)eq(bus,coeff('high',bound(e.airHz,7650,1000,18000),air));
  }
  const amount=opts.deEss===false?0:bound(opts.deEss,p[9],0,1);
  if(amount)deEss(bus,amount);
  const ratio=bound(c.ratio,p[6],1,20);
  if(c!==false&&ratio>1)compressor(bus,bound(c.threshold,p[5],-75,0),ratio,
    bound(c.attack,p[7],.0005,.5),bound(c.release,p[8],.01,3),bound(c.knee,6,0,30));
  const width=bound(opts.width,p[10],0,2),[L,R]=bus;
  if(width!==1)for(let i=0;i<L.length;i++){
    const m=(L[i]+R[i])*.5,d=(L[i]-R[i])*.5*width;
    L[i]=m+d;R[i]=m-d;
  }
  return bus;
}

// Sparse reflections followed by an eight-line feedback delay network.
// The seed fixes path lengths once per room, never as a function of audio.
function space(bus,opts={}){
  check(bus);
  const N=bus[0].length,out=[new Float64Array(N),new Float64Array(N)];
  const room=bound(opts.room,1.4,.25,4),pre=Math.round(sr*bound(opts.predelay,.034,0,.2));
  const damping=bound(opts.damping,.42,0,1);
  const early=bound(opts.early,1,0,2);
  if(pre>=N)return out;
  let seed=((opts.seed??731)^0x6a428cab)>>>0;
  function random(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296}
  const scale=.55+.45*Math.min(1.35,Math.sqrt(room/1.4));
  const taps=[ [1.5,.196,-.58],[4.9,.174,.78],[8.3,.142,.18],[12.9,.121,-.85],
    [17.6,.113,.53],[21.8,.098,-.31],[27.6,.090,.93],[31.1,.08,-.68],
    [37.5,.068,.39],[43.6,.055,-.96],[50.9,.050,.74],[55.8,.037,-.07] ];
  const dt=new Int32Array(taps.length),gl=new Float64Array(taps.length),gr=gl.slice();
  for(let j=0;j<taps.length;j++){
    const [t,g,p]=taps[j];
    dt[j]=Math.round(48*scale*(t+.84*random()));
    gl[j]=g*Math.sqrt(1-p);gr[j]=g*Math.sqrt(1+p);
  }
  const lengths=[1001,1217,1423,1607,1777,2027,2293,2551];
  const lines=[],idx=new Int32Array(8),v=new Float64Array(8),low=v.slice(),feedback=v.slice(),emit=v.slice();
  for(let j=0;j<8;j++){
    const n=Math.round((lengths[j]+101*random())*scale)|1;
    lines.push(new Float64Array(n));
    feedback[j]=Math.exp(-Math.log(1000)*n/(room*sr));
    emit[j]=Math.sqrt(1-feedback[j]**2);
  }
  // Independent short allpass cascades diffuse attacks before recirculation.
  const ap=[79,101,167,211,293,349,463,517].map(n=>new Float64Array(Math.round(n*scale+23*random())|1));
  const pointer=new Int32Array(8);
  const memoryL=new Float64Array(4096),memoryR=memoryL.slice();
  const [L,R]=out;
  L.set(bus[0].subarray(0,N-pre),pre);R.set(bus[1].subarray(0,N-pre),pre);
  eq(out,coeff('hp',130));eq(out,coeff('lp',15100-8500*damping));
  const pole=1-Math.exp(-tau*(5200-3300*damping)/sr);
  const absorb=.07+.81*damping;
  const narrow=1-Math.exp(-tau*154/sr);
  let bassSide=0;
  for(let i=pre;i<N;i++){
    const mid=.5*(L[i]+R[i]),side=.5*(L[i]-R[i]);
    memoryL[i&4095]=mid+.68*side; memoryR[i&4095]=mid-.68*side;
    let el=0,er=0;
    for(let j=0;j<dt.length;j++){
      const back=(i-dt[j])&4095;
      el+=gl[j]*memoryL[back];er+=gr[j]*memoryR[back];
    }
    let u=mid+.84*side,w=mid-.84*side;
    for(let j=0;j<8;j++){
      const b=ap[j],p=pointer[j],x=(j&1)?w:u;
      const y=b[p]-.60*x;
      b[p]=x+.60*y;pointer[j]=(p+1===b.length)?0:p+1;
      if(j&1)w=y;else u=y;
    }
    let center=0,spread=0;
    for(let j=0;j<8;j++){
      const y=lines[j][idx[j]],tap=y*emit[j];
      center+=(j&1)?-tap:tap;spread+=(j&4)?tap:-tap;
      low[j]+=pole*(y-low[j]);
      v[j]=feedback[j]*(y+absorb*(low[j]-y));
    }
    // Orthogonal feedback is a normalised 8-point Hadamard transform.
    const a=v[0]+v[1],b=v[0]-v[1],c=v[2]+v[3],d=v[2]-v[3],
          e=v[4]+v[5],f=v[4]-v[5],g=v[6]+v[7],h=v[6]-v[7];
    v[0]=a+c+e+g+u;v[1]=b+d+f+h-w;v[2]=a-c+e-g-u;v[3]=b-d+f-h+w;
    v[4]=a+c-e-g-u;v[5]=b+d-f-h+w;v[6]=a-c-e+g+u;v[7]=b-d-f+h-w;
    for(let j=0;j<8;j++){
      const x=lines[j],p=idx[j];
      x[p]=.3535533905932738*v[j];idx[j]=(p+1===x.length)?0:p+1;
    }
    // Reduce side energy near the bottom of the room without touching its mono sum.
    const middle=.5*early*(el+er)+.53*center,edge=.5*early*(el-er)+.43*spread;
    bassSide+=narrow*(edge-bassSide);
    const image=edge-.8*bassSide;
    L[i]=middle+image;
    R[i]=middle-image;
  }
  return out;
}

// Offline complementary band. A forward and a backward pass avoid shifting
// the phase when subtracting a little of the selected range from the dry bus.
function bandPart(input,[low,high]){
  const x=input.slice();
  for(const [kind,hz] of [['hp',low],['lp',high]]){
    if(hz===0||hz===sr/2)continue;
    const c=coeff(kind,hz);
    eq([x],c);x.reverse();eq([x],c);x.reverse();
  }
  return x;
}
module.exports={strip,space,bandPart};

return module.exports})();
bundle[10]=(()=>{const module={exports:{}};
'use strict';
// Shape the conflict, not the whole mix. The written player's performed
// onsets trigger the controller, independently of faders and track order.
const {bandPart}=bundle[11];
const sr=48000;
function config(v,target,ids){
  if(v==null||v===false)return;
  const bad=m=>{throw Error(target+' duck: '+m)};
  if(typeof v!=='object'||Array.isArray(v))bad('use {from:"kick",depth:4}');
  for(const k of Object.keys(v))if(!['from','depth','attack','hold','release','releaseBeats','cover','band','follow'].includes(k))bad('unrecognized control '+k);
  const from=[].concat(v.from);
  if(!from.length||new Set(from).size!==from.length)bad('use distinct sources');
  for(const id of from)if(id===target||!ids.has(id))bad('choose another track as source, got '+id);
  const number=(name,value,min,max)=>{
    if(!Number.isFinite(value)||value<min||value>max)bad(name+' should be '+min+'…'+max);
    return value;
  };
  const band=v.band??[0,sr/2];
  if(!Array.isArray(band)||band.length!==2)bad('band should be [low Hz,high Hz]');
  if(band[0]!==0)number('band bottom',band[0],15,20000);
  if(band[1]!==sr/2)number('band top',band[1],20,22000);
  if(band[0]>=band[1])bad('band edges out of order');
  if(v.cover!=null&&typeof v.cover!=='boolean')bad('cover must be true or false');
  if(v.releaseBeats!=null&&v.release!=null)bad('choose seconds or beats for release');
  return {from,band:band.slice(),cover:v.cover??false,depth:number('depth',v.depth??4,0,48),
    attack:number('attack',v.attack??.008,.001,.5),hold:number('hold',v.hold??.042,0,5),
    release:number('release',v.release??.17,.002,10),follow:number('follow',v.follow??0,0,1),
    releaseBeats:v.releaseBeats==null?null:number('releaseBeats',v.releaseBeats,.01,16)};
}
const curve=t=>t<=0?0:t>=1?1:t*t*(3-2*t);
function pulses(plan,c){
  const out=[];
  for(const id of c.from){
    const track=plan.tracks.find(t=>t.id===id);
    for(const e of track.performed.events)out.push({t:e.t,dur:e.dur,velocity:e.velocity});
    for(const line of track.lines){
      const syll=line.plan.syll;
      for(const [j,s] of syll.entries()){
        const t=line.offset+s.begin,stop=line.offset+(syll[j+1]?.begin??line.plan.ts);
        out.push({t,dur:stop-t,velocity:1});
      }
    }
  }
  return out.sort((a,b)=>a.t-b.t);
}
function apply(bus,plan,c,target){
  if(!c||!c.depth)return;
  const list=pulses(plan,c),amount=new Float32Array(bus[0].length);
  let max=0,active=0;
  for(const e of list){
    const t=e.t,first=t-c.attack;
    const stop=t+(c.cover?e.dur:0)+c.hold;
    const end=c.releaseBeats==null?stop+c.release:plan.time(plan.beatAt(stop)+c.releaseBeats);
    const i0=Math.max(0,Math.floor(first*sr)),i1=Math.min(amount.length,Math.ceil(end*sr));
    if(i1<=i0)continue;
    active++;
    const depth=c.depth*(1-c.follow+c.follow*e.velocity);
    // A chord counts once. Retriggering should never compound attenuation.
    for(let i=i0;i<i1;i++){
      const s=i/sr;
      const db=depth*(s<t?curve((s-first)/c.attack):s<stop?1:curve((end-s)/(end-stop)));
      if(db>amount[i])amount[i]=db;
    }
  }
  if(active){
    const full=c.band[0]===0&&c.band[1]===sr/2;
    for(let i=0;i<amount.length;i++)if(amount[i]){
      max=Math.max(max,amount[i]);amount[i]=10**(-amount[i]/20)-1;
    }
    for(const row of bus){
      const layer=full?row:bandPart(row,c.band);
      for(let i=0;i<amount.length;i++)if(amount[i])row[i]+=layer[i]*amount[i];
    }
  }
  return {target,from:c.from,band:c.band,maxGainReductionDb:max,triggerEvents:active};
}
module.exports={config,apply,pulses};

return module.exports})();
bundle[12]=(()=>{const module={exports:{}};
'use strict';
// Find one independent line against already written parts. Only the pitches
// change. All costs are editable musical assumptions, never listening scores.
const EPS=1e-8;
const chromatic=Array.from({length:12},(_,i)=>i);
const colour=[.48,3,1.42,0,0,.33,1.65,.19,0,0,.93,2.18];
const defaults={harmony:1,contour:.38,steps:.85,leap:.34,repeat:.82,
  turn:.46,recover:1.25,contrary:.77,parallel:1.32};
function check(ok,msg){if(!ok)throw Error('counterline: '+msg)}
function price(value,label){
  check(Number.isFinite(value)||value===Infinity,label+' must return a number or Infinity');
  return value;
}
function timing(ev,where,muted=false){
  const [beat,,length,velocity=.7]=Array.isArray(ev)?ev:[];
  check(Number.isFinite(beat)&&Number.isFinite(length)&&length>=.0001&&Number.isFinite(beat+length),
    'expected [beat, pitch, length, ...] in '+where);
  check(Number.isFinite(velocity)&&velocity<=1&&(muted?velocity>=0:velocity>0),
    'invalid velocity in '+where+' (leave gaps for rests)');
  return {beat,length,velocity};
}
function written(against,pitch){
  const parts=Array.isArray(against)?{lead:against}:against;
  check(parts&&typeof parts==='object','against needs events or named event lists');
  const notes=[];
  for(const [part,events] of Object.entries(parts)){
    check(Array.isArray(events),'expected events in '+part);
    for(const ev of events){
      const {beat,length,velocity}=timing(ev,part,true);
      if(!velocity)continue;
      const keys=[].concat(ev[1]);
      check(keys.length,'empty chord in '+part);
      for(const key of keys)notes.push({part,other:pitch(key),start:beat,end:beat+length});
    }
  }
  return notes;
}
// Reference every pitch while it actually sounds. Direction is less clear
// when the other hand has a chord, so count it only for single-note onsets.
function overlap(notes,beat,length,previous){
  const contacts=[],onset=new Map(),motions=[];
  for(const {part,other,start,end} of notes){
    const at=Math.max(beat,start),duration=Math.min(beat+length,end)-at;
    if(duration<=EPS)continue;
    contacts.push({part,other,at,duration});
    if(at<=beat+EPS)onset.set(part,onset.has(part)?null:other);
  }
  for(const [part,other] of onset){
    const from=previous?.get(part);
    if(other!=null&&from!=null)motions.push({part,other,from,step:other-from});
  }
  return {contacts,onset,motions};
}
function target(points,beat){
  if(!points.length)return null;
  const i=points.findIndex(([at])=>at>=beat);
  if(i<0)return points.at(-1)[1];
  if(!i)return points[0][1];
  const [a,x]=points[i-1],[b,y]=points[i];
  return x+(beat-a)*(y-x)/(b-a);
}
function counterline({pitch},spec={}){
  const {line,against=[],range,scale=chromatic,contour=[],steps,harmony,move,
    weights={},alternatives=0,spread=2.5}=spec;
  check(Array.isArray(line)&&line.length,'write a line with at least one event');
  check(Array.isArray(range)&&range.length===2,'give a range [low, high]');
  const [lo,hi]=range.map(pitch);
  check(lo<=hi,'range must ascend');
  check(Array.isArray(contour),'contour needs [beat, pitch] points');
  const shape=contour.map((p,i)=>{
    check(Array.isArray(p)&&Number.isFinite(p[0])&&(!i||p[0]>contour[i-1][0]),'contour beats must increase');
    return [p[0],pitch(p[1])];
  });
  check(steps===undefined||Array.isArray(steps)&&steps.length===line.length-1&&
    steps.every(v=>v===null||Number.isFinite(v)),'steps needs one semitone change or null per gap');
  check(harmony===undefined||typeof harmony==='function','harmony needs a function');
  check(move===undefined||typeof move==='function','move needs a function');
  check(Number.isInteger(alternatives)&&alternatives>=0&&Number.isFinite(spread)&&spread>0,
    'use a nonnegative integer for alternatives and a positive spread');
  check(weights&&typeof weights==='object'&&!Array.isArray(weights),'weights needs named amounts');
  const w={...defaults};
  for(const [key,value] of Object.entries(weights)){
    check(Object.hasOwn(defaults,key)&&Number.isFinite(value),'invalid weight '+key);
    w[key]=value;
  }
  const notes=written(against,pitch);
  function choices(value,slot){
    let pool=[];
    if(value===null){
      const keys=typeof scale==='function'?scale(slot):scale;
      check(Array.isArray(keys),'scale needs an array at beat '+slot.beat);
      for(const key of keys){
        for(let p=pitch(key)%12;p<=hi;p+=12)if(p>=lo)pool.push(p);
      }
    }else{
      pool=[].concat(value).map(pitch);
      check(pool.every(p=>p>=lo&&p<=hi),'pitch outside range at beat '+slot.beat);
    }
    check(pool.length,'no pitches available at beat '+slot.beat);
    return [...new Set(pool)].sort((a,b)=>a-b);
  }
  const rows=[];
  for(const [i,ev] of line.entries()){
    const {beat,length}=timing(ev,'line '+i);
    if(i)check(beat>=line[i-1][0]+line[i-1][2]-EPS,'overlap or unordered line at beat '+beat);
    const slot={i,beat,length},aim=target(shape,beat);
    const {contacts,onset,motions}=overlap(notes,beat,length,rows.at(-1)?.onset);
    const candidates=choices(ev[1],slot).map(p=>{
      let cost=aim===null?0:w.contour*Math.abs(aim-p);
      const heard=contacts.map(c=>{
        const distance=p-c.other,interval=Math.abs(distance)%12;
        const base=colour[Math.round(interval)%12];
        const pair={...c,distance,interval,base};
        const rate=harmony?price(harmony({...slot,pitch:p,...pair}),'harmony'):base;
        if(rate===Infinity)cost=Infinity;
        else cost+=w.harmony*rate*c.duration;
        return pair;
      });
      return {pitch:p,cost,heard};
    });
    rows.push({...slot,candidates,onset,motions});
  }
  function transition(row,prior,p,heard){
    const {i,beat,length,motions}=row,from=prior.pitch;
    const step=i?p-from:null,lastStep=i>1?from-prior.prev.pitch:null;
    let cost=move?price(move({i,beat,length,pitch:p,from,step,lastStep,motions,
      heard,previous:prior.heard}),'move'):0;
    if(!i||cost===Infinity)return cost;
    const size=Math.abs(step);
    cost+=size?w.leap*Math.max(0,size-2):w.repeat;
    const wanted=steps?.[i-1];
    if(wanted!=null)cost+=w.steps*Math.abs(step-wanted);
    if(lastStep!=null){
      const opposite=lastStep*step<0;
      if(Math.abs(lastStep)<=2&&opposite)cost+=w.turn;
      if(Math.abs(lastStep)>=5&&!(opposite&&size<=2))cost+=w.recover;
    }
    for(const other of motions){
      if(other.step*step<=0)continue;
      cost+=w.contrary;
      const interval=Math.abs(p-other.other)%12;
      if(step===other.step&&(interval===0||interval===7))cost+=w.parallel;
    }
    return cost;
  }
  // Exact second-order dynamic program. For any two paths ending on the same
  // pair of pitches all future costs coincide, so keep the cheaper prefix.
  const paths=[];
  function solve(){
    let states=[{pitch:null,cost:0,heard:[]}];
    for(const row of rows){
      const next=[];
      for(const {pitch:p,cost,heard} of row.candidates){
        if(cost===Infinity)continue;
        let local=cost;
        for(const path of paths)local+=spread*Math.max(0,1-Math.abs(p-path[row.i].pitch)/4);
        const best=new Map();
        for(const prior of states){
          const total=prior.cost+local+transition(row,prior,p,heard);
          if(total<(best.get(prior.pitch)?.cost??Infinity))
            best.set(prior.pitch,{pitch:p,cost:total,prev:prior,heard});
        }
        for(const state of best.values())next.push(state);
      }
      check(next.length,'no legal path through beat '+row.beat+' (event '+row.i+')');
      states=next;
    }
    let cursor=states.reduce((a,b)=>b.cost<a.cost?b:a);
    const path=[];
    while(cursor.prev){path.push(cursor);cursor=cursor.prev}
    return path.reverse();
  }
  for(let n=0;n<=alternatives;n++){
    const path=solve();
    if(paths.some(old=>old.every((q,i)=>q.pitch===path[i].pitch)))break;
    paths.push(path);
  }
  const take=path=>line.map((ev,i)=>{
    const out=ev.slice();out[1]=path[i].pitch;
    if(out[4])out[4]={...out[4]};
    return out;
  });
  const trace=paths[0].map(({pitch,heard,prev},i)=>({beat:rows[i].beat,pitch,step:i?pitch-prev.pitch:null,
    heard,motions:rows[i].motions}));
  return {events:take(paths[0]),alternatives:paths.slice(1).map(take),trace};
}
module.exports={counterline};

return module.exports})();
bundle[14]=(()=>{const module={exports:{}};
// One guitar, standard tuning. Count strings from high E. Times here are
// compiled seconds. Fret numbers are physical positions, before any bends.
'use strict';
const open=[0,64,59,55,50,45,40];
const sr=48000,frame=t=>Math.round(t*sr);
const ranges={
  brightness:[.54,0,1],mute:[0,0,1],noise:[.46,0,1],position:[null,.03,.35],
  vibrato:[null,0,1],vibratoDelay:[null,0,4],rate:[null,2,10],slide:[0,0,.8],
  pickup:[null,0,1],attack:[null,.0005,1],release:[null,.008,.6],strum:[null,0,.05],
  drive:[null,0,1],tone:[.52,0,1],pan:[0,-1,1]
};
function bend(values,label){
  if(typeof values==='number')values=[[0,0],[.38,values]];
  if(!Array.isArray(values)||!values.length)throw RangeError(label+' bend needs semitones or [[fraction,semitones], ...]');
  let previous=-1;
  for(const pair of values){
    if(!Array.isArray(pair)||pair.length!==2||!pair.every(Number.isFinite)||
      pair[0]<=previous||pair[0]<0||pair[0]>1||Math.abs(pair[1])>5)
      throw RangeError(label+' bend needs increasing fractions 0–1 and semitones −5…5');
    previous=pair[0];
  }
  return values[0][0]>0?[[0,0],...values]:values;
}
function parse(events,params){
  const notes=[];
  for(const [i,n] of events.entries()){
    const e={...params,...n},label='guitar note '+i+(e.beat==null?'':' at beat '+e.beat);
    const {t,pitch,velocity,seed,string,amp='clean'}=e,len=e.len??e.dur;
    const stroke=e.stroke??(e.slide>0?'legato':'pick');
    if(![t,pitch,velocity,len,seed??0].every(Number.isFinite)||t<0||pitch<40||pitch>88||len<=0||velocity<0||velocity>1)
      throw RangeError(label+' needs t ≥ 0, pitch 40–88, positive length, velocity 0–1 and a numeric seed');
    if(!['pick','up','down','finger','legato','ghost'].includes(stroke))
      throw RangeError(label+' stroke must be pick, up, down, finger, legato or ghost');
    if(!['clean','driven'].includes(amp))throw RangeError(label+' amp must be clean or driven');
    const q={t,pitch,velocity,seed,len,stroke,amp,label,string,bend:bend(e.bend??0,label)};
    for(const [key,[d,lo,hi]] of Object.entries(ranges)){
      const value=e[key]??d;
      if(value!==null&&(!Number.isFinite(value)||value<lo||value>hi))
        throw RangeError(label+' '+key+' must be in '+lo+'…'+hi);
      q[key]=value;
    }
    if(q.slide>0&&stroke!=='legato')throw RangeError(label+' use slide on a legato arrival');
    if(string!=null&&(!Number.isInteger(string)||string<1||string>6||pitch<open[string]||pitch>open[string]+24))
      throw RangeError(label+' cannot play pitch '+pitch+' on string '+string+' (1 high E to 6 low E, frets 0–24)');
    if(!velocity)continue;
    notes.push(q);
  }
  return notes.sort((a,b)=>frame(a.t)-frame(b.t)||a.pitch-b.pitch||(b.string??0)-(a.string??0)||(a.seed??0)-(b.seed??0));
}

// Enumerate possible voicings of this attack. Penalize crossed strings and
// large stretches, but leave deliberate unisons and unusual shapes available.
function voicings(notes){
  const out=[],shape=[];
  function walk(i,mask,lo,hi,cost){
    if(i===notes.length){
      out.push({shape:shape.slice(),fret:hi?(lo+hi)/2:0,cost:cost+Math.max(0,hi-lo-3.5)**2*1.45});
      return;
    }
    const n=notes[i];
    for(let s=6;s>=1;s--){
      const f=n.pitch-open[s];
      if((n.string!=null&&s!==n.string)||(mask&(1<<s))||f<0||f>24)continue;
      const extra=(i&&shape[i-1]<s?7:0)+(f===0?0:.08+.046*Math.abs(f-4)+.045*Math.max(0,f-9));
      shape[i]=s;
      walk(i+1,mask|(1<<s),f?Math.min(lo,f):lo,Math.max(hi,f),cost+extra);
    }
  }
  walk(0,0,25,0,0);
  if(!out.length)throw RangeError(notes[0].label+' chord needs separate playable strings. Split the part or change the voicing');
  return out;
}

// Keep alternative hand positions alive until the next notes clarify the
// phrase. A request for a slide on string 2 can decide the previous fingering.
function choose(groups){
  let states=[{cost:0,held:Array(7),fret:0}],last=-Infinity;
  for(const group of groups){
    const at=group[0].t,options=voicings(group);
    const winners=new Map();
    for(const prev of states)for(const option of options){
      const {shape,fret}=option;
      let cost=prev.cost+option.cost;
      if(prev.fret&&fret)cost+=.32*Math.abs(fret-prev.fret)*Math.max(0,1.1-(at-last));
      for(let i=0;i<group.length;i++){
        const q=group[i],p=prev.held[shape[i]];
        const left=p?p.t+p.len-at:-Infinity;
        if(q.stroke==='legato'){
          if(!p||left<-.03000001||p.stroke==='ghost'){cost=Infinity;break}
          const jump=Math.abs(q.pitch-p.pitch);
          cost+=.06*jump+(q.slide?0:.3*Math.max(0,jump-4));
        }else if(left>1/sr&&p.pitch!==q.pitch)cost+=3+12*Math.min(1,left);
        else if(p&&left>-.13&&p.pitch===q.pitch)cost-=.45;
      }
      if(!Number.isFinite(cost))continue;
      const held=prev.held.slice();
      group.forEach((n,i)=>{held[shape[i]]=n});
      const key=held.map((q,s)=>q&&q.t+q.len>=at-.031?s+'/'+q.id:'').join(',');
      if(!winners.has(key)||winners.get(key).cost>cost)
        winners.set(key,{cost,held,fret:fret||prev.fret,shape,prev});
    }
    if(!winners.size){
      const n=group.find(q=>q.stroke==='legato');
      throw RangeError(n.label+' needs a sounding note on the same string for legato (gap up to 30 ms). Pick the arrival or adjust the fingering');
    }
    states=Array.from(winners.values()).sort((a,b)=>a.cost-b.cost).slice(0,32);
    last=at;
  }
  let chosen=states[0];
  for(let i=groups.length-1;i>=0;i--){
    const group=groups[i];
    group.forEach((q,j)=>{q.string=chosen.shape[j];q.fret=q.pitch-open[q.string]});
    chosen=chosen.prev;
  }
}
function plan(events,params={}){
  const notes=parse(events,params),groups=[];
  for(const [id,n] of notes.entries()){
    n.id=id;
    if(!groups.length||frame(groups.at(-1)[0].t)!==frame(n.t))groups.push([]);
    groups.at(-1).push(n);
  }
  choose(groups);
  let previous=-Infinity,up=false;
  for(let j=0;j<groups.length;j++){
    const group=groups[j],n=group[0];
    const chord=group.length>1;
    if(group.some(q=>q.stroke==='up'))up=true;
    else if(chord||n.stroke!=='pick'||n.t-previous>.205)up=false;
    else up=!up;
    const roll=n.strum??(group.some(q=>q.stroke==='finger'||q.stroke==='legato')?0:.0075);
    // Reserve at least half of every written gate and the space to the next
    // attack, even on a rapid rake. Keep chord releases together.
    const room=Math.min((groups[j+1]?.[0].t??Infinity)-n.t,...group.map(q=>q.len));
    const step=Math.min(roll,.5*room/Math.max(1,group.length-1));
    const strum=group.slice().sort((a,b)=>up?a.string-b.string:b.string-a.string);
    strum.forEach((q,i)=>{
      q.at=q.t+step*i;
      q.gate=q.len-step*i;
      q.direction=q.stroke==='up'||q.stroke==='pick'&&up?-1:1;
    });
    previous=n.t;
  }
  const last=Array(7);
  for(const n of notes){
    const p=last[n.string];
    if(p){
      const gap=n.at-p.at;
      if(frame(n.at)<=frame(p.at))throw RangeError(n.label+' attacks the same string too soon');
      p.gate=n.stroke==='legato'?gap:Math.min(p.gate,gap);
    }
    last[n.string]=n;
  }
  return notes;
}
function fingering(events,params={}){
  return plan(events,params).map(({t,at,gate,pitch,string,fret,stroke,direction})=>
    ({t,at,gate,pitch,string,fret,stroke:stroke==='pick'?(direction===1?'down':'up'):stroke}));
}
module.exports={plan,fingering};

return module.exports})();
bundle[15]=(()=>{const module={exports:{}};
// Two transverse planes of a steel string. Modal state stores velocity and
// displacement times angular frequency. The microphone is in amp.cjs.
'use strict';
const sr=48000,pi=Math.PI,tau=2*pi,block=48;
const unit=x=>Math.max(0,Math.min(1,x));
const smooth=x=>{x=unit(x);return x*x*(3-2*x)};
const lerp=(a,b,x)=>a+(b-a)*x;
const stiffness=[0,.000013,.000027,.000058,.000017,.000026,.000042];
const split=[0,.00079,.00119,.00149,.00114,.00104,.00087];

function prepare(notes,I,seed){
  const active=Array(7),runs=[];
  for(const n of notes){
    const r=I.noise(Math.imul(0xaf37bc2b,n.seed??n.id+23)^seed^0x28f013);
    n.start=I.sec(n.at);n.stop=Math.max(n.start+1,I.sec(n.at+n.gate));
    n.random=r;
    n.surface=I.noise(Math.imul(0xb2d32b17,n.seed??n.id+89)^seed^0x6751);
    n.frets=I.noise(Math.imul(0x7d31a5e9,n.seed??n.id+11)^seed^0x9371);
    n.finger=n.stroke==='finger';n.ghost=n.stroke==='ghost';
    n.color=unit(n.brightness+.27*(n.velocity-.6)+.063*r()-(n.finger?.26:0));
    n.tune=1.9*r()+(n.fret?1.1:0);
    n.phase=pi*r();
    n.lag=Math.round(sr/I.hz(n.pitch));
    const point=.162-.099*n.color+.014*r(),lift=(.125+.029*r())*(1-.69*n.mute);
    const delay=.177+.049*r(),rate=5.51+.58*r();
    n.rate??=rate;n.vibratoDelay??=delay;
    n.vibrato??=smooth((n.gate-.33)/.58)*(n.fret?.28:.07);
    n.position??=point;
    n.attack??=n.finger?.0055:.0025;
    n.release??=lift;
    n.pickup??=n.amp==='driven'?.89:.38;
    n.drive??=n.amp==='driven'?.79:.145;
    const run=active[n.string],p=run?.at(-1);
    if(n.stroke==='legato'){
      run.push(n);
      n.jump=n.pitch-p.pitch;
      n.shift=Math.min(Math.round(n.slide*sr),Math.floor(.75*(p.stop-p.start)));
      p.next=n;
    }else{
      if(p)p.release=Math.min(p.release,.007+(n.start-p.stop)/sr);
      active[n.string]=[n];runs.push(active[n.string]);
    }
  }
  return runs;
}
function bend(points,u){
  for(let j=1;j<points.length;j++){
    const [b,y]=points[j];
    if(b<u)continue;
    const [a,x]=points[j-1];
    return lerp(x,y,smooth((u-a)/(b-a)));
  }
  return points.at(-1)[1];
}
// Stretch at the attack relaxes quickly. Fretting shortens the string. A bend
// changes tension without moving the pickup or finger along the neck.
function hand(n,i){
  const age=Math.max(0,i-n.start)/sr,u=unit(age/n.gate);
  const depth=n.vibrato*smooth((age-n.vibratoDelay)/.155);
  const cycle=tau*(n.rate*age+.042*Math.sin(tau*1.38*age+n.phase));
  const shake=depth*(.39*Math.sin(cycle)+.061*Math.sin(2*cycle-.8)+.08);
  const tension=(.035+.205*n.velocity**2)*Math.exp(-age/.039);
  const grip=n.fret?.019*Math.sin(tau*2.81*age+n.phase)*Math.exp(-age/.27):0;
  return n.tune*.01+bend(n.bend,u)+tension+shake+grip;
}
function control(n,i,I){
  const q=n.next,start=q?.start-q?.shift;
  let pitch=n.pitch,fret=n.fret,b=hand(n,i),pickup=n.pickup,mute=n.mute,slip=0;
  if(q?.shift&&i>=start){
    const u=unit((i-start)/q.shift),travel=.41*u+.59*smooth(u);
    const straight=lerp(n.fret,q.fret,travel);
    // A sliding finger catches the crowns of successive frets.
    const w=straight-.104*Math.sin(tau*straight);
    pitch+=w-n.fret;fret=w;
    b=lerp(b,hand(q,q.start),travel);
    pickup=lerp(pickup,q.pickup,travel);
    mute=lerp(mute,q.mute,travel);
    slip=Math.sin(pi*u)*Math.min(1,Math.abs(q.jump)/2);
  }
  const ratio=2**(fret/12);
  return {f:I.hz(pitch+b),ratio,fret,stiff:stiffness[n.string]*ratio*ratio,pickup,mute,slip};
}
function sense(h,ratio,pickup){
  // A fixed pole piece sees different nodes as the speaking length changes.
  // Blend the neck and bridge coils. Their electrical lows have unequal gain.
  const neck=Math.sin(h*pi*.219*ratio),bridge=Math.sin(h*pi*.051*ratio);
  return lerp(neck,1.43*bridge,pickup);
}
function modeFrequency(c,h){
  return h*c.f*Math.sqrt(1+c.stiff*(h*h-1));
}
function sinc(x){return Math.abs(x)<1e-8?1:Math.sin(pi*x)/(pi*x)}
// Re-expand the vibrating segment on a hammer-on. Pinning the far end
// removes a linear displacement. A pull-off exposes the resting segment
// behind the old finger. A slide needs neither projection nor a fresh pick.
function refret(plane,old,now){
  const {x,y}=plane,rx=x.slice(),ry=y.slice(),ratio=old.ratio/now.ratio;
  for(let h=1;h<x.length;h++){
    let pos=0,vel=0;
    const freq=modeFrequency(now,h);
    for(let m=1;m<x.length;m++){
      if(!rx[m]&&!ry[m])continue;
      const a=ratio<=1?m*ratio:h/ratio,b=ratio<=1?h:m;
      const over=(sinc(a-b)-sinc(a+b))/Math.max(1,ratio);
      const pin=ratio<=1?2*(h%2?-1:1)*Math.sin(a*pi)/(h*pi):0;
      pos+=rx[m]*(over+pin)*freq/modeFrequency(old,m);
      vel+=ry[m]*over;
    }
    x[h]=.81*pos;y[h]=.81*vel;
  }
}

// A triangular displacement gives sin(k * pick point) / k after conversion
// to velocity. Softer material rounds the corner before the pick lets go.
function pluck(n,c,planes,legato){
  const r=n.random,down=n.direction,hammer=n.jump>0;
  const p=legato?(hammer?.875:.742):Math.min(.69,c.ratio*n.position);
  const width=legato?2900:1560+10470*n.color**1.42;
  const stiff=n.finger?.53:1;
  let power=0;
  const modes=new Float64Array(planes[0].x.length);
  for(let h=1;h<modes.length;h++){
    const f=modeFrequency(c,h);
    const roll=1/Math.sqrt(1+(f/width)**3.5);
    const a=modes[h]=Math.sin(h*pi*p)/h*roll*(1+.078*r());
    power+=(a*sense(h,c.ratio,c.pickup))**2;
  }
  const level=.154*n.velocity**1.27*(n.finger?.91:1)*(n.ghost?.63:1)*(legato?(hammer?.6:.73):1);
  const g=down*level/Math.sqrt(.014+power);
  const angle=.1+.17*r(),shear=(.11+.09*r())*stiff;
  for(const [j,{x,y}] of planes.entries()){
    for(let h=1;h<x.length;h++){
      const a=modes[h]*g*(j?.27+.117*r():1);
      const phase=angle+shear*h+.054*h*r()+(j?.94+1.12*r():0);
      x[h]+=a*Math.cos(phase);y[h]+=a*Math.sin(phase);
    }
  }
}

// Rotation at audio rate with losses, coil location and hand path updated
// every millisecond. The two planes beat differently on each string.
function vibrate(n,a,b,planes,dst,board,from,to){
  const muted=n.ghost?43:13*a.mute**2;
  // The vibrating string touches each successive crown during a shift.
  // Apply a small displacement near the fret, without resetting velocity.
  const catchFret=a.slip&&Math.round(a.fret)!==Math.round(b.fret)?
    n.next.velocity*(.046+.015*n.next.frets())/Math.max(1,Math.abs(n.next.jump)**.46):0;
  for(let h=1;h<planes[0].x.length;h++){
    const freq=.5*(modeFrequency(a,h)+modeFrequency(b,h));
    const phase=tau*freq/sr,unitF=freq/1000;
    const damping=.55+.086*(h-1)+.30*unitF+.5*unitF**1.57+
      muted*(1+.41*Math.sqrt(h))+a.slip*(.88+.27*h);
    const gain=sense(h,a.ratio,a.pickup),move=(sense(h,b.ratio,b.pickup)-gain)/(to-from);
    const limit=smooth((16000-freq)/3800);
    for(let p=0;p<planes.length;p++){
      const {x,y,loss}=planes[p];
      if(h>=x.length)continue;
      let u=x[h],v=y[h];
      if(catchFret&&!p)u+=catchFret*Math.sin(pi*.901*h)/(h**1.27*(1+unitF*unitF));
      if(u*u+v*v<1e-16)continue;
      const angle=p?phase*(1+split[n.string]):phase;
      const r=Math.exp(-damping*loss[h]/sr),co=r*Math.cos(angle),si=r*Math.sin(angle);
      const fret=Math.sin(pi*.942*h)/(h*.181)*(p?.18:1);
      for(let i=from,g=gain;i<to;i++,g+=move){
        dst[i]+=v*g*limit;
        board[i]+=u*fret*limit;
        const z=co*u-si*v;
        v=si*u+co*v;u=z;
      }
      x[h]=u;y[h]=v;
    }
  }
}
function plane(count,r,damp){
  const x=new Float64Array(1+count),y=x.slice();
  return {x,y,loss:x.map(()=>damp*(1+.23*r()))};
}

function excite(run,I,bus,start,seed){
  const first=run[0],last=run.at(-1),origin=first.start;
  const finish=last.stop+I.sec(last.release),len=Math.min(finish,start+bus.length)-origin;
  if(len<=0)return;
  const r=I.noise(Math.imul(first.seed??first.id+109,0x85ba3f7)^seed);
  // A later change of pitch must not change the random choices of the pick
  // or the mode count of the first attack. Size for the entire open string.
  const modes=Math.min(96,Math.ceil(11000/I.hz(first.pitch-first.fret)));
  const planes=[plane(modes,r,1),plane(Math.min(modes,19),r,.71)];
  const x=new Float64Array(len),board=new Float64Array(len);
  let previous;
  for(const n of run){
    const at=n.start-origin,to=Math.min(len,n===last?finish-origin:n.stop-origin);
    if(at>=to)break;
    let c=control(n,n.start,I);
    if(previous&&!n.shift&&n.jump!==0)for(const plane of planes)refret(plane,previous,c);
    if(!previous||!n.shift&&n.jump!==0)pluck(n,c,planes,!!previous);
    for(let i=at;i<to;i+=block){
      const end=Math.min(i+block,to),next=control(n,end+origin,I);
      vibrate(n,c,next,planes,x,board,i,end);c=next;
    }
    previous=c;
  }
  // Pick scrape, short fret buzz, shifting a finger over the windings and the
  // sound of damping the string. All noise belongs to an individual contact.
  let rasp=0,wood=0,grit=0,finger=0,squeak=0,res=0,pre=0,trail=0,k=0;
  let tap=0,metal=0,edge=0,air=0,loud=0;
  const wire=new Float64Array(1024);
  for(let i=0;i<len;i++){
    const j=i+origin;
    while(k+1<run.length&&j>=run[k+1].start)k++;
    const n=run[k],q=n.next,age=(j-n.start)/sr,elapsed=i/sr;
    const rn=n.surface(),speed=n.velocity;
    const slide=q?.shift&&j>q.start-q.shift?Math.sin(pi*(q.start-j)/q.shift):0;
    const v=x[i];
    rasp+=.48*(rn-rasp);
    wood+=.063*(rn-wood);
    grit+=.23*(rasp-grit);
    // The string brushes the next fret only near the peak excursion.
    const hot=Math.max(0,board[i]-.123+.029*speed);
    tap+=.17*(hot-tap);
    const buzz=(hot-tap)*(.46+.78*rasp)*smooth((speed-.36)*2);
    const scrape=1.24*grit+.89*wood+(rasp-grit)*(.45+1.8*n.color);
    const contact=n.ghost?1.44:k?!n.jump?0:n.shift?.24:.62:n.finger?.71:1.36;
    const size=n.ghost?.016:k?.006:.009;
    const attack=scrape*contact*Math.exp(-age/size)*smooth(age/.00085);
    metal+=.43*(wire[(i-n.lag+1)&1023]-metal);
    wire[i&1023]=.81*metal+attack;
    edge+=.27*(metal-edge);
    air+=.045*(metal-air);
    // Wound strings produce a narrow chirp proportional to shift speed.
    const slip=n.string>=4?slide:slide*.21;
    const f=tau*(560+1490*slip)/sr;
    const h=squeak*.966*Math.cos(f)-res*.966*Math.sin(f)+.066*slip*rn;
    res=.966*(res*Math.cos(f)+squeak*Math.sin(f));squeak=h;
    finger+=.29*(rn-finger);
    loud+=.0012*(Math.abs(v)-loud);
    const rub=(.36*slip*finger+.49*res)*(.4+.6*unit(loud*30));
    const release=j>=last.stop?.15*unit(loud*24)*(wood+.56*grit)*Math.exp((last.stop-j)/670):0;
    const damping=smooth((finish-j-1)/Math.max(1,finish-last.stop));
    const noise=n.noise*(.32*speed*(attack+.56*metal+.46*edge-.9*air+rub+release)+buzz);
    const tone=v*smooth(elapsed/first.attack)*(1+.32*Math.exp(-elapsed/.072));
    // Gentle asymmetry of the field around the resting point.
    pre+=.112*(tone-pre);trail+=.029*(pre-trail);
    bus[j-start]+=((tone+.45*pre*(pre-trail))+noise)*damping;
  }
}
module.exports={prepare,excite};

return module.exports})();
bundle[16]=(()=>{const module={exports:{}};
// A shared amplifier for all six strings. Intermodulation, supply sag and
// the sound of the enclosure follow the sum of the strings.
'use strict';
const sr=48000,tau=2*Math.PI;
function section(hz,q,db,kind='bell',rate=sr){
  const a=tau*hz/rate,cs=Math.cos(a),s=Math.sin(a)/(2*q);
  const g=10**(db/40);
  const d=kind==='bell'?1+s/g:1+s;
  const k=kind==='high'?(1+cs)/2:(1-cs)/2;
  const b0=kind==='bell'?(1+s*g)/d:k/d;
  const b1=kind==='bell'?-2*cs/d:(kind==='high'?-2:2)*b0;
  const b2=kind==='bell'?(1-s*g)/d:b0;
  const a1=-2*cs/d,a2=kind==='bell'?(1-s/g)/d:(1-s)/d;
  let left=0,right=0;
  return x=>{
    const y=b0*x+left;
    left=b1*x-a1*y+right;right=b2*x-a2*y;
    return y;
  };
}
function filter(x,...spec){
  const f=section(...spec);
  for(let i=0;i<x.length;i++)x[i]=f(x[i]);
}
// Weak sympathetic vibration at the six open-string frequencies and a
// couple of body modes. This pickup is mounted on the same moving bridge.
function coupling(x){
  const send=x.slice();
  for(const [hz,q,db] of [[82.6,41,.97],[110.1,49,.87],[146.62,55,.82],
    [195.7,64,.71],[247.5,72,.78],[329.4,80,.79],[463,24,.72],[741,42,.89]]){
    const mode=section(hz,q,db);
    for(let i=0;i<x.length;i++)x[i]+=mode(send[i])-send[i];
  }
}
function amplify(x,notes,[L,R],start){
  // Pickup load, cable peak, then the input coupling capacitor.
  coupling(x);
  filter(x,54,.78,0,'high');filter(x,4070,1.33,0,'low');
  const roll=section(11400,.72,0,'low',4*sr);
  const anti=section(14100,.68,0,'low',4*sr);
  let input=0,low=0,bridge=0,bias=0,power=0,cap=0,presence=0,pressure=0;
  const idleA=Math.tanh(.19),idleB=Math.tanh(.081);
  let k=0,n=notes[0],drive=n.drive,tone=n.tone;
  for(let j=0;j<x.length;j++){
    while(k+1<notes.length&&notes[k+1].start<=start+j)n=notes[++k];
    drive+=.004*(n.drive-drive);tone+=.004*(n.tone-tone);
    low+=.037*(x[j]-low);
    const sig=x[j]-.56*drive*low;
    pressure+=(Math.abs(sig)-pressure)*(Math.abs(sig)>pressure?.0024:.00027);
    const gain=1.31+17.6*drive**2.34;
    const sustain=1+2.08*drive*drive/(1+47*pressure);
    const delta=(sig-input)*.25;
    let h;
    for(let u=0;u<4;u++){
      input+=delta;
      const volts=input*gain*sustain/(1+1.08*power);
      const a=Math.tanh(volts+.19-.28*bias)-idleA;
      bias+=.00057*(a-bias);
      bridge+=.155*(a-bias-bridge);
      const b=Math.tanh((1.39+1.87*drive)*bridge-.081)+idleB;
      cap+=.00152*(b-cap);
      h=anti(roll(b-cap));
    }
    power+=(h*h-power)*(h*h>power?.00088:.000185);
    presence+=.149*(h-presence);
    const v=h+(.45+1.44*(tone-.5))*(h-presence);
    x[j]=v*(.142+.42/Math.sqrt(gain))/(1+1.1*drive);
  }
  // Direct microphone. Low box resonance and uneven projection at the
  // breakup frequencies of the cone. Roll off the top after distortion.
  filter(x,71,.91,0,'high');filter(x,111,1.66,1.95);
  filter(x,238,1.19,-1.68);filter(x,396,1.13,1.16);
  filter(x,642,1.47,-2.04);filter(x,1070,2.57,1.48);
  filter(x,1590,2.67,-1.71);filter(x,2120,3.3,2.22);
  filter(x,2620,5.1,-.95);filter(x,3250,2.96,2.11);
  filter(x,4070,5.3,-2.52);filter(x,4650,4.9,1.57);
  filter(x,5510,.73,0,'low');filter(x,5910,.57,0,'low');

  // A few asymmetric early reflections. Space for longer tails is left to
  // the studio room send. Smooth any movement of the mic pair.
  const wall=new Float64Array(2048);
  let bottom=0,top=0,pan=notes[0].pan;
  k=0;
  for(let j=0;j<x.length;j++){
    while(k+1<notes.length&&notes[k+1].start<=j+start)k++;
    pan+=.003*(notes[k].pan-pan);
    const y=x[j],a=wall[(j-117)&2047],b=wall[(j-171)&2047],c=wall[(j-391)&2047],
      d=wall[(j-521)&2047],e=wall[(j-647)&2047],f=wall[(j-937)&2047];
    bottom+=.031*(y-bottom);top+=.47*(y-.72*bottom-top);
    wall[j&2047]=top+.27*(d+e-.51*f);
    const mid=y+.078*a-.066*b+.064*c+.078*d-.052*f;
    const side=.081*a-.097*b+.116*c-.119*d+.098*e-.079*f;
    const peak=Math.abs(mid)+Math.abs(side);
    const limit=peak>.41?(.41+.21*Math.tanh((peak-.41)/.21))/peak:1;
    const fade=Math.min(1,(x.length-j-1)/720)*limit;
    L[start+j]=(mid+side)*Math.sqrt(1-pan)*fade;
    R[start+j]=(mid-side)*Math.sqrt(1+pan)*fade;
  }
}
module.exports={amplify};

return module.exports})();
bundle[13]=(()=>{const module={exports:{}};
'use strict';
const {fingering,plan}=bundle[14];
const {prepare,excite}=bundle[15];
const {amplify}=bundle[16];
function play(events,I,{duration,seed=849,params={}}={}){
  if(I.SR!==48000)throw RangeError('guitar expects 48 kHz');
  if(!Number.isFinite(seed))throw RangeError('Invalid guitar seed');
  const notes=plan(events,params);
  const runs=prepare(notes,I,seed).sort((a,b)=>a[0].start-b[0].start);
  const tail=e=>e.stop+I.sec(e.release+.45);
  duration??=runs.reduce((end,r)=>Math.max(end,tail(r.at(-1))),0)/I.SR;
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid guitar duration');
  const out=I.stereo(duration);
  // Group all overlapping strings and amp tails. Silence between groups
  // needs no oscillators, no oversampling and no scratch buffers.
  let first=0,end=0;
  for(let j=0;j<runs.length;j++){
    end=Math.max(end,tail(runs[j].at(-1)));
    if(runs[j+1]?.[0].start<end)continue;
    const start=runs[first][0].start,stop=Math.min(out[0].length,end);
    if(stop<=start)break;
    const x=new Float64Array(stop-start),part=runs.slice(first,j+1);
    for(const run of part)excite(run,I,x,start,seed);
    amplify(x,part.flat().sort((a,b)=>a.start-b.start),out,start);
    first=j+1;
  }
  return out;
}
module.exports={name:'guitar',play,fingering};

return module.exports})();
bundle[19]=(()=>{const module={exports:{}};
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

return module.exports})();
bundle[18]=(()=>{const module={exports:{}};
// A close pickup, a spaced main pair, scattered surfaces and a diffuse field.
// The room response is generated afresh in code. Metres, seconds and dB.
'use strict';
const {convolve}=bundle[19];
const sr=48000,tau=Math.PI*2,buf=n=>new Float64Array(n);
const clamp=(v,a,b)=>Math.min(b,Math.max(a,v));
function range(x,def,lo,hi,name){
  x??=def;
  if(!Number.isFinite(x)||x<lo||x>hi)throw Error('capture '+name+' must lie between '+lo+' and '+hi);
  return x;
}
function setup(cfg){
  if(cfg===true)cfg={};
  if(!cfg||typeof cfg!=='object'||Array.isArray(cfg))throw Error('Use stage.capture:true or a capture configuration');
  return {
    spacing:range(cfg.spacing,.174,0,.55,'spacing'),
    focus:range(cfg.focus,.46,0,1,'focus'),
    scatter:range(cfg.scatter,.76,0,1,'scatter'),
    breadth:range(cfg.breadth,1,0,1.5,'breadth'),
    bloom:range(cfg.bloom,1,0,2,'bloom'),
    warmth:range(cfg.warmth,1.17,.6,1.65,'warmth')
  };
}
const random=key=>{let n=(key^0x9873da4)>>>0;return ()=>((n=Math.imul(n,1664525)+1013904223>>>0)/4294967296)};
function route(bus,early,send,seat,gain){
  const {pan,direct,late,taps,capture:cfg,dist}=seat;
  const near=seat.focus??clamp(cfg.focus+.065*(5-dist),0,1);
  const [L,R]=bus,N=L.length,mono=gain?buf(N):null,soft=gain?buf(N):null;
  const far=clamp((dist-1)*.1,0,1),shade=(1-near)*(.12+.49*far);
  // Common arrival for the bass and spot, directional time of flight above it.
  const delta=sr*cfg.spacing*Math.abs(pan)/343,delay=Math.floor(delta),frac=delta-delay;
  const temp=buf(Math.max(1,delay+2));let p=0;
  const angle=pan*(.72+.17*near);
  const gl=direct*Math.sqrt(1-angle),gr=direct*Math.sqrt(1+angle);
  const a=1-Math.exp(-tau*4450/sr),b=1-Math.exp(-tau*240/sr);
  const hp=1-Math.exp(-tau*97/sr);
  const sendGain=gain*late*(.43+.36*far+.17*(1-near));
  let lpL=0,lpR=0,center=0,low=0,floor=0,side=0,shadow=0;
  for(let i=0;i<N;i++){
    const l=L[i],r=R[i],m=.5*(l+r),s=.5*(l-r);
    center+=a*(m-center);low+=b*(m-low);floor+=hp*(m-floor);
    side+=b*(s-side);
    if(gain){
      mono[i]=m;soft[i]=center;
      const mid=sendGain*(m-.36*floor),air=sendGain*.76*(s-.63*side);
      send[0][i]+=mid+air;send[1][i]+=mid-air;
    }
    lpL+=a*(l-lpL);lpR+=a*(r-lpR);
    const body=(cfg.warmth-1)*(low-.41*floor)*near;
    let frontL=l+body+shade*(lpL-l),frontR=r+body+shade*(lpR-r);
    const off=pan>=0?frontL:frontR;
    temp[p]=off-low;
    const d=(p-delay+temp.length)%temp.length;
    const heard=low+temp[d]*(1-frac)+temp[d===0?temp.length-1:d-1]*frac;
    shadow+=a*(heard-shadow);p=p+1===temp.length?0:p+1;
    const change=(heard-off+.27*Math.abs(pan)*(shadow-heard))*(1-near)*.88;
    if(pan>0)frontL+=change;else if(pan<0)frontR+=change;
    L[i]=gl*frontL;R[i]=gr*frontR;
  }
  if(!gain)return;
  // Scatter each image into a direct bounce and a short group of off-axis
  // reflections. Signs and distances belong to the seat, not the note.
  const rand=random(Math.round(dist*31051));
  const level=gain*(.61+.49*far+.23*(1-near));
  for(const t of taps){
    if(!t.amp)continue;
    const strength=level*t.amp,count=cfg.scatter===0?1:4;
    for(let j=0;j<count;j++){
      const shift=j?(1.2+rand()*9.8)*sr*.001:0;
      const amp=strength*(j?cfg.scatter*(.29+.27*rand())*(rand()>.5?1:-1):1-.42*cfg.scatter);
      const az=clamp((t.p+(j?(rand()-.5)*.79:0))*cfg.breadth,-.98,.98);
      const damping=clamp(t.edge+(j?.19:0),0,1);
      for(let k=0;k<2;k++){
        const y=k?az:-az;
        const at=Math.max(1,t.delay+shift-y*cfg.spacing*.5*sr/343);
        const index=Math.floor(at),f=at-index;
        const vol=amp*Math.sqrt(1+.8*y),g=vol*(1-damping),h=vol*damping,out=early[k];
        let prev=0;
        for(let i=index,j=0;i<N;i++,j++){
          const cur=mono[j]*g+soft[j]*h;
          out[i]+=cur+(prev-cur)*f;prev=cur;
        }
      }
    }
  }
}
function response(cfg,room,seed){
  const rt=range(room.room,1.95,.25,4,'room');
  const damping=range(room.damping,.34,0,1,'damping');
  const pre=Math.round(sr*range(room.predelay,.022,0,.2,'predelay'));
  const slow=rt*(1+.16*cfg.warmth),fast=rt*(.86-.71*damping);
  const N=Math.ceil(slow*sr)+pre;
  const L=buf(N),R=buf(N),rand=random(seed);
  // A continuum of secondary scatterers. The arrival density rises smoothly
  // and each octave has a different late decay. Shared low modes below 310 Hz.
  const a=1-Math.exp(-tau*310/sr),b=1-Math.exp(-tau*4780/sr);
  const bass=Math.exp(-Math.log(1000)/(sr*slow)),body=Math.exp(-Math.log(1000)/(sr*rt));
  const treble=Math.exp(-Math.log(1000)/(sr*fast));
  let bottom=1,mid=1,air=1,loL=0,loR=0,hiL=0,hiR=0,totalL=0,totalR=0;
  for(let i=pre;i<N;i++){
    const t=(i-pre)/sr;
    const density=.078+.922*Math.min(1,t/.084)**1.45;
    const x=rand()<density?(rand()*2-1)/Math.sqrt(density):0;
    const y=rand()<density?(rand()*2-1)/Math.sqrt(density):0;
    loL+=a*(x-loL);loR+=a*(y-loR);hiL+=b*(x-hiL);hiR+=b*(y-hiR);
    const on=Math.min(1,t/.021);
    const amp=.5-.5*Math.cos(Math.PI*on);
    const low=.5*(loL+loR)*bottom*cfg.warmth,lowSide=.24*(loL-loR)*bottom;
    const left=(hiL-loL)*mid+.82*(x-hiL)*air,right=(hiR-loR)*mid+.82*(y-hiR)*air;
    const m=low+.58*(left+right),s=cfg.breadth*(lowSide+.51*(left-right));
    L[i]=amp*(m+s);R[i]=amp*(m-s);totalL+=L[i]*L[i];totalR+=R[i]*R[i];
    bottom*=bass;mid*=body;air*=treble;
  }
  const gl=.64*cfg.bloom/Math.sqrt(totalL),gr=.64*cfg.bloom/Math.sqrt(totalR);
  for(let i=0;i<N;i++){L[i]*=gl;R[i]*=gr}
  return [L,R];
}
function tail(send,cfg,room,seed){
  const n=send[0].length;
  if(cfg.bloom===0)return [buf(n),buf(n)];
  const ir=response(cfg,room,room.seed??seed);
  return send.map((x,c)=>convolve(x,ir[c],n));
}
module.exports={setup,route,tail,response};

return module.exports})();
bundle[17]=(()=>{const module={exports:{}};
'use strict';
// A virtual main pair in front of an orchestra. Each chair has its own direct
// image and first bounces. A diffuse tail belongs to the whole space.
// Distances in metres. The centre microphone faces the positive y direction.
const Acoustics=bundle[18];
const SR=48000,velocity=343;
const hypot=Math.hypot,sqrt=Math.sqrt;
function read(n,def,lo,hi,label){
  if(n==null)return def;
  if(!Number.isFinite(n)||n<lo||n>hi)throw Error('stage '+label+' must lie within '+lo+'…'+hi);
  return n;
}
function hall(input){
  if(!input)return;
  if(input===true)input={};
  if(typeof input!=='object'||Array.isArray(input))throw Error('Use stage:true or an object');
  const width=read(input.width,23,6,60,'width'),height=read(input.height,13.5,3,40,'height');
  const rear=read(input.rear,15,4,40,'rear');
  return {...(input.capture?{capture:Acoustics.setup(input.capture)}:{}),width,height,rear,mics:read(input.mics,2.8,.5,height-.1,'mics'),
    early:read(input.early,1,0,2,'early'),late:read(input.late,1,0,2,'late'),distance:read(input.distance,.6,0,1,'distance'),
    spread:read(input.spread,.93,0,1.5,'spread'),ambience:read(input.ambience,-3,-90,12,'ambience')};
}
function position(h,seat,id,focus){
  if(seat===false&&h?.capture&&focus==null)return;
  if(focus!=null&&!h?.capture)throw Error('Set stage.capture to use the spot microphone on '+id);
  if(focus!=null)read(focus,0,0,1,id+' focus');
  if(!h){
    if(seat!=null)throw Error('Set stage:true or a stage object to place '+id);
    return;
  }
  if(seat==null)seat=[0,Math.min(6,h.rear*.6),1.3];
  if(!Array.isArray(seat)||seat.length<2||seat.length>3||seat.some(x=>!Number.isFinite(x)))
    throw Error(id+' needs seat:[leftRight, depth, optional height] in metres');
  const x=read(seat[0],0,-h.width/2+.15,h.width/2-.15,id+' lateral'),
    y=read(seat[1],5,.35,h.rear-.15,id+' depth'),z=read(seat[2],1.3,.05,h.height-.15,id+' height');
  const mic=h.mics,dist=hypot(x,y,z-mic),ref=Math.min(6,h.rear*.58);
  const direct=Math.min(1.62,(ref/dist)**h.distance);
  const pan=Math.min(.93,Math.max(-.93,h.spread*x/dist));
  const dim=Math.min(.52,Math.max(0,.048*(dist-3))*h.distance);
  const taps=[];
  // First-order rectangular images and a few floor and two-wall combinations.
  // The low floor bounce has deliberately low gain to keep the front clean.
  const image=(a,b,c,strength,edge)=>{
    const d=hypot(a,b,c-mic),p=a/d;
    const delay=(d-dist)*SR/velocity;
    const amp=h.early*strength*ref/d;
    taps.push({delay,amp,p,edge});
  };
  image(x,y,-z,.16,.55);
  image(x,2*h.rear-y,z,.61,.65);
  image(x,y,2*h.height-z,.55,.45);
  for(const sign of [-1,1]){
    const mirror=sign*h.width-x;
    image(mirror,y,z,.68,.19);
    image(mirror,y,-z,.17,.74);
    image(mirror,2*h.rear-y,z,.41,.63);
    image(mirror,y,2*h.height-z,.37,.72);
    image(sign*2*h.width+x,y,z,.34,.82);
  }
  return {point:[x,y,z],dist,direct,pan,dim,late:h.late,taps,...(h.capture?{capture:h.capture,focus}:{})};
}
// The score fixes the direct arrival time, so changing the seat cannot shift
// the groove. Relative reflection delays follow the paths from that seat.
// Sends retain some of the width of a section. Centre fill preserves mono.
function place(bus,early,send,seat,gain){
  if(seat.capture)return Acoustics.route(bus,early,send,seat,gain);
  const [L,R]=bus,[el,er]=early,[sl,sr]=send;
  const n=L.length,{pan,direct,dim}=seat;
  const dl=direct*sqrt(1-pan),dr=direct*sqrt(1+pan);
  const diffuseL=gain*.68*seat.late*sqrt(1-.45*pan),diffuseR=gain*.68*seat.late*sqrt(1+.45*pan);
  let l=0,r=0;
  const mid=gain?new Float64Array(n):null,soft=gain?new Float64Array(n):null;
  const a=1-Math.exp(-2*Math.PI*5300/SR);
  for(let i=0;i<n;i++){
    const x=L[i],y=R[i];
    l+=a*(x-l);r+=a*(y-r);
    if(gain){
      const m=.5*(x+y),s=.5*(x-y);
      mid[i]=m;soft[i]=.5*(l+r);
      sl[i]+=diffuseL*(m+.61*s);sr[i]+=diffuseR*(m-.61*s);
    }
    L[i]=dl*(x+dim*(l-x));
    R[i]=dr*(y+dim*(r-y));
  }
  if(!gain)return;
  for(const t of seat.taps){
    if(!t.amp)continue;
    // Directional level difference plus a small differential arrival time.
    for(let k=0;k<2;k++){
      const out=k?er:el,y=k?t.p:-t.p;
      const d=Math.max(1,t.delay-y*9.5),i0=Math.floor(d),frac=d-i0;
      const amp=t.amp*gain*sqrt(1+.91*y),g1=amp*(1-t.edge),g2=amp*t.edge;
      let prev=0;
      for(let i=i0,j=0;i<n;i++,j++){
        const v=g1*mid[j]+g2*soft[j];
        out[i]+=v+frac*(prev-v);
        prev=v;
      }
    }
  }
}
module.exports={hall,position,place};

return module.exports})();
bundle[20]=(()=>{const module={exports:{}};
'use strict';
// The value of each grid cell is the average seconds per beat, integrated
// analytically. Changing the step cannot move the anchors or the downbeat.
function conduct(points,step=.25){
  if(!Array.isArray(points)||!points.length||points[0]?.[0]!==0)throw Error('conduct starts at beat zero');
  if(!Number.isFinite(step)||step<1/64||step>8)throw Error('conduct step must be between 1/64 and 8 beats');
  const out=[];
  for(let i=0;i<points.length;i++){
    const p=points[i];
    if(!Array.isArray(p)||!Number.isFinite(p[0])||p[0]<0||i&&p[0]<=points[i-1][0]||
      !Number.isFinite(p[1])||p[1]<1||p[1]>999||!['cut','linear','ease'].includes(p[2]??'ease'))
      throw Error('conduct needs increasing [beat,bpm,optional curve] points');
  }
  const put=(b,r)=>{if(!out.length||Math.abs(out.at(-1)[1]-r)>1e-10)out.push([b,r])};
  for(let i=0;i<points.length-1;i++){
    const [a,rate]=points[i],[b,next,curve='ease']=points[i+1];
    if(curve==='cut'||rate===next){put(a,rate);continue}
    const len=b-a,N=Math.ceil(len/step),start=60/rate,diff=60/next-start;
    if(N>200000)throw Error('conduct needs fewer steps');
    const area=curve==='linear'?(t=>t*t*.5):(t=>t*t*t*(1-.5*t));
    for(let j=0;j<N;j++){
      const avg=start+diff*N*(area((j+1)/N)-area(j/N));
      put(a+len*j/N,Math.min(999,Math.max(1,60/avg)));
    }
  }
  put(points.at(-1)[0],points.at(-1)[1]);return out;
}
module.exports={conduct};

return module.exports})();
bundle[22]=(()=>{const module={exports:{}};
// Ribbon. A continuous, monophonic electronic instrument for Compose by Code.
// An aperture sweeps the harmonics of a pulse. Pressure opens a second, higher
// resonance. A short inharmonic attack belongs to the finger, not each pitch.
'use strict';
const tau=2*Math.PI;
const unit=x=>Math.max(0,Math.min(1,x));
const smooth=x=>{x=unit(x);return x*x*(3-2*x)};
const lerp=(a,b,t)=>a+t*(b-a);
const band=(x,center,width)=>1/(1+((x-center)/width)**2);
const knobs={
  pressure:[.62,0,1],brightness:[.52,0,1],vibrato:[.30,0,1],
  bend:[0,-12,12],width:[.55,0,1],pan:[0,-1,1]
};
function check(x,lo,hi,label){
  if(!Number.isFinite(x)||x<lo||x>hi)throw RangeError(label+' must be in '+lo+'…'+hi);
  return x;
}
// Points are absolute beats. Sample in beat space, so a gesture can cross a
// tempo change without moving its peak. Curves can be shared by many notes.
function controls(beatAt){
  const cache=new Map();
  return (value,key,label)=>{
    const [initial,lo,hi]=knobs[key],v=value??initial;
    if(!Array.isArray(v)){
      check(v,lo,hi,label);
      return ()=>v;
    }
    if(!cache.has(key))cache.set(key,new Map());
    const byLane=cache.get(key);
    if(byLane.has(v))return byLane.get(v);
    let prev=-Infinity;
    if(!v.length||typeof beatAt!=='function')throw Error(label+' needs points and a beat clock');
    for(const p of v){
      if(!Array.isArray(p)||p.length!==2||!Number.isFinite(p[0])||p[0]<=prev)
        throw Error(label+' needs increasing [beat, value] points');
      check(p[1],lo,hi,label);prev=p[0];
    }
    let i=0;
    const read=b=>{
      while(i>0&&b<v[i][0])i--;
      while(i+1<v.length&&b>=v[i+1][0])i++;
      const a=v[i],z=v[i+1];
      return z?lerp(a[1],z[1],smooth((b-a[0])/(z[0]-a[0]))):a[1];
    };
    byLane.set(v,read);
    return read;
  };
}
function prepare(events,I,params,beatAt){
  const control=controls(beatAt),notes=[];
  for(const [i,ev] of events.entries()){
    const e={...params,...ev},label='Ribbon note '+i+' ';
    const t=check(e.t,0,Infinity,label+'start');
    const pitch=check(e.pitch,21,108,label+'pitch');
    const dur=check(e.dur??e.len,Number.EPSILON,Infinity,label+'duration');
    const velocity=check(e.velocity??.7,0,1,label+'velocity');
    // A standalone call may omit note seeds. Derive one independently so
    // combining it with the track seed still responds to a new track seed.
    const n={t,pitch,dur,velocity,seed:check(e.seed??I.sec(t),-Infinity,Infinity,label+'seed')};
    if(!velocity)continue;
    n.join=e.join??'auto';
    if(![true,false,'auto'].includes(n.join))throw Error(label+'join must be true, false or auto');
    for(const key of Object.keys(knobs))n[key]=control(e[key],key,label+key);
    n.glide=check(e.glide??.043,0,2,label+'glide');
    n.attack=check(e.attack??.011,.001,1,label+'attack');
    n.release=check(e.release??.13,.003,2,label+'release');
    n.touch=check(e.touch??.57,0,1,label+'touch');
    notes.push(n);
  }
  notes.sort((a,b)=>a.t-b.t);
  const runs=[];
  for(const [i,n] of notes.entries()){
    const p=notes[i-1],next=notes[i+1];
    if(p&&I.sec(n.t)===I.sec(p.t))throw Error('Ribbon is monophonic. Split chords over separate tracks.');
    const tied=p&&n.t<=p.t+p.dur+.01000001;
    const joined=tied&&n.join!==false&&(n.join===true||p.pitch!==n.pitch);
    if(!joined)runs.push([]);
    if(next)n.dur=Math.min(n.dur,next.t-n.t);
    if(joined){
      p.dur=n.t-p.t;
      n.glide=Math.min(n.glide,.94*n.dur);
    }else if(p)p.next=n.t;
    runs.at(-1).push(n);
  }
  return runs;
}
// One oscillator, air stream and pair of detuned high partials per gesture.
// The synth runs at audio rate. Recompute spectral weights every 0.5 ms, and
// interpolate their values, pitch and energy sample by sample in between.
function sound(run,I,out,seed,beatAt){
  const {SR,sec,hz}=I,[L,R]=out,first=run[0],last=run.at(-1);
  const at=first.t,off=last.t+last.dur,stop=Math.min(last.next??Infinity,off+last.release);
  const from=sec(at),to=Math.min(L.length,sec(stop));
  if(to<=from)return;
  const attack=Math.min(first.attack,.6*(off-at));
  const release=Math.min(stop-at,Math.max(Math.min(.019,(off-at)*.28),stop-off));
  const noise=I.noise(first.seed^seed^0x1765ae31),hand=I.noise(first.seed^seed^0x712e007);
  const step=24,N=22;
  let vibrato=hand()*Math.PI,flutter=0,lean=0,heat=0,drift=hand()*tau;
  let k=0;
  const wave=(w)=>Math.sin(w);
  const frame=()=>({harmonics:new Float64Array(N+1)});
  function update(q,j){
    const t=j/SR,age=Math.max(0,t-at),beat=beatAt?beatAt(t):0;
    while(k+1<run.length&&t>=run[k+1].t)k++;
    const e=run[k],p=run[k-1],dt=Math.max(0,t-e.t);
    const slide=p&&e.glide>0?smooth(dt/e.glide):1;
    const mix=p?smooth(dt/Math.min(.038,.8*e.dur)):1;
    const read=key=>p&&mix<1?lerp(p[key](beat),e[key](beat),mix):e[key](beat);
    const v=p?lerp(p.velocity,e.velocity,mix):e.velocity;
    const pr=read('pressure'),br=read('brightness');
    const pull=p&&e.pitch!==p.pitch?smooth(dt/.012)*Math.exp(-dt/.087)*e.touch:0;
    const strike=Math.exp(-age/.087)*first.touch+.46*pull;
    const close=smooth((t-(stop-release))/release);
    const grip=smooth(age/attack)*(1-close);
    lean+=.014*(hand()-lean);heat+=.002*(hand()-heat);flutter+=.097*(hand()-flutter);
    drift+=tau*step/SR*(.96+.47*heat);
    vibrato+=tau*step/SR*(5.13+.36*wave(drift)+1.78*heat);
    const vib=read('vibrato')*smooth((age-.082)/.18)*wave(vibrato+.16*wave(vibrato*2));
    const pitch=(p?lerp(p.pitch,e.pitch,slide):e.pitch)+read('bend')+.39*vib+.14*lean+
      .024*flutter+.48*first.touch*Math.exp(-age/.009)-.17*close;
    const f=hz(pitch),energy=unit(.68*pr+.31*v+.16*strike+.054*vib+.25*heat-.20*close);
    const high=smooth((pitch-66)/14);
    const color=unit(.61*br+.21*pr+.12*v+.4*strike+.047*wave(drift)+.07*vib-.16*close-.12*high);
    const aperture=.155+.265*(1-energy)+.058*wave(.81*drift)+.018*vib;
    const center=1120+4210*color*color+400*wave(drift);
    const cutoff=1880+15900*color**2;
    const ridge=5280+3480*energy;
    let sum=0;
    for(let h=1;h<=N;h++){
      const freq=f*h;
      const select=wave(Math.PI*aperture*h);
      const shape=.51*select+.32*wave(Math.PI*h*(.38+energy*.25))+.28;
      const accent=.58+1.17*band(freq,center,center*.32)+1.67*color*band(freq,ridge,1700);
      const gap=1/(1+(freq/cutoff)**3);
      const partial=h===1?1:shape*(.31+1.6*color)*accent*gap/(h**(.98-.27*energy));
      const weight=partial*(1-smooth((freq/SR-.32)/.112));
      q.harmonics[h]=weight;sum+=weight*weight;
    }
    q.amp=.141*grip*(1-.18*high)*v**.86*(.35+.88*pr+.28*strike+.066*vib+.24*lean)/Math.sqrt(Math.max(.25,sum));
    q.inc=tau*f/SR;
    q.left=Math.sqrt(1-read('pan'));q.right=Math.sqrt(1+read('pan'));
    q.width=read('width');
    q.dust=(.043+.19*strike+.072*pr)*(.32+.8*color);
    q.halo=(.24+.25*color)*(1-smooth((f/SR-.044)/.024));
    q.ping=(1-smooth((f/SR-.05)/.024))*(.2+.29*color)*strike;
    q.beat=.0055+.0022*wave(drift*.43);
    q.chorus=(1-smooth((f/SR-.035)/.026))*(.21+.16*energy);
  }
  let a=frame(),b=frame();update(a,from);
  let phase=0,glass=0,light=0,left=hand()*tau,right=hand()*tau,dark=0,air=0;
  let p=hand()*tau,q=hand()*tau;
  for(let base=from;base<to;base+=step){
    update(b,base+step);
    const end=Math.min(base+step,to);
    for(let j=base;j<end;j++){
      const u=(j-base)/step;
      const inc=lerp(a.inc,b.inc,u),dr=lerp(a.beat,b.beat,u);
      phase+=inc;glass+=inc*3.986;light+=inc*5.937;
      left+=inc*(2+2*dr);right+=inc*(2.0004-2.41*dr);
      p+=inc*(1-.0052+.194*dr);q+=inc*(1+.0041-.19*dr);
      // All harmonic amplitudes fade to zero well below Nyquist. Use a
      // trigonometric recurrence instead of a sine call per harmonic.
      const c=2*Math.cos(phase);
      let x=0,y=wave(phase),mid=0;
      for(let h=1;h<=N;h++){
        mid+=y*lerp(a.harmonics[h],b.harmonics[h],u);
        const z=c*y-x;x=y;y=z;
      }
      const r=noise();air+=.66*(r-air);dark+=.19*(air-dark);
      mid+=(air-dark)*lerp(a.dust,b.dust,u);
      mid+=(wave(glass)+.47*wave(light))*lerp(a.ping,b.ping,u);
      const halo=lerp(a.halo,b.halo,u);
      const lo=wave(.5*left)+.46*wave(left)+.38*wave(1.5*left)+.27*wave(2*left);
      const hi=wave(.5*right)+.46*wave(right)+.38*wave(1.5*right)+.27*wave(2*right);
      const chorus=lerp(a.chorus,b.chorus,u);
      const low=wave(p)-.6*wave(p*2)+.34*wave(p*3)-.29*wave(p*4)+.18*wave(p*5);
      const top=wave(q)-.6*wave(q*2)+.34*wave(q*3)-.29*wave(q*4)+.18*wave(q*5);
      mid+=.54*halo*(lo+hi)+.49*chorus*(low+top);
      const side=lerp(a.width,b.width,u)*(.8*halo*(lo-hi)+chorus*(top-low));
      const gain=lerp(a.amp,b.amp,u)*smooth((to-1-j)/Math.min(to-from,SR*.002));
      L[j]=(mid+side)*gain*lerp(a.left,b.left,u);
      R[j]=(mid-side)*gain*lerp(a.right,b.right,u);
    }
    const swap=a;a=b;b=swap;
  }
}
function play(events,I,{duration,seed=731,params={},beatAt}={}){
  if(I.SR!==48000)throw Error('Ribbon expects 48 kHz');
  check(seed,-Infinity,Infinity,'Ribbon seed');
  const runs=prepare(events,I,params,beatAt);
  const last=runs.at(-1)?.at(-1);
  duration??=last?last.t+last.dur+last.release:0;
  const out=I.stereo(check(duration,0,Infinity,'Ribbon duration'));
  for(const run of runs){
    if(run[0].t>=duration)break;
    sound(run,I,out,seed,beatAt);
  }
  return out;
}
module.exports={play,check:(events,I,c)=>prepare(events,I,c.params,c.beatAt)};

return module.exports})();
bundle[24]=(()=>{const module={exports:{}};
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

return module.exports})();
bundle[25]=(()=>{const module={exports:{}};
'use strict';
const {clip,smooth,mix,stream}=bundle[24];
const sr=48000,tau=2*Math.PI,hop=64;
function finger(e,t){
  const age=t-e.t,u=clip(age/e.len),arch=Math.sin(Math.PI*u);
  const onset=1-smooth(age/Math.min(.126,e.len*.44));
  const tuning=e.bias+(e.aim+e.entry)*onset+e.fall*smooth((u-.66)/.34);
  const envelope=arch*(e.swell+e.arc)+smooth(u)*e.ending;
  const vibrato=e.depth*smooth((age-e.vibratoDelay)/.21)*(1-.51*smooth((u-.84)/.16));
  return {pitch:e.pitch+.01*tuning,vibrato,rate:e.rate,point:e.point,balance:e.balance,
    pressure:e.pressure*10**(envelope/20),color:e.color,grain:e.grain,
    dip:0,knock:0};
}
// Move the hand before the arrival and ease off pressure to change fingers.
// Bow effort changes more slowly than the vibrating length.
function between(run,j,t){
  const e=run[j],left=t<e.t+e.len*.5;
  const b=left?e:run[j+1],a=left?run[j-1]:e;
  if(!a||!b)return finger(e,t);
  const d=t-b.t,width=Math.min(.073,.45*a.len,.45*b.len);
  if(d< -Math.max(width,b.before)||d>Math.max(width,b.after))return finger(e,t);
  const u=smooth((d+width)/(2*width));
  const l=finger(a,t),r=finger(b,t),length=b.before+b.after;
  return {
    pitch:mix(l.pitch,r.pitch,length?smooth((d+b.before)/length):Number(d>=0)),
    vibrato:mix(l.vibrato,r.vibrato,u),rate:mix(l.rate,r.rate,u),
    point:mix(l.point,r.point,u),pressure:mix(l.pressure,r.pressure,u),
    color:mix(l.color,r.color,u),grain:mix(l.grain,r.grain,u),balance:mix(l.balance,r.balance,u),
    dip:b.dip*(1-smooth(Math.abs(d)/Math.min(.029,width))),
    knock:b.delta?1-smooth(Math.abs(d)/.013):0
  };
}
function motion(run,c,I){
  const a=run[0],b=run.at(-1),duration=b.stop-a.t;
  const rand=I.noise(stream(a.key,3453));
  const attack=Math.min(a.attack,duration*.67),heavy=c.model.weight;
  let j=0,angle=c.phase+tau*rand(),wander=0,pull=0,grit=0,tempo=0;
  let change=2.29+heavy*.32+.73*rand(),bowLength=0;
  const sign=a.up?-1:1;
  const beat=rand()*tau;
  return frame=>{
    const t=frame/sr,age=t-a.t,left=b.stop-t;
    while(j+1<run.length&&t>=run[j+1].t)j++;
    const hand=between(run,j,t);
    wander+=.019*(rand()-wander);pull+=.013*(rand()-pull);
    grit+=.14*(rand()-grit);tempo+=.006*(rand()-tempo);
    angle+=tau*hop/sr*(hand.rate+.295*Math.sin(tau*.71*age+beat)+2.5*tempo);
    const vibrato=Math.sin(angle+.13*Math.sin(2*angle))*hand.vibrato*(1+1.19*pull);
    const start=smooth(age/attack),end=smooth(-left/b.release);
    const lift=smooth(-left/Math.min(.048,b.release*.64));
    const catchHair=1-smooth(age/(attack+.042));
    const jump=a.bounce?smooth(age/duration):0;
    const heel=(a.up?-1:1)*(1-2*smooth(age/Math.min(1.53,duration)));
    const accent=a.accent?1-smooth(age/.148):0;
    // Quiet strokes travel less distance. Players can turn the bow at
    // different moments during one written sustain.
    const level=hand.pressure*10**(c.expression(t)/20);
    bowLength+=hop/sr*(.23+Math.min(1,level)*1.02);
    if(bowLength>change+.085){bowLength-=change;change=2.14+.72*rand()+.33*heavy}
    const turn=(1-smooth(Math.abs(bowLength-change)/.084))*(1-smooth((age-duration+.1)/.1));
    const pitch=hand.pitch+.01*(40*vibrato+56*wander+(10+53*catchHair+41*hand.dip)*grit-13*end-6*jump);
    const hz=I.hz(pitch),period=sr/hz;
    const dynamics=level<.95?level:.95+.32*(1-Math.exp(-3.125*(level-.95)));
    const effort=clip(hand.color+.61*(dynamics-.59)+.061*catchHair+.064*heel+
      .096*accent+.064*vibrato+.38*pull+.084*grit-.28*lift-.18*jump);
    const weight=dynamics*(1+1.15*pull+.13*grit+.054*heel+.083*Math.sin(tau*.94*age+beat))*
      (1-hand.dip)*(1-.47*turn)*(1+.22*accent)*(a.bounce?1.14-.53*jump:1);
    const balance=hand.balance;
    const grab=smooth(age/Math.max(.004,Math.min(.014,attack*.7),attack*.22))*(1-end)*(1-.92*lift);
    const bite=1-smooth(age/(.045+attack*.34));
    const air=(.005+.086*hand.grain)*grab*(1+1.17*catchHair+3.2*bite+1.41*lift+1.7*turn+1.3*hand.knock);
    return {
      period,point:clip(hand.point+.057*(.5-effort)+.008*Math.sin(tau*.92*age+beat)+.037*pull+.016*grit,
        Math.max(.068,2.1/period),.215),
      grip:(.083+.078*effort+.021*catchHair)*(1-.96*lift),
      speed:(.992-.34*bite+.24*grit)*(1-.28*lift),
      gain:sign*start*(1-end)*(1-.2*lift)*weight*balance,
      scratch:air*dynamics*(.87+.28*effort)*balance,
      thump:dynamics*grab*(hand.knock*.14+bite*(a.bounce?.76:a.accent?.63:.35))*c.pulse,
      color:.18+.71*4.35**(effort-.5)
    };
  };
}
function read(x,i){
  const n=Math.floor(i),u=i-n;
  return x[n&4095]*(1-u)+u*x[(n+1)&4095];
}
// Two travelling waves, split at the moving bow. Initialise the shape
// left by a travelling corner, then let friction drive the two lossy paths.
function excite(run,chair,I,bridge,begin){
  const first=run[0],last=run.at(-1);
  const start=I.sec(first.t),stop=Math.min(bridge.length+begin,I.sec(last.stop+last.release));
  if(stop<=start)return;
  const noise=I.noise(stream(first.key,6371));
  const left=new Float64Array(4096),right=new Float64Array(4096),skin=new Float64Array(4096);
  const control=motion(run,chair,I);
  let v=control(start),phase=.5+.5*noise();
  const initial=.53+.29*noise();
  for(let i=-Math.ceil(v.period)-4;i<0;i++){
    const t=phase+i/v.period;
    left[(start+i)&4095]=initial*(t-Math.floor(t)-.5);
    const u=t-v.point;
    right[(start+i)&4095]=-initial*(u-Math.floor(u)-.5);
  }
  let l=0,r=0,slow=0,mid=0,hair=0,grain=0,air=0,tap=0,tilt=0,top=0;
  for(let base=start;base<stop;base+=hop){
    const w=control(base+hop),hi=Math.min(stop,base+hop);
    for(let i=base;i<hi;i++){
      const u=(i-base)/hop,period=mix(v.period,w.period,u);
      const beta=mix(v.point,w.point,u),front=period*beta;
      // Include filter delays in the round trip to keep the centre pitch.
      l+=.855*(read(left,i-Math.max(1,front-.17))-l);
      r+=.941*(read(right,i-Math.max(1,period-front-.063))-r);
      const L=-.989*l,R=-.997*r;
      const sample=noise();
      slow+=.026*(sample-slow);mid+=.47*(sample-mid);
      const relative=beta*(mix(v.speed,w.speed,u)+.23*slow)+.01*mid-L-R;
      const a=relative/mix(v.grip,w.grip,u);
      const stick=1/(1+a*a*a*a);
      const friction=relative*stick;
      left[i&4095]=R+friction;
      right[i&4095]=L+friction;
      // The rasp brightens in the slip interval. Part of the scrape travels
      // once more along the string, decaying more quickly than its motion.
      const rub=(mid-.64*slow)*(.65+1.82*(1-stick));
      hair+=.445*(read(skin,i-period*1.004+1.24)-hair);
      skin[i&4095]=.84*hair+rub;
      grain+=.108*(hair-grain);
      tap+=.067*(sample-tap);
      air+=.66*(rub+1.43*hair-.53*grain-air);
      top+=.565*(l-top);
      tilt+=.116*(top-tilt);
      const dry=tilt+(top-tilt)*mix(v.color,w.color,u);
      const energy=dry*mix(v.gain,w.gain,u)+air*mix(v.scratch,w.scratch,u)+tap*mix(v.thump,w.thump,u);
      bridge[i-begin]+=energy;
    }
    v=w;
  }
}
module.exports={excite};

return module.exports})();
bundle[26]=(()=>{const module={exports:{}};
'use strict';
const {stream,clip,smooth}=bundle[24];
const sr=48000,tau=2*Math.PI;
// Frequencies are design values in Hz. Each chair perturbs both the plate
// modes and the radiation along the sightline to the microphones.
const profiles={
  violins:{cut:234,scale:1,level:1,
    modes:[278,389,445,523,583,699,813,947,1095,1251,1440,1683,1937,2223,2524,2875,3253,3688,4210,4794,5665,6930,8571]},
  violas:{cut:174,scale:.94,level:1,
    modes:[221,299,355,417,471,539,642,746,861,992,1156,1345,1576,1851,2156,2518,2890,3321,3856,4594,5392,6601,8150]},
  cellos:{cut:84,scale:.82,level:1.19,
    modes:[100,145,172,199,231,278,325,379,446,526,621,742,901,1096,1343,1651,1970,2351,2800,3370,4034,4861,5853,7180]},
  basses:{cut:47,scale:.69,level:1.3,
    modes:[59,80,95,113,139,167,197,237,294,364,457,561,681,844,1067,1326,1656,2067,2578,3172,3973,4930,6120]}
};
function build(c,I){
  const {cut,scale,modes,level}=profiles[c.section],r=I.noise(c.bodySeed);
  const resonances=[];
  function mode(f,width,gain){
    const w=tau*f/sr,a=Math.sin(w)*width*.5;
    resonances.push([2*Math.cos(w)/(1+a),(1-a)/(1+a),a*gain/(1+a)]);
  }
  modes.forEach((freq,i)=>{
    const f=freq/c.size*(1+.048*r());
    const width=(.048+.081*Math.min(1,f/(4050*scale)))*(1+.25*r());
    const hill=Math.exp(-((f/scale-2750)**2)/(2*906**2));
    const g=(.71+.28*hill)*(1+.34*r())*(i===0?.82:1)*Math.max(.34,Math.min(1,3950*scale/f));
    mode(f,width,g*(i%2===0||r()<.04?1:-1));
    if(i%3===1)mode(f*(1.089+.039*r()),width*.66,-g*(.67+.18*r()));
  });
  // The bridge also sets the unbowed open strings into motion.
  for(const p of c.model.open)mode(I.hz(p+.043*r()),.012+.002*r(),.3+.1*r());
  while(resonances.length%4)resonances.push([0,0,0]);
  return {resonances,highPass:1-Math.exp(-tau*.85*cut/c.size/sr),level,low:c.model.low};
}
// How strongly will this particular body project this note? Estimate the
// complex response of the filters below to a travelling corner's harmonics.
// The player compensates partly before playing. No gain follower is listening
// to the resulting audio, so an expressive swell keeps its full envelope.
function balance(body,hz,pitch){
  let power=0;
  const max=Math.min(19,Math.floor(9300/hz));
  for(let h=1;h<=max;h++){
    const w=tau*hz*h/sr,c=Math.cos(w),s=-Math.sin(w);
    const real=c*c-s*s,imag=2*c*s;
    const a=body.highPass,k=1-a;
    const high=k*k*(2-2*c)/((1-k*c)**2+(k*s)**2);
    const low=.565**2/((1-.435*c)**2+(.435*s)**2);
    const direct=.242*.46/((1-.54*c)**2+(.54*s)**2);
    let x=direct*(1-.54*c),y=direct*.54*s;
    for(const [a,b,g] of body.resonances){
      const m=1-a*c+b*real,n=-a*s+b*imag;
      const v=g/(m*m+n*n);
      x+=v*((1-real)*m-imag*n);y+=v*(-imag*m-(1-real)*n);
    }
    power+=(x*x+y*y)*high*high*low/(h*h);
  }
  const hand=1.27-.54*smooth((pitch-body.low-1)/23);
  const response=Math.sqrt(power)*body.level*hand;
  return hand*clip((.73/response)**.73,.69,1.48);
}
function project(bridge,body,radiated){
  let x=0,z=0,top=0;
  for(let j=0;j<bridge.length;j++){
    const v=bridge[j];
    x+=body.highPass*(v-x);z+=body.highPass*(v-x-z);
    const y=bridge[j]=v-x-z;
    top+=.46*(y-top);
    radiated[j]=.242*top;
  }
  // Four parallel filters share the differenced input. The recurrences
  // within one sample are independent, reducing the cost of large sections.
  for(let k=0;k<body.resonances.length;k+=4){
    const [a1,b1,g1]=body.resonances[k],[a2,b2,g2]=body.resonances[k+1];
    const [a3,b3,g3]=body.resonances[k+2],[a4,b4,g4]=body.resonances[k+3];
    let x1=0,y1=0,x2=0,y2=0,x3=0,y3=0,x4=0,y4=0,p=0,q=0;
    for(let j=0;j<bridge.length;j++){
      const sample=bridge[j],input=sample-q;
      const c1=a1*x1-b1*y1+g1*input,c2=a2*x2-b2*y2+g2*input;
      const c3=a3*x3-b3*y3+g3*input,c4=a4*x4-b4*y4+g4*input;
      q=p;p=sample;
      y1=x1;x1=c1;y2=x2;x2=c2;y3=x3;x3=c3;y4=x4;x4=c4;
      radiated[j]+=c1+c2+c3+c4;
    }
  }
}
// Near reflections belong to each instrument. A shared hall is sent
// separately from the complete section in the studio.
function place(x,chair,I,out,from,level,tail=true){
  const [L,R]=out,r=I.noise(stream(chair.key,68));
  const width=chair.width,p=chair.position;
  const gl=level*Math.sqrt(1-p),gr=level*Math.sqrt(1+p);
  const left=Math.round(5*Math.max(p,0)),right=Math.round(5*Math.max(-p,0));
  const early=I.sec(.0026+.00096*r()),back=I.sec(.0078+.0027*r());
  const side=I.sec(.0161+.0049*r()),far=I.sec(.0268+.0068*r());
  const ring=new Float64Array(2048);
  let top=0,low=0;
  for(let j=0;j<x.length;j++){
    const v=x[j];
    top+=.5*(v-top);low+=.026*(top-low);
    const a=ring[(j-early)&2047],b=ring[(j-back)&2047],c=ring[(j-side)&2047],d=ring[(j-far)&2047];
    ring[j&2047]=top-.43*low+.21*(a-b+c-.74*d);
    const mid=.22*a-.13*b+.137*c+.09*d;
    const edge=(.116*a+.185*b-.17*c+.16*d)*width;
    const i=j+from,fade=tail&&x.length-j<3840?smooth((x.length-1-j)/3840):1;
    L[i]+=gl*fade*((j>=left?x[j-left]:0)+mid+edge);
    R[i]+=gr*fade*((j>=right?x[j-right]:0)+mid-edge);
  }
}
module.exports={build,project,place,balance};

return module.exports})();
bundle[23]=(()=>{const module={exports:{}};
'use strict';
const {prepare,chairFor,seating,smooth,mix}=bundle[24];
const {excite}=bundle[25];
const {build,project,place,balance}=bundle[26];
function play(events,I,{duration,seed=813,params={},time,beatAt}={}){
  if(I.SR!==48000)throw RangeError('strings expects 48 kHz');
  if(!Number.isFinite(seed))throw RangeError('Invalid strings seed');
  const part=prepare(events,I,{seed,params,time,beatAt});
  const last=part.notes.at(-1);
  duration??=last?last.t+last.len+(last.release??.36)+.67:0;
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid strings duration');
  const out=I.stereo(duration);
  if(!last||!duration)return out;
  const n=out[0].length;
  // Only one instrument needs scratch space at a time. Reuse it across
  // chairs and skip rests longer than the resonating tail.
  let input=new Float32Array(0),output=new Float32Array(0);
  for(let k=0;k<part.players;k++){
    const chair=chairFor(part,k,I),body=build(chair,I);
    const strokes=seating(part,chair,I);
    let start=0,end=0;
    for(let j=0;j<strokes.length;j++){
      const e=strokes[j].at(-1);
      end=Math.max(end,I.sec(e.stop+e.release+.49));
      if(strokes[j+1]?.[0].t*I.SR<end)continue;
      const begin=I.sec(strokes[start][0].t),stop=Math.min(n,end);
      if(stop<=begin)break;
      const length=stop-begin;
      if(input.length<length){
        const size=Math.min(n,length+I.sec(.1));
        input=new Float32Array(size);output=new Float32Array(size);
      }else input.fill(0,0,length);
      const bridge=input.subarray(0,length),radiated=output.subarray(0,length);
      for(let i=start;i<=j&&strokes[i][0].t<duration;i++){
        for(const note of strokes[i])note.balance=balance(body,I.hz(note.pitch+note.bias*.01),note.pitch);
        excite(strokes[i],chair,I,bridge,begin);
      }
      project(bridge,body,radiated);
      place(radiated,chair,I,out,begin,.48*body.level/Math.sqrt(part.players),end<=n);
      start=j+1;
    }
  }
  const [l,r]=out;
  if(part.notes.some(e=>e.pan!==0)){
    let j=0;
    for(let i=0;i<n;i++){
      const t=i/I.SR;
      while(j+1<part.notes.length&&part.notes[j+1].t<=t)j++;
      const e=part.notes[j],p=part.notes[j-1];
      const pan=p?mix(p.pan,e.pan,smooth((t-e.t)/Math.min(e.len,.018))):e.pan;
      l[i]*=Math.sqrt(1-pan);r[i]*=Math.sqrt(1+pan);
    }
  }
  const fade=Math.min(n,I.sec(.012));
  for(let i=n-fade;i<n;i++){
    const g=smooth((n-1-i)/Math.max(1,fade-1));
    l[i]*=g;r[i]*=g;
  }
  return out;
}
module.exports={name:'strings',play,check:prepare};

return module.exports})();
bundle[28]=(()=>{const module={exports:{}};
'use strict';
// Reuse the studio's event grammar and desk identity, including its tie rules.
// Changing a fingering affects both hands. A change of string briefly leaves
// two lengths sounding. A finger change on the same string keeps one phase.
const {prepare,chairFor,stream,smooth,clip,mix}=bundle[24];
const tau=2*Math.PI, sr=48000;
function plan(events,I,{params={},seed=813,time,beatAt}={}){
  if(I.SR!==sr)throw Error('Section needs 48 kHz');
  if(!Number.isFinite(seed))throw Error('Invalid section seed');
  const part=prepare(events,I,{params,seed,time,beatAt});
  for(const [key,value] of [['proximity',.38],['tightness',.52],['shift',.48]]){
    const v=params[key]??value;
    if(!Number.isFinite(v)||v<0||v>1)throw RangeError(key+' must lie in 0…1');
    if(events.some(e=>e[key]!=null&&e[key]!==v))throw Error(key+' belongs in track params');
    part[key]=v;
  }
  return part;
}
// A small path search over playable strings and hand positions. Each stopped
// note has several solutions. Staying in position can be worth a darker note,
// while an exposed shift may favour carrying the same string across a leap.
function fingering(notes,c,I){
  const {model:m}=c;
  const rand=I.noise(stream(c.key,0x428f));
  const choice=.3*rand(),travel=1+.34*rand(),exchange=1+.34*rand();
  const span=[1,3,5-m.weight,7-2*m.weight];
  let last=[];
  const path=[];
  for(let i=0;i<notes.length;i++){
    const q=notes[i],p=notes[i-1],options=[];
    const gap=p?q.t-p.t-p.len:99, reset=gap>.33;
    const sing=q.vibrato??(.29+.48*smooth((q.len-.22)/.53));
    const rush=q.bounce||q.len<.18;
    for(let s=0;s<4;s++){
      const stop=q.pitch-m.open[s];
      if(stop<0)continue;
      const extra=s<3?Math.max(0,stop-(m.open[s+1]-m.open[s])):0;
      const price=.041*extra+.008*extra*extra+choice*(s/3-.5)+.08*rand();
      const open=stop===0;
      for(let finger=0;finger<(open?1:span.length);finger++){
        if(!open&&finger&&span[finger]-stop>.6)continue;
        const position=open?0:Math.max(0,stop-span[finger]);
        const wantOpen=open&&s>0?(rush?-.24:sing*1.3+.32*rand()):0;
        const cost=price+wantOpen+.022*position+.022*finger;
        let best=Infinity,prev=0;
        for(let j=0;j<last.length;j++){
          const b=last[j],d=Math.abs(s-b.string);
          const reach=open||b.open?0:Math.abs(position-b.position);
          const crowded=q.connected&&p?.slide>0&&Math.abs(q.delta)<=4;
          const crossing=exchange*(.29*d+.23*Math.max(0,d-1))*(crowded?9.5:q.connected?1.43:.68);
          const step=travel*(reach?1.5+.65*Math.min(reach,8):0)*.095*(rush?1.52:1);
          const slide=q.connected&&q.slide>0;
          const link=slide?(d?3.4:.013*reach):crossing+step;
          const value=b.cost+(reset?0:link)*(1-.71*smooth(gap/.3));
          if(value<best){best=value;prev=j}
        }
        options.push({cost:cost+(i?best:0),string:s,position,finger,open,prev});
      }
    }
    path.push(options);
    last=options;
  }
  const out=[];
  let index=0;
  for(let j=1;j<last.length;j++)if(last[j].cost<last[index].cost)index=j;
  for(let i=path.length-1;i>=0;i--){
    const e=path[i][index];
    out[i]=e;
    index=e.prev;
  }
  return out;
}
function principal(part,index,I){
  const c=chairFor(part,index,I),r=I.noise(stream(c.key,365));
  // Lead with the first chair. The remaining desks hear that pick-up.
  c.rank=part.players===1?0:index/(part.players-1);
  c.proximity=part.proximity;
  c.weight=(1+.14*r())*(1-.2*c.rank);
  c.wrist=.99+.23*r();
  c.bias=c.tuning*(.71+.49*c.rank);
  c.delay=.013*r()-.005+.019*c.rank;
  c.lean=.24*r();
  c.rake=.024*r();
  c.responseTime=.028+.035*c.rank+.014*r();
  c.lead=.042-.086*c.rank+.027*r();
  return c;
}
function schedule(part,c,I){
  const {notes}=part,hand=fingering(notes,c,I);
  const heavy=c.model.weight,rows=[];
  let up=false,ensemble=0;
  for(let i=0;i<notes.length;i++){
    const e=notes[i],b=notes[i-1],n=notes[i+1];
    const key=stream(c.key,e.seed),r=I.noise(key),desk=I.noise(stream(c.deskSeed,e.seed));
    const touch=e.connected,air=(1-e.v),soft=air*air;
    const {string,position,open}=hand[i];
    const previous=hand[i-1],cross=touch&&string!==previous.string;
    const shift=touch?Math.abs(previous.position-position):0;
    const fast=e.bounce||e.accent;
    const height=(e.pitch-c.model.low)/(c.model.high-c.model.low);
    const mass=heavy*(1-.52*height);
    const attack=e.attack??(e.bounce?.019+.015*mass:e.accent?.027+.02*mass:
      (.046+.206*soft+.031*mass)*(e.art==='tenuto'?.71:1))*c.response*(1+.26*r());
    const release=e.release??(e.bounce?.096+.077*mass:.122+.064*mass+.064*air)*(1+.37*r());
    const gap=b?e.t-b.t-b.len:99;
    if(gap>.21||e.accent)up=false;
    else if(!touch)up=!up;
    // Start setting the bow before a planned arrival. Carry a fraction of
    // each desk's preceding timing deviation forward to the next gesture.
    ensemble=.48*ensemble+.011*desk()+.006*r();
    const spread=(1.45-1.17*part.tightness)*(fast?.68:1)*(1+.15*heavy);
    const delay=(c.delay+ensemble+.009*e.jitter+.013*r())*spread;
    const pickup=cross?.022+.008*mass:touch?.004:Math.min(.071,attack*.39);
    const prev=b?e.t-b.t:Infinity,next=n?n.t-e.t:Infinity;
    const t=e.t+clip(delay-pickup,-Math.min(.36*prev,e.t,.097),Math.min(next*.33,e.len*.36));
    const pressure=e.v**1.35*1.18*(1+.05*r()+.043*e.weight)*c.level*(up?.97:1.035);
    const effort=e.brightness+c.color+c.rake+.04*r()+.096*(string/3-.5)-.009*position-.048*mass;
    const dir=e.delta>0?1:-1,shifted=smooth(shift/5),distance=Math.abs(e.delta);
    const time=e.slide??(distance===0?0:(.011+.01*heavy+(.045*shifted+.011)*part.shift*1.5)*(1+.46*r()));
    const aim=e.entry+(touch?-dir*(1+8*shifted):-6)+7*r()+4*e.lift;
    const lag=(.141+.108*r()+.067*mass)*(touch?.68:1);
    const rate=c.rate+.38*r()+.36*(height-.5)-.19;
    const end=e.t+e.len+Math.min(.14*e.len,.024)*(.5*r()+.38*desk()+.26*e.lift);
    rows.push({...e,key,string,position,open,cross,t,up,
      attack,release,pressure,effort,mass,aim,rate,
      stop:end,point:c.point+.012*r(),transition:time,lag:e.vibratoDelay??lag,
      bias:c.bias*(open?.52:1)+3.4*r()+1.4*desk(),
      trajectory:r()*1.1+.26,gesture:1+.22*r(),
      liftOff:(.079+.06*mass+.032*air)*(1+.21*r())*(up?.91:1.03),
      transit:.024+.028*r(),drop:distance?.13+.24*shifted+.07*r():0
    });
  }
  const strokes=[];
  for(let i=0;i<rows.length;i++){
    const e=rows[i],p=rows[i-1],n=rows[i+1],next=n?.t??Infinity;
    const tail=next-e.t;
    if(n?.connected)e.stop=next;
    else e.stop=Math.max(e.t+.000021,Math.min(e.stop,next-.009));
    if(e.bounce)e.stop=Math.min(e.stop,e.t+e.liftOff);
    e.len=e.stop-e.t;
    const depth=smooth((e.len-.15)/.38)*(.42+.38*e.v)*(.93-.31*heavy);
    e.depth=(e.open?0:(e.vibrato??depth))*e.gesture*c.vibrato;
    if(e.connected&&!e.cross){
      e.pre=Math.min(.72*e.transition,p.len*.42);
      e.post=Math.min(.28*e.transition,e.len*.43);
    }else{
      if(e.cross)e.attack=Math.min(e.attack,.052+.023*heavy);
      strokes.push([]);
    }
    e.attack=Math.max(.001,Math.min(e.attack,tail*.7,e.len*.78));
    if(n?.cross)e.release=Math.min(e.release,.074+.029*heavy);
    if(!n?.connected)e.release=Math.min(e.release,Math.max(.016,next-e.stop+(e.bounce?.04:.023)));
    strokes.at(-1).push(e);
  }
  return strokes;
}
function point(e,t){
  const age=t-e.t,u=clip(age/e.len),hump=Math.sin(Math.PI*u);
  const drift=e.bias+e.aim*(1-smooth(age/Math.min(.16,.45*e.len)))+e.fall*smooth((u-.69)/.31);
  const gain=e.pressure*10**(((e.swell+e.trajectory)*hump+e.ending*smooth(u))/20);
  const roll=e.depth*smooth((age-e.lag)/(.288+e.transit))*(1-.52*smooth((u-.83)/.17));
  return {note:e.pitch+.01*drift,gain,roll,rate:e.rate,color:e.effort,point:e.point,
    balance:e.balance,dip:0,tap:0,grain:e.grain,shift:0};
}
function travel(run,i,t){
  const e=run[i],left=t<e.t+e.len*.5;
  const a=left?run[i-1]:e,b=left?e:run[i+1];
  if(!a||!b)return point(e,t);
  const x=t-b.t,width=Math.min(.09,.45*a.len,.44*b.len);
  if(x< -Math.max(width,b.pre)||x>Math.max(width,b.post))return point(e,t);
  const u=smooth((x+width)/(2*width));
  const slide=b.pre+b.post,amount=slide?smooth((x+b.pre)/slide):Number(x>=0);
  const l=point(a,t),r=point(b,t);
  // Keep the old string's momentum through a hammer-on, ease pressure off
  // over a wider interval during a true audible shift.
  return {
    note:mix(l.note,r.note,amount),gain:mix(l.gain,r.gain,u),color:mix(l.color,r.color,u),
    point:mix(l.point,r.point,u),rate:mix(l.rate,r.rate,u),roll:mix(l.roll,r.roll,u),
    balance:mix(l.balance,r.balance,u),grain:mix(l.grain,r.grain,u),
    dip:b.drop*(1-smooth(Math.abs(x+.18*slide)/Math.min(width,.019+.51*slide))),
    tap:b.delta?1-smooth(Math.abs(x)/.013):0,
    shift:b.delta?(1-smooth(Math.abs(x+.21*slide)/Math.min(width,.043+.46*slide)))*
      (.34+.46*smooth(Math.abs(b.delta)/6)+.23*smooth(slide/.1)):0
  };
}
function motion(run,c,I,hop){
  const first=run[0],last=run.at(-1),span=last.stop-first.t;
  const r=I.noise(stream(first.key,8250));
  const heavy=c.model.weight,tick=hop/sr;
  let i=0,angle=c.phase+tau*r(),tempo=0,wrist=0,trim=0,drag=0,noise=0;
  let length=0,budget=(2.21+.61*heavy+.72*r())*c.wrist,direction=first.up?-1:1;
  // Repeated short strokes stay near the middle of the bow. Alternating
  // them at the frog and the tip would make a scale pulse in pairs.
  const reach=.16+.84*smooth(span*(.35+first.pressure)/(1.25+.35*heavy));
  const smoothFollow=1-Math.exp(-tick/c.responseTime);
  let slow=0,compression=0,elasticity=0;
  const woodRate=1-Math.exp(-tick/(.078+.085*heavy));
  const touchRate=1-Math.exp(-tick/(.025+.02*heavy));
  const pulse=tau*r(),pace=1+.28*r(),grip=.87+.18*r(),lean=c.lean+.22*r();
  const wander=I.noise(stream(first.key,8709));
  let left=wander(),right=wander(),then=0,next=.71+.29*wander();
  return frame=>{
    const t=frame/sr,age=t-first.t,after=t-last.stop;
    while(i+1<run.length&&t>=run[i+1].t)i++;
    const hand=travel(run,i,t);
    const press=hand.gain*10**(c.expression(t+c.lead)/20);
    const scaled=press<.83?press:.83+.34*(1-Math.exp(-2.94*(press-.83)));
    slow=frame===I.sec(first.t)?scaled:slow+smoothFollow*(scaled-slow);
    const dynamic=.39*scaled+.61*slow;
    compression+=touchRate*(dynamic-compression);
    elasticity+=woodRate*(compression-elasticity);
    length+=tick*(.26+1.12*dynamic);
    if(length>budget+.083){length-=budget;budget=(2.15+.62*heavy+.67*r())*c.wrist;direction=-direction}
    const turn=(1-smooth(Math.abs(length-budget)/.083))*(1-smooth((after+.16)/.16));
    const heel=direction*reach*(1-2*smooth(length/budget));
    // Independent bands of motor fluctuation. Vibrato phase is free across
    // finger changes and is never forced on an open string by a note option.
    tempo+=.013*(r()-tempo);wrist+=.022*(r()-wrist);
    trim+=.011*(r()-trim);drag+=.072*(r()-drag);noise+=.32*(r()-noise);
    if(age>=next){
      left=right;right=wander();then=next;next+=.73+.31*wander();
    }
    const wave=.76*Math.sin(tau*pace*age+pulse)+.44*mix(left,right,smooth((age-then)/(next-then)));
    const start=smooth(age/first.attack);
    const end=smooth(after/last.release);
    const release=smooth(after/Math.min(.07,last.release*.75));
    const initial=1-smooth(age/(.06+first.attack*.62));
    const contact=smooth(age/Math.max(.003,Math.min(.019,.3*first.attack)))*(.44+.56*Math.sqrt(start))*(1-end);
    const accent=(first.accent?1:first.bounce?.64:first.cross?0:.19)*(1-smooth(age/.123));
    const bounce=first.bounce?smooth(age/span):0;
    const bite=(1-smooth(age/(first.attack+.061)))*grip*(first.cross?.36:1);
    angle+=tau*tick*(hand.rate+.32*wave+2.44*tempo+.27*(dynamic-.45));
    const vibrato=Math.sin(angle+.13*Math.sin(2*angle))*hand.roll*(1+1.4*wrist+.13*wave);
    const cents=35*vibrato+57*trim+(5+21*initial+12*hand.dip)*noise-5*end-3*bounce-4*turn;
    const effort=clip(hand.color+.58*(dynamic-.56)+.42*wrist+.093*heel+.083*wave+
      .067*accent+.061*vibrato+.16*drag-.26*release-.22*bounce);
    const speed=1+1.06*wrist+.29*drag+.058*heel+.054*wave+.086*lean*Math.sin(Math.PI*clip(age/span));
    const joined=first.cross?1-.34*(1-smooth(age/Math.min(.245,span*.48))):1;
    const force=dynamic*speed*joined*(1-hand.dip)*(1-.42*turn)*(1+.072*accent)*(1-.38*bounce);
    return {
      freq:I.hz(hand.note+cents*.01),effort,
      pressure:force*start*(1-end)*hand.balance,
      point:clip(hand.point+.085*(.5-effort)+.011*wave+.048*drag+.022*wrist,.047,.235),
      friction:dynamic*hand.balance*contact*(1-.66*release)*(1+.17*turn)*(.08+1.76*hand.grain),
      grip:bite+turn*.39+hand.dip+.3*release,
      catchHair:.88*bite+.75*turn+.67*hand.shift+.36*release+.41*Math.abs(compression-elasticity),
      impact:(.086+accent)*initial+.12*hand.tap+.032*turn,
      movement:drag+.33*noise,tension:compression-elasticity,bow:heel+2.6*trim,turn
    };
  };
}
module.exports={plan,principal,schedule,motion,fingering};

return module.exports})();
bundle[29]=(()=>{const module={exports:{}};
'use strict';
const {stream,mix,smooth}=bundle[24];
const {motion}=bundle[28];
const sr=48000,tau=2*Math.PI,hop=72,max=32;
function read(line,i){
  const a=Math.floor(i);
  return mix(line[a&4095],line[(a+1)&4095],i-a);
}
function excite(run,c,I,out,origin,surface){
  const a=run[0],b=run.at(-1),begin=I.sec(a.t),stop=Math.min(out.length+origin,I.sec(b.stop+b.release));
  if(stop<=begin)return;
  const rand=I.noise(stream(a.key,5303)),control=motion(run,c,I,hop);
  const wave=I.noise(stream(a.key,8704)),identity=I.noise(stream(c.bodySeed,3361+a.string));
  const heavy=c.model.weight;
  const rub=new Float64Array(4096),torque=new Float64Array(4096);
  const state=()=>new Float64Array(max);
  // Seed an identity per physical string. Its harmonic coefficients evolve
  // around that identity during the stroke, with independent roughness,
  // phase drift and a common contact point controlled by the bow hand.
  const amplitude=state(),phase=state(),drift=state(),flutter=state(),offset=state(),hue=state(),spin=state();
  const u=state(),v=state(),du=state(),dv=state(),tilt=state(),nudge=state(),speed=state();
  for(let k=0;k<max;k++){
    const h=k+1;
    phase[k]=(1.49+1.5*smooth((h-1)/5))*identity()+.23*wave()+.46*Math.sin(h*.48);
    amplitude[k]=(1+.18*identity())*(1+.18*smooth((h-1)/2))/(Math.PI*h);
    drift[k]=.046*wave();flutter[k]=.12*wave();offset[k]=.15*wave();hue[k]=.07*wave();
    tilt[k]=Math.log(h);
    nudge[k]=smooth((h-1)/8);
    speed[k]=.026+.012*identity();
  }
  // A short increase in pressure changes the bridge range first. The lower
  // response swells as the hand settles. Keep motion through a long hold.
  function harmonicFrame(m,first){
    const f=m.freq,hot=m.effort,g=m.grip;
    const cutoff=(3910-995*heavy)*(1+.75*(hot-.48));
    const contact=m.point,grain=m.movement;
    const count=Math.min(max,Math.ceil(9200/f));
    const color=.92*(hot-.5)-.093-.092*heavy;
    for(let k=0;k<count;k++){
      const h=k+1,q=f*h,kind=nudge[k],speedy=speed[k];
      flutter[k]+=speedy*(wave()-flutter[k]);
      drift[k]+=.056*(flutter[k]-drift[k]);
      hue[k]+=.14*(wave()-hue[k]);
      offset[k]+=.046*(hue[k]-offset[k]);
      const slope=Math.exp(color*tilt[k]);
      const high=1/(1+(q/cutoff)**2);
      const spread=.14+.86*kind;
      spin[k]+=.18*kind*flutter[k];
      const bend=phase[k]+spin[k]+spread*(4.75*drift[k]+.88*grain+.63*g*hue[k]);
      const loss=1-.34*Math.cos(tau*contact*h+.35*grain);
      const mod=1+(.6+2.1*kind)*offset[k]+(.08+.47*kind)*hue[k];
      // At the top of a violin's range even the fundamental can lie in
      // the bridge band. Reduce the motion of that whole band there to
      // keep short up-bows from losing the core pitch.
      const nearBridge=smooth((q-650)/1800)/(1+(Math.max(0,f-1000)/740)**2);
      const wood=(1-smooth((q-420)/800));
      const articulation=1+(.34*nearBridge-.21*wood)*m.tension+
         (.19*nearBridge-.056*wood)*m.bow-.23*nearBridge*m.turn;
      const energy=amplitude[k]*slope*high*mod*(.54+.46*loss)*(1-smooth((q-6350)/2670))*articulation;
      const x=energy*Math.cos(bend),y=energy*Math.sin(bend);
      if(first){u[k]=x;v[k]=y}
      du[k]=(x-u[k])/hop;dv[k]=(y-v[k])/hop;
    }
    return count;
  }
  let prior=control(begin),angle=tau*(.5+.5*rand());
  let count=harmonicFrame(prior,true);
  const sign=a.up?-1:1;
  const grainStream=I.noise(stream(a.key,3433));
  let dust=0,hair=0,fibre=0,skin=0,thud=0,air=0,seam=0,rumble=0;
  let fleck=0,life=0,haze=0,low=0,grainPeriod=0;
  for(let base=begin;base<stop;base+=hop){
    const next=control(base+hop),until=Math.min(stop,base+hop);
    const active=harmonicFrame(next,false),size=Math.max(active,count);
    for(let k=active;k<size;k++){
      du[k]=-u[k]/hop;dv[k]=-v[k]/hop;
    }
    for(let j=base;j<until;j++){
      const p=(j-base)/hop,freq=mix(prior.freq,next.freq,p),period=sr/freq;
      const hot=mix(prior.effort,next.effort,p),stress=mix(prior.grip,next.grip,p);
      const pressure=mix(prior.pressure,next.pressure,p);
      const grain=mix(prior.friction,next.friction,p),tap=mix(prior.impact,next.impact,p);
      const catchHair=mix(prior.catchHair,next.catchHair,p);
      const n=rand();
      dust+=.067*(n-dust);air+=.53*(n-air);
      angle+=tau*(1+(.006+.031*stress)*dust)/period;
      if(angle>tau)angle-=tau;
      const x=Math.cos(angle),y=Math.sin(angle),xx=2*x;
      // Advance all coherent harmonics from one angle, interpolating their
      // complex weights. A sudden leap can momentarily outrun the frame.
      const audible=Math.floor(period*.46);
      let c0=1,c1=x,s0=0,s1=y,core=0;
      for(let k=0;k<size;k++){
        if(k<audible)core+=c1*u[k]+s1*v[k];
        u[k]+=du[k];v[k]+=dv[k];
        const c2=xx*c1-c0,s2=xx*s1-s0;
        c0=c1;c1=c2;s0=s1;s1=s2;
      }
      hair+=.54*(read(rub,j-period*1.004+.85)-hair);
      skin+=.46*(read(torque,j-period*.505+1.16)-skin);
      const scrape=(air-.89*dust)*(.83+.22*x+.12*y);
      rub[j&4095]=.54*hair+scrape;
      torque[j&4095]=-.33*skin+scrape;
      seam+=.17*(hair-seam);
      fibre+=.58*(.64*hair-.39*seam+.32*skin+.58*scrape-fibre);
      thud+=.065*(n-thud);rumble+=.013*(thud-rumble);
      const rasp=fibre*(.023+.083*stress+.02*hot+.029*catchHair);
      // Individual grains catch and let go in small clusters. A little of
      // this sound comes straight off the hair before exciting the plates.
      if(--grainPeriod<=0){
        grainPeriod=Math.max(64,Math.round((620+490*grainStream())/(.61+stress)));
        life=.68+.63*grainStream();
      }
      fleck+=.009*(life-fleck);life*=.9976;
      haze+=.48*(air+.39*skin-haze);low+=.17*(haze-low);
      surface[j-origin]+=(haze-low)*grain*(.012+.132*catchHair+.016*fleck)*(.63+.84*fleck);
      const transient=((thud-rumble)*.85+(air-thud)*.06)*tap;
      out[j-origin]+=sign*(pressure*core+grain*(rasp+transient));
    }
    prior=next;count=active;
  }
}
module.exports={excite};

return module.exports})();
bundle[31]=(()=>{const module={exports:{}};
'use strict';
const {stream,smooth}=bundle[24];
// Each chair has an individual path to the near pair, a back radiation
// path and a floor reflection. The surrounding hall still belongs to Stage.
function capture(common,angle,c,I,out,origin,level,fade,surface){
  const [L,R]=out,r=I.noise(stream(c.key,4017));
  const p=c.position,width=c.width,near=c.proximity;
  const panL=level*Math.sqrt(1-p),panR=level*Math.sqrt(1+p);
  const dl=Math.round(Math.max(0,p*19)),dr=Math.round(Math.max(0,-p*19));
  const floor=I.sec(.0024+.00083*r()),screen=I.sec(.0089+.0029*r());
  const ceiling=I.sec(.0237+.0059*r()),sideA=I.sec(.0146+.0057*r()),sideB=I.sec(.0217+.0081*r());
  const nearL=I.sec(.039+.0096*r()),nearR=I.sec(.042+.0084*r());
  const image=I.sec(.0047+.0017*r());
  const pat=.61*r(),orientation=.34+.23*r();
  const mic=.46+.46*near;
  const fx=(.95-.68*near)*(1+.18*c.rank);
  const floorLine=new Float64Array(4096),back=new Float64Array(4096),source=new Float64Array(32);
  let low=0,lower=0,high=0,far=0,sideLow=0;
  const focus=.19+.29*near;
  const roomPair=.79-.33*near;
  const diff=.022+.009*r(),phase=2*Math.PI*r(),tempo=2*Math.PI*(.46+.17*r())/I.SR;
  let position=pat+.28*Math.sin(phase+tempo*origin),step=0;
  for(let i=0;i<common.length;i++){
    if((i&127)===0)step=(pat+.28*Math.sin(phase+tempo*(i+origin+128))-position)/128;
    position+=step;
    const hair=surface?surface[i]*(.49+.69*near)*(1-.34*c.model.weight):0;
    const v=common[i],a=angle[i]+.62*hair,front=v+position*a+hair;
    high+=mic*(front-high);lower+=.035*(v-lower);
    low+=.38*(v-.66*a-low);far+=.47*(v+.94*a-far);
    const first=floorLine[(i-floor)&4095],bounce=back[(i-screen)&4095],roof=back[(i-ceiling)&4095];
    const left=back[(i-sideA)&4095],right=floorLine[(i-sideB)&4095];
    const wideL=floorLine[(i-nearL)&4095],wideR=back[(i-nearR)&4095];
    const frontWall=back[(i-image)&4095];
    floorLine[i&4095]=low-.44*lower+.23*(bounce-roof);
    back[i&4095]=far-.34*lower+.15*(frontWall+left-right);
    sideLow+=diff*(high-sideLow);
    source[i&31]=(high-.87*sideLow)*roomPair;
    const spot=high-source[i&31];
    const reflection=fx*(.29*first+.25*bounce-.19*roof+.18*frontWall+.14*(left+right)+.12*(wideL-wideR));
    const side=fx*(.36*(left-right)+.25*(wideL+wideR)-.08*bounce);
    const stereo=width*(side+orientation*focus*a);
    const limit=fade&&i>common.length-3360?smooth((common.length-1-i)/3360):1;
    L[i+origin]+=limit*(panL*(spot+source[(i-dl)&31])+level*(reflection+stereo));
    R[i+origin]+=limit*(panR*(spot+source[(i-dr)&31])+level*(reflection-stereo));
  }
}
module.exports={capture};

return module.exports})();
bundle[30]=(()=>{const module={exports:{}};
'use strict';
const {stream,clip,smooth}=bundle[24];
const sr=48000,tau=Math.PI*2;
const {edit}=bundle[19];
const {capture}=bundle[31];
// Design frequencies in Hz. Low modes are shared by all radiation directions,
// high modes have different sign and strength across the instrument's surface.
const plates={
  violins:[185,1,1,[276,384,454,532,579,652,722,835,931,1038,1175,1296,1420,1602,1833,2074,2304,2565,2892,3164,3533,3957,4533,4991,5534,6348,7394,8863,10954]],
  violas:[141,.91,1.03,[225,314,378,427,492,580,676,752,823,951,1101,1236,1411,1623,1784,2006,2262,2534,2893,3243,3722,4141,4775,5310,6037,6850,7886,9572]],
  cellos:[70,.76,1.16,[98,134,176,209,235,278,308,357,405,469,544,624,728,819,933,1082,1236,1488,1686,1965,2275,2620,3091,3564,4167,4778,5534,6496,7856,9011]],
  basses:[41,.6,1.21,[58,72,93,114,129,146,177,218,276,319,362,424,505,610,702,845,1015,1186,1444,1645,1934,2235,2618,3211,3833,4581,5511,6752,8093]]
};
function body(c,I){
  const [cut,scale,level,profile]=plates[c.section],r=I.noise(stream(c.bodySeed,1731));
  const modes=[];
  const mode=(f,bw,g,pattern)=>{
    const w=tau*f/sr,a=.5*bw*Math.sin(w),b=1/(1+a);
    modes.push([2*Math.cos(w)*b,(1-a)*b,a*b*g,pattern]);
  };
  for(let i=0;i<profile.length;i++){
    const f=profile[i]*(1+.042*r())/c.size;
    const high=smooth((f/scale-350)/2800),shape=f/scale;
    const hill=Math.exp(-.5*((shape-2840)/866)**2);
    const bridge=(.71+.42*hill)*Math.min(1,4750/shape);
    const strength=bridge*(.91+.27*r())*(i===1?.73:1);
    const sign=r()<(i<6?-.63:-.19)?-1:1;
    const width=(.070+.036*high)*(1+.31*r());
    const lobe=(.13+.82*high)*r();
    mode(f,width,sign*strength,lobe);
    if(i%2===0)mode(f*(1.069+.024*r()),.48*width,-sign*strength*(.61+.31*r()),-.71*lobe);
  }
  // The open-string modes and their octaves ring beyond release.
  for(const key of c.model.open){
    const f=I.hz(key+.021*r());
    mode(f,.008+.002*r(),.36+.08*r(),.08*r());
    mode(2*f,.011+.002*r(),.21+.07*r(),.21*r());
  }
  while(modes.length%4)modes.push([0,0,0,0]);
  return {modes,level,low:c.model.low,pole:1-Math.exp(-tau*cut*.88/sr)};
}
// Sound a unit impulse through this exact plate and near pair. Read the
// centre Fourier window once per chair. A small band around each harmonic
// predicts the level as the player's pitch moves through a resonance. This
// estimate is constant for the duration of a note, preserving its dynamics.
function sensitivity(body,c,I){
  const size=16384,n=size/2,impulse=new Float32Array(n);
  const shared=impulse.slice(),angular=impulse.slice(),bus=I.stereo(n/sr);
  impulse[0]=1;
  radiate(impulse,body,shared,angular);
  capture(shared,angular,c,I,bus,0,1,false);
  let energy;
  edit(bus,{size,hop:n},frame=>{
    if(frame.start===-n)energy=frame.source.power.map(x=>x*size*size/4);
  });
  function sample(hz){
    const pos=hz*size/sr,i=Math.floor(pos);
    return energy[i]+(energy[i+1]-energy[i])*(pos-i);
  }
  return (freq,e)=>{
    let power=0;
    const heavy=c.model.weight;
    const hue=.56*e.effort+.44*.5;
    const cutoff=(3910-995*heavy)*(1+.75*(hue-.48));
    for(let k=1;k<=32&&freq*k<9100;k++){
      const f=freq*k;
      const tilt=.92*(hue-.5)-.093-.092*heavy;
      const hold=1-.16*Math.cos(tau*e.point*k);
      const partial=(1+.18*smooth((k-1)/2))*k**(tilt-1)*hold/(1+(f/cutoff)**2);
      const response=.4*sample(f)+.3*(sample(f*.991)+sample(f*1.009));
      power+=response*partial*partial;
    }
    const reach=1.18-.42*smooth((e.pitch-body.low-2)/21);
    const high=smooth((freq-1200)/1280);
    return reach*clip((.81/Math.max(.04,Math.sqrt(power)*reach*body.level))**.84,.47,2.04+.46*high);
  };
}
// Feed the same plate motion to a shared and an angular pressure component.
// A nearby listener, a rear wall and a floor bounce can hear different spectra
// even when their distances are equal.
function radiate(input,plate,common,angular){
  let x=0,z=0;
  for(let i=0;i<input.length;i++){
    x+=plate.pole*(input[i]-x);z+=plate.pole*(input[i]-x-z);
    input[i]-=x+z;
    common[i]=.334*input[i];
    angular[i]=0;
  }
  for(let k=0;k<plate.modes.length;k+=4){
    const [a1,b1,g1,l1]=plate.modes[k],[a2,b2,g2,l2]=plate.modes[k+1];
    const [a3,b3,g3,l3]=plate.modes[k+2],[a4,b4,g4,l4]=plate.modes[k+3];
    let x1=0,y1=0,x2=0,y2=0,x3=0,y3=0,x4=0,y4=0,h=0,p=0;
    for(let j=0;j<input.length;j++){
      const q=input[j]-p;
      p=h;h=input[j];
      const t1=a1*x1-b1*y1+g1*q,t2=a2*x2-b2*y2+g2*q;
      const t3=a3*x3-b3*y3+g3*q,t4=a4*x4-b4*y4+g4*q;
      y1=x1;x1=t1;y2=x2;x2=t2;y3=x3;x3=t3;y4=x4;x4=t4;
      common[j]+=t1+t2+t3+t4;
      angular[j]+=l1*t1+l2*t2+l3*t3+l4*t4;
    }
  }
}
module.exports={body,sensitivity,radiate};

return module.exports})();
bundle[27]=(()=>{const module={exports:{}};
'use strict';
const {plan,principal,schedule}=bundle[28];
const {excite}=bundle[29];
const {body,sensitivity,radiate}=bundle[30];
const {capture}=bundle[31];
const {smooth,mix}=bundle[24];
function play(events,I,options={}){
  const part=plan(events,I,options),last=part.notes.at(-1);
  const duration=options.duration??(last?last.t+last.len+(last.release??.42)+.62:0);
  if(!Number.isFinite(duration)||duration<0)throw Error('Invalid section duration');
  const bus=I.stereo(duration),n=bus[0].length;
  if(!last||!n)return bus;
  let buffers=Array.from({length:4},()=>new Float32Array(0));
  for(let player=0;player<part.players;player++){
    const chair=principal(part,player,I),plate=body(chair,I);
    const runs=schedule(part,chair,I),balance=sensitivity(plate,chair,I);
    let start=0,end=0;
    for(let j=0;j<runs.length;j++){
      const note=runs[j].at(-1);
      end=Math.max(end,I.sec(note.stop+note.release+.49));
      if(runs[j+1]?.[0].t*I.SR<end)continue;
      const origin=I.sec(runs[start][0].t),count=Math.min(n,end)-origin;
      if(count<=0)break;
      if(buffers[0].length<count)buffers=buffers.map(()=>new Float32Array(count));
      const [input,shared,angular,surface]=buffers.map(x=>x.subarray(0,count));
      input.fill(0);surface.fill(0);
      for(let k=start;k<=j&&runs[k][0].t<duration;k++){
        for(const e of runs[k])e.balance=balance(I.hz(e.pitch+e.bias*.01),e);
        excite(runs[k],chair,I,input,origin,surface);
      }
      radiate(input,plate,shared,angular);
      capture(shared,angular,chair,I,bus,origin,.49*plate.level*chair.weight/Math.sqrt(part.players),end<=n,surface);
      start=j+1;
    }
  }
  const [l,r]=bus;
  if(part.notes.some(e=>e.pan!==0)){
    let j=0;
    for(let i=0;i<n;i++){
      const t=i/I.SR;
      while(j+1<part.notes.length&&part.notes[j+1].t<=t)j++;
      const e=part.notes[j],p=part.notes[j-1];
      const pan=p?mix(p.pan,e.pan,smooth((t-e.t)/Math.min(e.len,.018))):e.pan;
      l[i]*=Math.sqrt(1-pan);r[i]*=Math.sqrt(1+pan);
    }
  }
  const fade=Math.min(n,I.sec(.012));
  for(let j=n-fade;j<n;j++){
    const g=smooth((n-1-j)/Math.max(1,fade-1));
    l[j]*=g;r[j]*=g;
  }
  return bus;
}
module.exports={name:'sectionlab',play,check:plan};

return module.exports})();
bundle[34]=(()=>{const module={exports:{}};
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

return module.exports})();
bundle[33]=(()=>{const module={exports:{}};
'use strict';
// All rates refer to amplitude. Frequencies in hertz, time in seconds.
const {collision}=bundle[34];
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

return module.exports})();
bundle[35]=(()=>{const module={exports:{}};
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

return module.exports})();
bundle[36]=(()=>{const module={exports:{}};
'use strict';
// Pressure on a shared resonant plate. Most modes are poorly heard at one
// microphone and stronger at the other. The local concentration of poles
// rises as the board becomes subdivided by ribs.
const {noise,rate,tau,ease}=bundle[33];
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

return module.exports})();
bundle[37]=(()=>{const module={exports:{}};
'use strict';
const {rate,tau,ease,bound,keyScale,noise}=bundle[33];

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

return module.exports})();
bundle[38]=(()=>{const module={exports:{}};
'use strict';
const {rate,tau,ease,bound,noise,resonate}=bundle[33];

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

return module.exports})();
bundle[39]=(()=>{const module={exports:{}};
// A hammer voicing for an acoustic piano part. The shape and duration of
// the pressure at contact decide which modes survive the impact.
'use strict';
const {hammer,noise,bound,ease,rate,tau,doublet,resonate}=bundle[33];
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

return module.exports})();
bundle[32]=(()=>{const module={exports:{}};
'use strict';
const {rate,keyScale,noise,hammer,bank,axial}=bundle[33];
const {frame}=bundle[35];
const {plate}=bundle[36];
const {dampers}=bundle[37];
const {mechanism,impact,lid,duplex,pedalAction}=bundle[38];
const concert=bundle[39];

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

return module.exports})();
bundle[40]=(()=>{const module={exports:{}};
// One musician, concert pitches. A pressure gesture and a fingering gesture
// have separate clocks. The air can stay open through a run of key changes.
'use strict';
const sr=48000,tau=2*Math.PI,hop=48;
const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
const s=x=>{x=clamp(x);return x*x*(3-2*x)};
const mix=(a,b,t)=>a+(b-a)*t;
const bell=(x,c,w)=>1/(1+((x-c)/w)**2);
const frames={
  air:[.5,0,1],brightness:[.5,0,1],embouchure:[.5,0,1],
  vibrato:[null,0,1],cents:[0,-200,200],pan:[0,-1,1],expression:[0,-36,12]
};
const notes={
  swell:[0,-24,12],ending:[0,-36,12],entry:[0,-200,200],fall:[0,-200,200],
  attack:[null,.003,1],release:[null,.005,1],vibratoDelay:[null,0,4],
  trill:[0,-5,5],trillRate:[7,2,14],trillDelay:[.14,0,12],
  keys:[.5,0,1],inhale:[.5,0,1]
};
function check(x,min,max,name){
  if(!Number.isFinite(x)||x<min||x>max)throw RangeError(name+' must be in '+min+'…'+max);
  return x;
}
function lane(points,lo,hi,name,beatAt){
  if(!Array.isArray(points))return check(points,lo,hi,name);
  if(!points.length||typeof beatAt!=='function')throw Error(name+' needs points and a beat clock');
  let beat=-Infinity;
  for(const p of points){
    if(!Array.isArray(p)||p.length!==2||!Number.isFinite(p[0])||p[0]<=beat)
      throw Error(name+' needs increasing [beat, value] pairs');
    check(p[1],lo,hi,name);
    beat=p[0];
  }
  let k=0;
  return b=>{
    while(k&&points[k][0]>b)k--;
    while(k+1<points.length&&points[k+1][0]<=b)k++;
    const a=points[k],z=points[k+1];
    return z?mix(a[1],z[1],s((b-a[0])/(z[0]-a[0]))):a[1];
  };
}
const value=(x,b)=>typeof x==='function'?x(b):x;
function prepare(events,I,params,seed,beatAt){
  const all=[],runs=[],cache=new Map();
  for(const [i,event] of events.entries()){
    const e={...params,...event},name='wind note '+i+(e.beat==null?'':' at beat '+e.beat)+' ';
    const voice=e.voice??'flute',tongue=e.tongue??'auto',reed=voice==='clarinet';
    if(!reed&&voice!=='flute')throw RangeError(name+'voice must be flute or clarinet');
    if(!['auto','slur','soft','hard'].includes(tongue))throw RangeError(name+'tongue must be auto, slur, soft or hard');
    const t=check(e.t,0,Infinity,name+'start'),len=check(e.dur??e.len,Number.EPSILON,Infinity,name+'duration');
    const pitch=check(e.pitch,reed?50:60,96,name+voice+' pitch'),v=check(e.velocity??.7,0,1,name+'velocity');
    if(!v)continue;
    const id=check(e.seed??I.sec(t),-Infinity,Infinity,name+'seed');
    const n={t,len,pitch,v,reed,tongue,seed:Math.imul(id,0x3497bde1)^seed};
    for(const [k,[d,lo,hi]] of Object.entries(notes)){
      const x=e[k]??d;n[k]=x==null?null:check(x,lo,hi,name+k);
    }
    for(const [k,[d,lo,hi]] of Object.entries(frames)){
      const x=e[k]??d;
      if(x==null)continue;
      if(!cache.has(k))cache.set(k,new Map());
      const c=cache.get(k);
      if(!c.has(x))c.set(x,lane(x,lo,hi,name+k,beatAt));
      n[k]=c.get(x);
    }
    check(pitch+n.trill,reed?50:60,96,name+voice+' trill pitch');
    const r=I.noise(n.seed^0x643fa71);
    // Draw the same sequence when one option is overridden.
    n.aim=r()*2.75;n.angle=r()*.044;n.rate=(reed?4.86:5.04)+r()*.31;
    n.attackColor=.58+r()*.15;
    n.weight=r()*.105;n.pitchArc=r()*4.1;
    const low=s((74-pitch)/16),a=(.026+.027*low+.033*(1-v)+r()*.012)*(tongue==='hard'?.53:tongue==='soft'?1.25:1);
    const rel=.096+.037*low+.023*r(),wait=.148+.042*r();
    n.attack??=a;n.release??=rel;n.vibratoDelay??=wait;
    all.push(n);
  }
  all.sort((a,b)=>a.t-b.t);
  for(const [i,n] of all.entries()){
    const prev=all[i-1],next=all[i+1];
    if(prev&&I.sec(prev.t)===I.sec(n.t))throw RangeError('Wind is monophonic. Split simultaneous notes across tracks.');
    if(prev&&prev.reed!==n.reed)throw RangeError('Use one wind voice per track.');
    const joined=prev&&n.t<=prev.t+prev.len+.015000001;
    if(joined){
      prev.len=n.t-prev.t;
      n.stroke=n.tongue==='hard'?1:n.tongue==='soft'?.67:n.tongue==='slur'?0:n.pitch===prev.pitch?.83:0;
    }else{
      if(prev)prev.release=Math.min(prev.release,n.t-prev.t-prev.len);
      runs.push([]);
      n.stroke=n.tongue==='hard'?1:n.tongue==='soft'?.31:.59;
    }
    if(next)n.len=Math.min(n.len,next.t-n.t);
    n.vibrato??=(n.reed?.095:.59)*s((n.len-.22)/.43);
    runs.at(-1).push(n);
  }
  return runs;
}

// Key movements are discrete even where the embouchure change is slow.
// Give each ornament time to return to the main note before its release.
function fingers(run,I,end){
  const out=[];
  for(const n of run){
    if(n.t>end+.15)break;
    const r=I.noise(n.seed^0x7e312da1);
    function change(t,pitch,trill){
      const last=out.at(-1),d=last?pitch-last.pitch:0;
      const leap=s(Math.abs(d)/9);
      const cross=last&&register(n.reed,last.pitch)!==register(n.reed,pitch);
      const travel=(.0066+.0024*r()+.0042*leap)*(trill?.66:1);
      out.push({t,pitch,travel,shade:r(),lift:(trill?.56:1)*(d?.16+.27*leap+(cross?.2:0):0),
        impact:n.keys*(d?(trill?.46:1)*(.72+.18*r()+leap*.23):last?0:.25),
        accent:trill?0:n.stroke,split:cross?1:0});
    }
    change(n.t,n.pitch,false);
    if(!n.trill)continue;
    const span=.5/n.trillRate;
    let t=n.t+n.trillDelay+Math.min(.042,span*.73),i=0;
    while(t<Math.min(end+.15,n.t+n.len-span*1.68)){
      const step=()=>span*(1+.05*r()+.115*Math.exp(-i++*.42));
      change(t,n.pitch+n.trill,true);
      t+=step();
      change(t,n.pitch,true);
      t+=step();
    }
  }
  return out;
}
function register(reed,p){
  return reed?(p<69?1:3):(p<74?1:p<86?2:p<91?3:4);
}
function gesture(n,t,beat){
  const a=t-n.t,u=clamp(a/n.len);
  const volts=value(n.expression,beat)+Math.sin(Math.PI*u)*n.swell+s(u)*n.ending;
  const push=s(a/Math.min(.18,.47*n.len))*(1-s((u-.44)/.49));
  const relax=s((u-.57)/.43);
  const v=n.v*10**(volts/20)*(.953+(.13+n.weight)*push-.073*relax);
  return {
    pressure:v<.88?v:.88+.25*(1-Math.exp(-4*(v-.88))),
    cents:n.aim+value(n.cents,beat)+n.entry*(1-s(a/Math.min(.12,.45*n.len)))+n.fall*s((u-.61)/.39)
      +n.pitchArc*push-2.9*relax,
    vib:value(n.vibrato,beat)*s((a-n.vibratoDelay)/.21)*(1-.46*s((u-.87)/.16)),
    rate:n.rate,air:value(n.air,beat),bright:value(n.brightness,beat)+n.angle,
    lip:value(n.embouchure,beat),pan:value(n.pan,beat)
  };
}
function breath(run,k,t,beat){
  const e=run[k],left=t-e.t<e.len*.5?k-1:k,a=run[left],b=run[left+1];
  const width=a&&b?Math.min(.052,.47*a.len,.47*b.len):0;
  let g;
  if(width>0&&Math.abs(t-b.t)<width){
    g=gesture(a,t,beat);
    const h=gesture(b,t,beat),f=s(.5+.5*(t-b.t)/width);
    for(const key of Object.keys(g))g[key]=mix(g[key],h[key],f);
  }else g=gesture(e,t,beat);
  g.closed=0;
  if(a&&b&&b.stroke){
    const dt=t-b.t;
    const before=Math.min(.41*a.len,.016+.022*b.stroke);
    const after=Math.min(.45*b.len,b.attack*.69);
    g.closed=b.stroke*(1-s(dt<0?-dt/before:dt/after));
  }
  return g;
}

// A pressure-dependent pair of smoothed flow edges per cycle. The time
// between them follows jet offset (flute) or reed closure (clarinet).
// Solve for the locked harmonics, allowing the two edges to approach
// symmetry. The free, noisy response of the bore is computed at audio rate.
function source(q,reed,f,pitch,drive,lip,focus,pulse,opening){
  const harmonics=q.partials;
  const width=reed?.5+.05*(lip-.5)+.049*(drive-.6):.479-.119*lip-.061*drive;
  const a=Math.PI*width,y=Math.sin(a),c=2*Math.cos(a);
  const low=1-s((pitch-61)/14),high=s((pitch-75)/15);
  const flare=reed?s((pitch-66)/5):0;
  const reach=reed?1.59+5.72*drive**2+1.48*focus:1.1+1.95*drive**2+.57*focus;
  const cutoff=reed?1440+1560*drive+1160*flare:1190+865*drive+580*high;
  let v=y,z=0,sum=0;
  for(let i=0;i<harmonics.length;i++){
    const h=i+1,hz=h*f;
    let w=0;
    if(h===1)w=1;
    else if(hz<18100){
      const ratio=(h-1)/reach,edge=(1+ratio*.53)*Math.exp(-ratio);
      const band=1/(1+(hz/cutoff)**(reed?2.74:2.25));
      const shade=.91+.23*Math.sin(.0051*hz+.66*h+lip*2)+.17*Math.sin(h*1.78+pitch*.73);
      const motion=1+pulse*(.115+.035*Math.min(7,h))+.3*opening*bell(h,2,.93);
      if(reed){
        // Upper even partials emerge before the lower ones. Above the
        // register break their radiated strength is much less suppressed.
        const even=.06+.63*s((hz-470)/1430)+flare*.55;
        const weight=h%2?v/y:(v/y*.65+(h%4?-1:1)*even);
        const core=.67+.43*bell(hz,790,510)+.48*bell(hz,2300,440)+.22*bell(hz,3250,310);
        w=weight*core*edge*band*(.14+1.43*drive)*h**(-.32)*shade*motion;
      }else{
        const core=.64+.75*bell(hz,975,610)+.37*bell(hz,2150,600);
        const support=1+low*(.49+.66*bell(h,2,1))-.41*high;
        w=v/y*core*edge*band*(.046+1.17*drive**1.53)*support*shade*motion;
      }
      w*=1-s((hz-15200)/2900);
    }
    // Higher modes of the column respond with different phase and lag.
    const angle=h===1?0:1.76*Math.sin(hz*.0027+.73*h)+.56*Math.cos(hz*.0083)+
      (lip-.5)*Math.sin(h*1.31)*1.37+.046*(h-1)*drive;
    harmonics[i]=w*Math.cos(angle);
    q.quadrature[i]=w*Math.sin(angle);
    sum+=w*w;
    const next=c*v-z;z=v;v=next;
  }
  return Math.sqrt(sum);
}
function read(buf,pos){
  const j=Math.floor(pos),f=pos-j;
  return mix(buf[j&1023],buf[(j+1)&1023],f);
}
// Stable bandpass with unity peak gain. Frequency in Hz.
function bandpass(hz,Q){
  const w=tau*hz/sr,k=Math.sin(w)/(2*Q),a=k/(1+k),b=2*Math.cos(w)/(1+k),c=(1-k)/(1+k);
  let p=0,q=0,y=0,z=0;
  return x=>{const out=a*(x-q)+b*y-c*z;q=p;p=x;z=y;y=out;return out};
}

function perform(run,I,bus,beatAt){
  const first=run[0],last=run.at(-1),{reed}=first,[L,R]=bus;
  const at=first.t,off=last.t+last.len,stop=off+last.release;
  const from=I.sec(at),finished=I.sec(stop),to=Math.min(finished,L.length);
  if(to<=from)return;
  const movements=fingers(run,I,to/sr),attack=Math.min(.69*first.len,first.attack);
  const player=I.noise(first.seed^0x6bcfe06a),turbulence=I.noise(first.seed^0x15273b);
  const sideNoise=I.noise(first.seed^0x13fa6041);
  let pulse=player()*tau,body=player()*tau,tremor=0,draft=0,aim=0,tension=0,lips=0;
  let k=0,m=0;
  const frame=()=>({partials:new Float64Array(reed?24:14),quadrature:new Float64Array(reed?24:14)});
  function control(q,frame){
    const t=frame/sr,age=t-at;
    while(k+1<run.length&&t>=run[k+1].t)k++;
    while(m+1<movements.length&&t>=movements[m+1].t)m++;
    const g=breath(run,k,t,beatAt?beatAt(t):0);
    const here=movements[m],future=movements[m+1],soon=future&&(future.t-t)<(t-here.t);
    const now=soon?future:here,prior=movements[soon?m:m-1];
    const dt=t-now.t,d=Math.abs(dt),key=(dt+now.travel*1.19)/(2*now.travel);
    const step=prior?s(key>0&&key<1?key+.046*now.shade*Math.sin(key*tau):key):1;
    const pitch=prior?mix(prior.pitch,now.pitch,step):now.pitch;
    const shade=prior?mix(prior.shade,now.shade,step):now.shade;
    const dip=now.lift*(1-s(d/(dt<0?.032:.044)));
    const pluck=now.impact*((1-s(Math.abs(dt+.005)/.003))+.43*(1-s(Math.abs(dt-.006)/.0034)));
    const strike=now.accent*s((dt+.002)/.006)*(1-s(dt/.047));
    const split=now.split*(1-s(d/.041));
    const begin=s((age/attack-.15)/.85),end=s((t-off)/last.release);
    const open=begin*(1-end)*(1-g.closed),onset=(1-s(age/(attack+.043)));
    const fog=s(age/Math.min(.014,.66*attack))*(1-end);
    // Five independently moving time scales. This state survives all key
    // changes and tongued repetitions until the player has time to breathe.
    tremor+=.137*(player()-tremor);
    draft+=.021*(player()-draft);
    aim+=.0065*(player()-aim);
    tension+=.0038*(player()-tension);
    lips+=.047*(player()-lips);
    body+=tau*hop/sr*(.54+2.7*tension);
    pulse+=tau*hop/sr*(g.rate+4.2*tension+.26*Math.sin(body)+.33*draft);
    const wave=g.vib*(Math.sin(pulse)+.13*Math.sin(2*pulse+.4))*(1+1.1*draft);
    const high=s((pitch-73)/15);
    const swing=prior?(now.pitch-prior.pitch)*(1-s(Math.abs(dt-.017)/.068))*step:0;
    const cents=g.cents+52*aim+42*tension+(reed?20:17)*wave+12*draft+
      (6+32*onset+34*dip)*tremor+shade*2.8-(reed?10:24)*onset-(reed?9:24)*end+
      (reed?-1:1)*5.2*(g.pressure-.62)-9*split-clamp(swing*1.09,-14,14);
    const f=I.hz(pitch+.01*cents);
    const lip=clamp(g.lip+.065*shade+.68*lips+.78*tension+.069*Math.sin(body)+.051*wave);
    const energy=clamp(g.pressure+.057*wave+.25*draft+.027*tremor);
    const drive=clamp(.66*energy+.43*g.bright+.08*strike+.08*wave+.33*lips-.24*end-.37*dip-.16*(1-begin));
    const norm=source(q,reed,f,pitch,drive,lip,g.bright,wave,onset+split);
    const volume=.137*g.pressure*(reed?1.04:1)*(1-.21*high)*(1+.135*wave+.48*draft+.048*tremor+.046*Math.sin(body+.4)+.12*strike);
    const leak=(.16+2.72*g.air**1.35)*(reed?.49:1)*(.85+.62*(1-energy)+.24*high);
    q.inc=tau*f/sr;
    q.gain=volume*open*(1-dip)/norm;
    q.air=volume*fog*leak*(.089+.32*onset*first.attackColor+.26*end+.13*split+.19*strike+.24*dip)*(.95+.88*lips);
    q.focus=drive;
    q.key=volume*pluck*1.97*s(age/.003);
    q.jet=volume*fog*(.089*split+.074*onset+.057*strike)*(reed?.49:1);
    q.reg=register(reed,pitch);
    q.roll=lip;
    q.flux=volume*open*(.047+.096*dip+.052*split+.092*onset);
    q.loss=(reed?.64:.49)+.24*energy-.14*end;
    q.left=Math.sqrt(1-g.pan);q.right=Math.sqrt(1+g.pan);
    q.axis=(reed?.54:1)*(.57+.24*Math.sin(body*.57)+tension);
  }
  const line=new Float64Array(1024),history=line.slice(),jet=line.slice();
  const low=bandpass(reed?1120:730,1.53),mouth=bandpass(reed?2070:1540,1.66);
  const edge=bandpass(reed?4100:3760,1.25),side=bandpass(2590,1.16);
  const pad=bandpass(reed?469:724,4),lever=bandpass(reed?2220:3140,7);
  let phase=player()*tau,ghost=player()*tau,cup=0,soft=0,rumble=0,air=0,sway=0,grain=0,returnAir=0,dc=0;
  let a=frame(),b=frame();
  control(a,from);
  for(let base=from;base<to;base+=hop){
    control(b,base+hop);
    const stopAt=Math.min(to,base+hop);
    for(let j=base;j<stopAt;j++){
      const u=(j-base)/hop,inc=mix(a.inc,b.inc,u),focus=mix(a.focus,b.focus,u);
      const gas=turbulence(),wide=sideNoise();
      grain+=.024*(gas-grain);
      phase+=inc;
      const theta=phase+grain*(reed?.047:.103);
      const sine=Math.sin(theta),cs=2*Math.cos(theta);
      let x=0,y=sine,p=1,q=cs*.5,pressure=0;
      for(let h=0;h<a.partials.length;h++){
        pressure+=y*mix(a.partials[h],b.partials[h],u)+q*mix(a.quadrature[h],b.quadrature[h],u);
        const next=cs*y-x;x=y;y=next;
        const right=cs*q-p;p=q;q=right;
      }
      pressure*=mix(a.gain,b.gain,u);
      const reg=mix(a.reg,b.reg,u);
      ghost+=inc*(reg>1?1/reg:reed?3.051:2.074)*(1+.074*grain);
      const skirt=mix(a.jet,b.jet,u)*Math.sin(ghost);
      // The jet alternately points into and over the instrument. Air at the
      // edge is noisy in both states. The noise inside also excites the bore.
      soft+=.49*(gas-soft);
      const throat=1.95*low(soft)+(1.48-.7*focus)*mouth(soft);
      const stream=throat+(.6+focus)*edge(soft);
      air+=.56*(stream-air);
      const wet=mix(a.air,b.air,u);
      const turbulenceIn=wet*air*(1+.44*sine+.33*grain);
      const impact=mix(a.key,b.key,u)*(gas+.46);
      const touch=.44*pad(impact)+.13*lever(impact);
      // An open tube returns after one period. The inverted return from
      // the clarinet reed reinforces odd partials at low frequencies.
      // Compensate the group delay of the smooth reflection at the bore end.
      const coeff=reed?.52:.43,period=(reed?.5:1)*tau/inc;
      const back=read(line,j-period+1/coeff-1);
      cup+=coeff*(back-cup);
      rumble+=.004*(cup-rumble);
      const reflected=(reed?-1:1)*(cup-.73*rumble),loss=mix(a.loss,b.loss,u);
      const returned=loss*reflected;
      // A delayed pressure disturbance at the lip shapes the flow back
      // into the tube. Near closure the soft limit is most pronounced.
      const roll=mix(a.roll,b.roll,u);
      const age=reed?7.1+3.5*roll:period*(.47+.09*(roll-.5)+.028*grain);
      const disturbance=read(jet,j-age);
      const force=(reed?-14:-21)*disturbance;
      const flow=Math.tanh(force+(reed?.08:.39)*(2*roll-1));
      returnAir+=(reed?.47:.34)*(flow-returnAir);
      const change=mix(a.flux,b.flux,u)*(returnAir*.81+2*(flow-returnAir));
      const drive=pressure+skirt+change;
      jet[j&1023]=pressure+returned*.65+1.8*turbulenceIn;
      line[j&1023]=returned+(.38-.29*loss)*drive+turbulenceIn+.54*touch+.97*change;
      const direct=(.96-.22*loss)*drive+.73*turbulenceIn+touch;
      const radiated=direct+.69*returned;
      dc+=.003*(radiated-dc);
      const center=radiated-dc;
      history[j&1023]=center;
      sway+=.44*(side(wide)-sway);
      const axis=mix(a.axis,b.axis,u);
      const shadow=axis*(.12*(center-history[(j-6)&1023])+.37*wet*sway+.46*touch);
      const tail=s((finished-1-j)/Math.min(480,last.release*sr));
      L[j]+=(center+shadow)*mix(a.left,b.left,u)*tail;
      R[j]+=(center-shadow)*mix(a.right,b.right,u)*tail;
    }
    const p=a;a=b;b=p;
  }
}

function inhale(previous,n,I,bus,beatAt){
  const gap=n.t-(previous.t+previous.len+previous.release);
  if(gap<.17||!n.inhale)return;
  const r=I.noise(n.seed^0x49f8c224);
  const len=Math.min(.85*gap,.319+.08*r()),t=n.t-len-.019;
  const air=bandpass(1080+200*r(),1.52),lip=bandpass(2440+260*r(),2.13);
  const [L,R]=bus,pan=value(n.pan,beatAt?beatAt(t):0);
  const l=Math.sqrt(1-pan),right=Math.sqrt(1+pan);
  const amp=.012*n.inhale*(.77+.21*r())*(.52+.57*n.v);
  let draft=0;
  for(let i=I.sec(t);i<Math.min(I.sec(t+len),L.length);i++){
    const u=(i/sr-t)/len,noise=r(),a=air(noise),b=lip(noise);
    draft+=.0011*(noise-draft);
    const level=amp*s(u/.33)*(1-s((u-.27)/.73))*(1+10*draft);
    L[i]+=l*level*(a+.56*b);R[i]+=right*level*(a+.67*b);
  }
}
function play(events,I,{duration,seed=731,params={},beatAt}={}){
  if(I.SR!==sr)throw Error('Wind expects 48 kHz');
  check(seed,-Infinity,Infinity,'wind seed');
  const runs=prepare(events,I,params,seed,beatAt),last=runs.at(-1)?.at(-1);
  duration??=last?last.t+last.len+last.release:0;
  const out=I.stereo(check(duration,0,Infinity,'wind duration'));
  let previous;
  for(const run of runs){
    if(run[0].t>=duration+.45)break;
    if(previous)inhale(previous,run[0],I,out,beatAt);
    if(run[0].t>=duration)break;
    perform(run,I,out,beatAt);
    previous=run.at(-1);
  }
  return out;
}
module.exports={play,check:(events,I,c)=>prepare(events,I,c.params,c.seed,c.beatAt)};

return module.exports})();
bundle[41]=(()=>{const module={exports:{}};
'use strict';
// Concert-pitch brass. One line per track, one air stream per player.
// No saved audio or spectral tables. Each bell is built at performance time.
const sr=48000,hop=48,tau=Math.PI*2;
const unit=x=>Math.min(1,Math.max(0,x));
const ease=x=>{x=unit(x);return x*x*(3-2*x)};
const mix=(a,b,t)=>a+(b-a)*t;
const bell=(x,center,width)=>1/(1+((x-center)/width)**2);
const voices={horn:[34,77],trombone:[29,72]};
const curves={
  brightness:[.5,0,1],vibrato:[.22,0,1],air:[.5,0,1],cents:[0,-100,100],
  expression:[0,-36,12],pan:[0,-1,1]
};
const controls={
  swell:[0,-1,1],to:[null,0,1],entry:[null,-150,150],fall:[null,-150,150],
  attack:[null,.002,1],release:[null,.005,1],glide:[null,0,.4]
};
function check(x,lo,hi,label){
  if(!Number.isFinite(x)||x<lo||x>hi)throw RangeError(label+' must be in '+lo+'…'+hi);
  return x;
}
// Score lanes use absolute beats. Keep the cursor per lane and allow it
// to rewind when the next player begins the same passage.
const at=(x,t)=>typeof x==='function'?x(t):x;
function lane(points,lo,hi,tag,beatAt){
  if(!points.length||typeof beatAt!=='function')throw Error(tag+' needs points and a beat clock');
  let prev=-Infinity;
  for(const p of points){
    if(!Array.isArray(p)||p.length!==2||!Number.isFinite(p[0])||p[0]<=prev)
      throw Error(tag+' needs increasing [beat, value] pairs');
    check(p[1],lo,hi,tag);
    prev=p[0];
  }
  let j=0;
  return t=>{
    const beat=beatAt(t);
    while(j&&beat<points[j][0])j--;
    while(j+1<points.length&&beat>=points[j+1][0])j++;
    const a=points[j],b=points[j+1];
    return b?mix(a[1],b[1],ease((beat-a[0])/(b[0]-a[0]))):a[1];
  };
}
function read(events,I,params,beatAt){
  const cache=new Map();
  const notes=[],cfg={...params,...events[0]};
  const voice=cfg.voice??'horn',players=cfg.players??1,width=cfg.width??.55;
  if(!Object.hasOwn(voices,voice))throw Error('Brass voice must be horn or trombone');
  if(!Number.isInteger(players)||players<1||players>6)throw Error('Brass players must be an integer from 1 to 6');
  check(width,0,1,'Brass width');
  for(const [i,event] of events.entries()){
    const e={...params,...event},tag='Brass '+voice+' note '+i+' ';
    if((e.players??1)!==players||(e.voice??'horn')!==voice||(e.width??.55)!==width)
      throw Error(tag+'needs the same voice, players and width throughout the track');
    const t=check(e.t,0,Infinity,tag+'time');
    const pitch=check(e.pitch,...voices[voice],tag+'pitch');
    const dur=check(e.dur??e.len,Number.EPSILON,Infinity,tag+'duration');
    const v=check(e.velocity??.7,0,1,tag+'velocity');
    const seed=check(e.seed??I.sec(t),-Infinity,Infinity,tag+'seed');
    const art=e.art??'auto';
    if(!['auto','legato','tenuto','marcato','staccato'].includes(art))throw Error(tag+'unknown articulation '+art);
    const q={t,dur,pitch,v,seed,art};
    for(const [key,[def,lo,hi]] of Object.entries(controls)){
      const x=e[key]??def;
      q[key]=x===null?null:check(x,lo,hi,tag+key);
    }
    for(const [key,[def,lo,hi]] of Object.entries(curves)){
      const x=e[key]??def;
      if(!Array.isArray(x))q[key]=check(x,lo,hi,tag+key);
      else{
        if(!cache.has(key))cache.set(key,new Map());
        const m=cache.get(key);
        if(!m.has(x))m.set(x,lane(x,lo,hi,tag+key,beatAt));
        q[key]=m.get(x);
      }
    }
    if(v)notes.push(q);
  }
  notes.sort((a,b)=>a.t-b.t);
  const line=[];
  for(const [i,n] of notes.entries()){
    const p=line.at(-1);
    if(!p){line.push(n);continue}
    if(I.sec(n.t)===I.sec(notes[i-1].t))throw Error('Brass is monophonic. Split simultaneous pitches across tracks.');
    const gap=n.t-p.t-p.dur;
    n.join=p.art!=='staccato'&&(n.art==='legato'?gap<=.0450001:
      n.art==='auto'&&n.pitch!==p.pitch&&gap<=.0150001);
    if(n.join||gap<0)p.dur=n.t-p.t;
    if(n.join&&p.pitch===n.pitch&&p.v===n.v&&!n.swell&&n.to===null&&
        [...Object.keys(curves),...Object.keys(controls)].every(key=>n[key]===p[key])){
      p.dur+=n.dur;
    }else line.push(n);
  }
  return {notes:line,players,width,bone:voice==='trombone'};
}
function seat(I,seed,{players,width,bone},i){
  const key=seed^Math.imul(i+1,0x4f181beb),r=I.noise(key);
  const pos=players===1?0:(2*i/(players-1)-1);
  const pan=.82*width*pos;
  return {key,bone,width,players,chair:i,left:Math.sqrt(1-pan),right:Math.sqrt(1+pan),
    tune:pos*4.6+r()*1.25,scale:1+.053*r(),speed:1+.16*r(),phase:r()*Math.PI,
    rate:5.12+.47*r(),color:.04*r(),size:players**(-.39)};
}
// Each player has a small, correlated delay within the section. Rescale
// short notes before laying out the transitions to keep their order intact.
function phrase(notes,player,I){
  const runs=[],part=[];
  let lag=0;
  for(const [k,n] of notes.entries()){
    const key=n.seed^player.key^0x33cd704e,r=I.noise(key);
    const q={...n,key};
    lag=mix(lag,.008+.008*r(),n.join?.58:1);
    q.t+=player.players>1?Math.min(lag,.21*n.dur):0;
    const low=ease((60-q.pitch)/19);
    q.accent=n.art==='marcato';
    q.short=n.art==='staccato';
    q.hard=q.accent||q.short;
    q.tone=r()*.028;
    q.tune=r()*2.5;
    q.velocity=1+.031*r();
    q.entry??=(n.join?(notes[k-1].pitch-n.pitch)*3.9:-32)+15*r();
    q.fall??=-15-12*r();
    const a=.039+.073*(1-q.v)+.021*low+.014*r();
    q.attack??=a*player.speed*(q.hard?.55:1);
    q.release??=(.079+.036*low+.027*r())*(q.hard?.55:1);
    q.glide??=(player.bone?.029:.019)*(1+.28*r())*(1+.26*low);
    q.lean=.075+.056*r();
    q.sag=.08+.061*r();
    q.flex=.5+.42*r();
    q.wake=.24+.085*r();
    part.push(q);
  }
  for(const [k,q] of part.entries()){
    const p=part[k-1],n=part[k+1];
    if(n)q.dur=n.join?n.t-q.t:Math.min(q.dur,n.t-q.t);
    if(q.short)q.dur=Math.min(q.dur*.55,.175);
    if(q.join){
      q.interval=q.pitch-p.pitch;
      q.before=Math.min(.55*q.glide,p.dur*.35);
      q.after=Math.min(.45*q.glide,q.dur*.35);
      q.link=Math.min(.065,.43*p.dur,.43*q.dur);
      q.dip=q.interval===0?0:.14+.22*ease(Math.abs(q.interval)/9);
    }else{
      if(p){
        const gap=q.t-p.t-p.dur;
        p.rest=gap;
        if(gap<.065){
          const lift=Math.min(.026,.18*p.dur);
          p.dur-=lift;
          p.release=Math.min(p.release,gap+lift+.006);
          q.attack*=.64;
        }else p.release=Math.min(p.release,gap+.006);
      }
      runs.push([]);
    }
    runs.at(-1).push(q);
  }
  return runs;
}

// Generate one family of periodic lip shapes per pitch and player. The
// pressure axis changes the body, the higher ringing band and finally the
// steep edge of an overblown note. The two bells open differently.
const N=512,layers=14;
function build(player,n,I){
  const f0=I.hz(n.pitch),bone=player.bone;
  const r=I.noise(player.key^Math.round(n.pitch*100)^0x274c2da2);
  const rows=new Float64Array((layers+1)*(N+1));
  const count=Math.min(144,Math.floor(12000/f0));
  const shape=[];
  for(let h=1;h<=count;h++){
    const f=f0*h/player.scale;
    const w=tau*h/N;
    const scatter=ease((204-f0)/147)*ease((f-490)/1590);
    const phase=1.02*Math.atan((f-370)/200)+.71*Math.atan((f-1720)/500)+
      .29*Math.sin(f*.0061+player.phase)+(.36+1.29*scatter)*r()+
      scatter*1.06*Math.cos(2.4+h*.78);
    const color=1+.13*r()+.105*Math.sin(f*.016+player.phase)+.065*Math.cos(f*.027);
    shape.push({h,f,phase,color,step:2*Math.cos(w),w});
  }
  for(let layer=0;layer<=layers;layer++){
    const p=layer/layers,open=ease((p-.1)/.88),edge=ease((p-.61)/.39);
    const blaze=ease((p-.77)/.23);
    const top=bone?445+403*open+172*edge:408+111*open+128*edge;
    const slope=bone?4.38-1.26*open:4.36-1.08*open;
    const offset=layer*(N+1);
    let energy=0;
    for(const {h,f,phase,color,step,w} of shape){
      const rate=f/(f+(bone?186:159));
      const bottom=rate**(1.63+.69*open);
      const body=bottom/(1+(f/top)**slope);
      const center=bone?2400:1850;
      const mouth=(bone?.027:.018)*open+(bone?.055:.059)*edge;
      const ring=mouth*bell(f,center,440+336*edge)*ease(f/1320);
      const steel=(bone?.038:.012)*edge+.061*blaze;
      const rasp=steel*ease(f/1120)/(1+(f/(3400+1400*blaze))**2.9);
      const register=ease((f0-256)/211);
      const octave=h===2?1+register*(.49+.52*open):h===3?1+.31*register:1;
      const root=1.57-.23*open+.43*ease((135-f0)/70);
      const mode=(h===1?root:octave)/(1+.042*(h-1)*(1-edge))*
        (1-.15*Math.sin(.89*h+.35+2*p));
      const a=(body+ring+rasp)*color*mode*(1-ease((f-9100)/2450));
      if(a<.000006)continue;
      const phi=phase*(1-.32*edge)+.72*p*Math.sin(.57*h);
      let x=Math.sin(phi-w),y=Math.sin(phi);
      for(let j=offset;j<offset+N;j++){
        rows[j]+=a*y;
        const z=step*y-x;x=y;y=z;
      }
      energy+=a*a;
    }
    const gain=1/Math.sqrt(energy);
    for(let j=offset;j<offset+N;j++)rows[j]*=gain;
    rows[offset+N]=rows[offset];
  }
  return rows;
}
function sample(rows,phase,pressure){
  const a=phase|0,b=pressure|0,k=a+b*(N+1),j=k+N+1;
  const f=phase-a,x=mix(rows[k],rows[k+1],f);
  return mix(x,mix(rows[j],rows[j+1],f),pressure-b);
}

// Map written lengths to the player's breath. Interpolate air pressure
// over a longer interval than the lip change between the two resonances.
function gesture(q,age){
  const t=q.t+age;
  const u=unit(age/q.dur);
  const arch=Math.sin(Math.PI*u);
  const entry=1-ease(age/Math.min(.122,.46*q.dur));
  const settle=ease((age-.11)/.32);
  const dynamic=mix(q.v,q.to??q.v,ease(u))+q.swell*arch;
  const long=ease((q.dur-.17)/.54);
  const wake=ease(age/q.wake);
  const v=dynamic*q.velocity*(1+long*(q.lean*arch-q.sag*u-.098*(1-wake)));
  const color=at(q.brightness,t)+q.tone;
  const settlePitch=long*(4+8*q.flex)*Math.sin(age*17)*Math.exp(-age*4);
  const pitch=q.pitch+.01*(at(q.cents,t)+q.tune+q.entry*entry+settlePitch);
  return {v:v*10**(at(q.expression,t)/24.4),pitch,color,
    vib:at(q.vibrato,t)*settle,air:at(q.air,t),flex:q.flex};
}
function movement(run,k,t){
  const q=run[k],p=run[k-1],n=run[k+1];
  const v=gesture(q,t-q.t);
  v.index=k;v.turn=0;v.dip=0;
  const prev=p&&t-q.t<Math.max(q.link,q.after);
  const left=prev?p:q,right=prev?q:n;
  if(!right)return v;
  const dt=t-right.t;
  if(dt< -Math.max(right.link,right.before))return v;
  const a=prev?gesture(p,t-p.t):v,b=prev?v:gesture(n,dt);
  const u=ease(.5+.5*dt/right.link);
  const x=right.glide?ease((dt+right.before)/(right.before+right.after)):Number(dt>=0);
  v.v=mix(a.v,b.v,u);v.color=mix(a.color,b.color,u);
  v.air=mix(a.air,b.air,u);v.vib=mix(a.vib,b.vib,u);v.flex=mix(a.flex,b.flex,u);
  v.turn=1-ease(Math.abs(dt)/Math.min(.021,right.link));
  v.dip=right.dip*v.turn;
  // On a wide glide, retire the low note's high harmonics before
  // running that shape at more than a fifth above its nominal rate.
  const span=Math.max(1,Math.abs(right.interval)/7);
  const handoff=right.interval>=0?unit(x*span):1-unit((1-x)*span);
  v.index=k-(prev?1:0)+handoff;
  v.pitch=mix(a.pitch,b.pitch,x)+.08*Math.sign(right.interval)*(1-x)*v.turn;
  return v;
}
// A tongued start disturbs nearby bore modes before the lips settle.
// Slurred register changes catch these modes less strongly. Damped sinusoids
// give an initially ragged pitch that clears into a stable, harmonic tone.
function onset(q,player,I,out){
  if(q.join&&!q.interval)return;
  const r=I.noise(q.key^0x390b0221);
  const f=I.hz(q.pitch),slot=Math.max(1,Math.round(f/(player.bone?52:42)));
  const fundamental=f/slot;
  const level=.164*unit(q.v*10**(at(q.expression,q.t)/24.4))**1.17*(q.join?.55*q.dip/.25:q.hard?1.11:1);
  const t0=I.sec(q.t),span=Math.min(q.dur*.9,q.join?.082:q.attack+.066);
  const end=Math.min(out.length,t0+I.sec(span));
  const rise=Math.min(span*.32,q.join?.007:.013);
  const decay=span*(q.join?.26:.31);
  for(let j=0;j<7;j++){
    const h=j===0?Math.max(1,slot-1):j===1?slot+1:j===2?slot*2+1:
      Math.max(1,Math.round((355+180*r())/fundamental));
    const hz=fundamental*(h+.12*r());
    const w=tau*hz/sr,step=2*Math.cos(w),ph=r()*Math.PI;
    const amp=level*(j<2?.197:.123)*(.92+.19*r());
    let y=Math.sin(ph),x=Math.sin(ph-w),env=amp;
    const fall=Math.exp(-1/(sr*decay*(.88+.21*r())));
    for(let i=t0;i<end;i++){
      out[i]+=env*y*ease((i-t0)/(sr*rise))*ease((t0+span*sr-1-i)/(sr*.017));
      const z=step*y-x;x=y;y=z;
      env*=fall;
    }
  }
}
// A quick intake through the mouth in written spaces. The last note in the
// track gets a clean release. A long unison can renew air one chair at a time.
function intake(I,out,at,span,level,seed){
  if(span<=.11||!level)return;
  const noise=I.noise(seed^0x64489726);
  let a=0,b=0,c=0,d=0;
  const start=I.sec(at),length=I.sec(span),stop=Math.min(out.length,start+length);
  for(let i=start;i<stop;i++){
    const t=(i-start)/length;
    const u=ease(t/.33)*ease((1-t)/.61);
    a+=.35*(noise()-a);b+=.11*(a-b);
    c+=(.25-.08*t)*(a-b-c);d+=.27*(c-d);
    out[i]+=level*u*(d+.076*(a-b));
  }
}
function perform(run,player,I,out,tables){
  const first=run[0],last=run.at(-1);
  const from=I.sec(first.t),finish=last.t+last.dur;
  const stop=Math.min(out.length,I.sec(finish+last.release));
  if(stop<=from)return;
  for(const q of run)if(q.t<stop/sr)onset(q,player,I,out);
  if(last.rest>.31){
    const start=finish+last.release+.025;
    intake(I,out,start,Math.min(.38,last.rest-last.release-.07),at(last.air,finish)*.02,last.key);
  }
  const span=finish-first.t;
  const breaths=[];
  if(player.players>2&&span>5.7){
    const limit=Math.min(stop/sr,finish-.7);
    for(let t=first.t+4.91+player.chair*7.1/player.players;t<limit;t+=7.1){
      breaths.push(t);
      intake(I,out,t+.112,.187,at(first.air,t)*.016,first.key^I.sec(t));
    }
  }
  const shape=run.map(q=>{
    if(q.t>stop/sr+.5)return null;
    if(!tables.has(q.pitch))tables.set(q.pitch,build(player,q,I));
    return tables.get(q.pitch);
  });
  const noise=I.noise(first.key^0x167ba35d),move=I.noise(first.key^0x1952cd16);
  const attack=Math.min(.72*(finish-first.t),first.attack);
  const hard=first.accent?1:first.short?.7:.18;
  let k=0,wander=0,pressure=0,jitter=0,turn=0,rate=move()*Math.PI;
  let phi=move()*Math.PI,phase=N*(.5+.5*move());
  function frame(s){
    const t=s/sr,age=t-first.t;
    while(k+1<run.length&&t>=run[k+1].t)k++;
    const g=movement(run,k,t);
    let refill=1;
    if(breaths.length){
      const d=t-breaths[0];
      if(d>=.427)breaths.shift();
      else if(d>=0)refill=1-ease(d/.14)*ease((.427-d)/.155);
    }
    const strike=ease(age/attack)*refill;
    const puff=ease(age/.008)*(1-ease(age/(attack+.052)));
    const stop=ease((t-finish)/last.release);
    const release=ease((t-finish+Math.min(.077,.27*last.dur))/(last.release+.077));
    const easeOff=(1-stop)*(1-.27*release);
    const bite=hard*Math.exp(-age/.1);
    wander+=.012*(move()-wander);
    pressure+=.009*(move()-pressure);
    jitter+=.112*(move()-jitter);
    turn+=.03*(move()-turn);
    phi+=tau*hop/sr*(.64+turn);
    rate+=tau*hop/sr*(player.rate+.34*Math.sin(phi)+wander*2.2);
    const vib=g.vib*(1-.71*release)*Math.sin(rate+.12*Math.sin(2*rate));
    const cents=player.tune+vib*23+43*wander+18*turn+22*pressure+
      jitter*(5+21*puff+29*g.dip)+last.fall*release;
    const f=I.hz(g.pitch+.01*cents);
    const dynamic=unit(g.v*(1+.17*bite+.047*vib+.23*pressure));
    const amp=.15*dynamic**1.22*(1+.043*Math.sin(phi)+.21*turn+.061*jitter);
    const shade=dynamic+.4*(g.color-.5)+player.color+.106*bite
      +.067*vib+.23*pressure+.19*turn+.068*jitter-.35*release-.59*g.dip;
    const top=shade>.81?.81+.19*Math.tanh((shade-.81)/.19):Math.max(0,shade);
    const drive=top*(.36+.64*ease((age-.008)/Math.max(.021,attack+.034)))*refill;
    const aperture=.34+.88*g.flex+.18*Math.sin(phi)+1.32*wander+.42*pressure+.13*vib;
    const opening=unit(.21+.48*drive+.29*Math.sin(aperture*3.24));
    const partial=(player.bone?.38:.28)+.11*opening;
    const noise=amp*g.air*(.134+.62*puff+.61*g.dip+.26*release);
    return {
      step:f*N/sr,index:g.index,period:sr/f,level:amp*strike*easeOff*(1-g.dip),partial,opening,
      pressure:drive*(layers-.00001),rough:.00062+.00133*drive+.0088*puff+.008*g.dip,
      breath:noise*easeOff*ease(age/.008)*refill,tap:amp*(1.05+hard)*puff
    };
  }
  let a=frame(from),grain=0,fizz=0,low=0,body=0,pulse=0,dust=0,lip=0,loss=0;
  const tube=new Float64Array(2048);
  for(let base=from;base<stop;base+=hop){
    const b=frame(base+hop);
    const hi=Math.min(stop,base+hop);
    for(let i=base;i<hi;i++){
      const u=(i-base)/hop,r=noise();
      const period=mix(a.period,b.period,u);
      // A lossy air column picks out moving modes of the turbulence.
      const pos=i+2048-period+2.15,j=Math.floor(pos);
      const returnAir=mix(tube[j&2047],tube[(j+1)&2047],pos-j);
      grain+=.31*(returnAir-grain);
      fizz+=.43*(r-fizz);low+=.054*(fizz-low);
      body+=.16*(fizz-body);pulse+=.043*(body-pulse);
      tube[i&2047]=.83*grain+body-.8*low;
      dust+=.015*(r-dust);
      phase+=mix(a.step,b.step,u)*(1+mix(a.rough,b.rough,u)*dust*16);
      if(phase>=N)phase-=N;
      const posn=mix(a.index,b.index,u),letter=posn|0;
      const p=mix(a.pressure,b.pressure,u);
      let tone=sample(shape[letter],phase,p);
      if(posn>letter)tone=mix(tone,sample(shape[letter+1],phase,p),posn-letter);
      const level=mix(a.level,b.level,u),hiss=mix(a.breath,b.breath,u);
      const air=hiss*(.51*(fizz-low)+.97*grain+body-pulse);
      const tongue=mix(a.tap,b.tap,u)*(.53*pulse+.15*grain);
      // Slow embouchure changes move the balance between the direct pulse
      // and its rounded edge independently of the written dynamic.
      const opening=mix(a.opening,b.opening,u);
      lip+=mix(a.partial,b.partial,u)*(tone-lip);
      loss+=(.103+.077*opening)*(lip-loss);
      const bodyTone=lip+(.37+.53*opening)*(tone-lip)+(.15-.36*opening)*(loss-lip);
      out[i]+=bodyTone*level+air+tongue;
    }
    a=b;
  }
}

// A short, directional return close to the bell. Leave the long tail to
// the studio room so that the whole orchestra shares one acoustic space.
function project(x,player,I,[L,R],start,stop,reference){
  const r=I.noise(player.key^0x5327de8f);
  const a=Math.round(241+37*r()),b=Math.round(439+51*r());
  const c=Math.round(632+61*r()),d=Math.round(887+91*r());
  const send=player.bone?.64:1, port=new Float64Array(1024);
  let lp=0,bp=0;
  const allpass=(n,g)=>{
    const buf=new Float64Array(n);
    let j=0;
    return x=>{
      const v=buf[j]-g*x;
      buf[j]=x+g*v;
      if(++j===n)j=0;
      return v;
    };
  };
  const l1=allpass(Math.round(173+41*r()),.65),l2=allpass(Math.round(383+35*r()),.68);
  const r1=allpass(Math.round(263+39*r()),.68),r2=allpass(Math.round(471+36*r()),.65);
  for(let i=start;i<stop;i++){
    const A=port[(i-a)&1023],B=port[(i-b)&1023];
    const C=port[(i-c)&1023],D=port[(i-d)&1023];
    lp+=.39*(x[i]-lp);bp+=.023*(lp-bp);
    port[i&1023]=lp-.19*bp+.081*(A-B+C-D);
    const left=l2(l1(.91*A-.48*C)),right=r2(r1(.79*B+.56*D));
    const m=.91*x[i]+send*(.112*left+.112*right+.041*B-.039*C);
    const s=player.width*send*(.449*left-.449*right-.12*C-.12*D);
    const gain=player.size*ease((stop-1-i)/192);
    const l=(m+s)*player.left*gain,r=(m-s)*player.right*gain;
    L[i]+=l;R[i]+=r;
    if(reference)reference[(i/hop)|0]+=l*l+r*r;
  }
}
// When pitches converge the sum can alternately disappear and boom.
// Ease only that interference, following the independent players' energy
// so the written dynamics still come through. No look-ahead or peak matching.
function balance([L,R],reference){
  let together=0,apart=0,gain=1;
  for(let j=0,i=0;i<L.length;j++){
    const end=Math.min(L.length,i+hop);
    const ratio=(apart+.000001)/(together+.000001);
    const target=Math.min(1.34,Math.max(.8,ratio**.172));
    const step=.06*(target-gain)/hop;
    let sum=0;
    for(;i<end;i++){
      sum+=L[i]*L[i]+R[i]*R[i];
      L[i]*=gain;R[i]*=gain;gain+=step;
    }
    together+=.041*(sum-together);
    apart+=.041*(reference[j]-apart);
  }
}
function pan([L,R],notes){
  if(!notes.some(n=>n.pan!==0))return;
  let k=0,a=at(notes[0].pan,0);
  for(let base=0;base<L.length;base+=hop){
    const t=(base+hop)/sr,end=Math.min(base+hop,L.length);
    while(k+1<notes.length&&t>=notes[k+1].t)k++;
    const q=notes[k],p=notes[k-1];
    const b=p?mix(at(p.pan,t),at(q.pan,t),ease((t-q.t)/Math.min(q.dur,.017))):at(q.pan,t);
    for(let i=base;i<end;i++){
      const v=mix(a,b,(i-base)/hop);
      L[i]*=Math.sqrt(1-v);R[i]*=Math.sqrt(1+v);
    }
    a=b;
  }
}
function play(events,I,{duration,seed=731,params={},beatAt}={}){
  if(I.SR!==sr)throw RangeError('Brass expects 48 kHz');
  check(seed,-Infinity,Infinity,'Brass seed');
  const cfg=read(events,I,params,beatAt),last=cfg.notes.at(-1);
  duration??=last?last.t+last.dur+(last.release??.2)+.25:0;
  const bus=I.stereo(check(duration,0,Infinity,'Brass duration'));
  if(!last||!duration)return bus;
  const mono=new Float64Array(bus[0].length);
  const reference=cfg.players>1?new Float64Array(Math.ceil(mono.length/hop)):null;
  for(let i=0;i<cfg.players;i++){
    const player=seat(I,seed,cfg,i),runs=phrase(cfg.notes,player,I),tables=new Map();
    if(i)mono.fill(0);
    let start=0;
    for(const [j,run] of runs.entries()){
      if(run[0].t>=duration)break;
      perform(run,player,I,mono,tables);
      const q=run.at(-1),end=q.t+q.dur+q.release+(q.rest>.31?.6:.21);
      if(runs[j+1]&&runs[j+1][0].t<Math.min(end,duration))continue;
      const first=I.sec(runs[start][0].t),stop=Math.min(mono.length,I.sec(end));
      project(mono,player,I,bus,first,stop,reference);
      start=j+1;
    }
  }
  if(reference)balance(bus,reference);
  pan(bus,cfg.notes);
  return bus;
}
module.exports={play,check:(events,I,c)=>read(events,I,c.params,c.beatAt)};

return module.exports})();
bundle[42]=(()=>{const module={exports:{}};
'use strict';
// Kettledrum. Coherent modal motion continues across soft alternating strokes.
// The tuned skin and the lower thud have different decay and tension response.
const TAU=2*Math.PI;
const ratios=[1,1.5,1.99,2.48,2.94,3.48,3.91,4.62,5.39,6.09,7.35,8.86,.708,1.139,2.172,3.156];
const strength=[.81,.65,.39,.22,.123,.109,.052,.08,.061,.035,.027,.018,.47,.27,.22,.113];
const decay=[1.91,1.48,1.05,.84,.84,.72,.52,.41,.36,.29,.24,.17,.22,.19,.12,.11];
function check(v,a,b,k){
 if(!Number.isFinite(v)||v<a||v>b)throw Error('timpani '+k+' should be '+a+'…'+b);
 return v;
}
function controls(e){
 return {pitch:check(e.pitch,34,59,'pitch'),rate:check(e.roll??0,0,22,'roll rate'),size:check(e.ring??1,.25,2,'ring'),
   hard:check(e.mallet??.47,0,1,'mallet'),goal:check(e.to??e.velocity,0,1,'end velocity'),mute:check(e.mute??.16,0,1,'mute')};
}
function strikeLine(e,I,bus){
 const {t,dur,velocity:v,seed}=e;
 const {pitch,rate,size,hard,goal,mute}=controls(e),f=I.hz(pitch);
 const r=I.noise(seed),r0=I.noise(Math.round(pitch*1000)),sr=I.SR;
 const line=[];
 for(let a=0,i=0;a<dur;i++){
   const u=a/dur,g=(v+(goal-v)*u)*(1+.034*r()+(i%2?.018:-.018));
   const from=I.sec(t+a);
   if(from>=bus[0].length)break;
   line.push({from,g,accent:1+.046*r(),side:(i%2?-1:1)*.086+.021*r()});
   if(!rate)break;
   a+=(1+.083*r())/(rate*(.87+.21*u));
 }
 if(!line.length)return;
 const damping=I.sec(t+dur),N=Math.min(bus[0].length,damping+I.sec(.057+Math.max(0,.7-mute)*.93*size));
 const shake=rate?Math.min(1,3.1/Math.sqrt(rate)):1;
 // A mallet is in contact briefly. A lowpass on the stochastic attack responds to force.
 for(const p of line){
   let z=0,q=0;const alpha=.043+.129*hard+.143*p.g;
   const end=Math.min(N,p.from+I.sec(.12));
   for(let j=p.from;j<end;j++){
     const t=(j-p.from)/sr;
     z+=alpha*(r()-z);q+=.043*(z-q);
     const g=.32*p.g*shake*I.rise(t,0,.0026)*Math.exp(-t*93);
     const h=g*((z-q)*1.46+q*.67);
     bus[0][j]+=h*(1+p.side);bus[1][j]+=h*(1-p.side);
   }
 }
 for(let k=0;k<ratios.length;k++){
   const freq=TAU*f*ratios[k]*(1+(k<5?.003:.021)*r0())/sr;
   const d=decay[k]*size*(1+.082*r0()),gain=.094*strength[k]*shake;
   const dampingSpan=sr*(.011+(1-mute)*.33);
   let j=0,phase=r0()*.51,level=0,bend=0,str=0,start=line[0].from;
   const dg=Math.exp(-6.907755/(sr*d)),cut=Math.exp(-6.907755/dampingSpan);
   for(let i=start;i<N;i++){
     if(j<line.length&&line[j].from===i){
       const hit=line[j++],amount=gain*hit.g*hit.accent*(k>1&&k<12?.21+.86*hit.g+.28*hard:1);
       // A second stroke excites a mode at its current phase.
       const x=Math.cos(phase)*level+amount,y=Math.sin(phase)*level;
       phase=Math.atan2(y,x);level=Math.hypot(x,y);bend+=.024*hit.g;str=hit.side;
     }
     phase+=freq*(1+bend);bend*=.99927;
     const m=Math.sin(phase)*level*I.rise((i-start)/sr,0,.0044-.0024*hard);
     bus[0][i]+=m*(1+str*.41);bus[1][i]+=m*(1-str*.41);
     level*=i>damping?dg*cut:dg;
   }
 }
}
function play(events,I,{duration}){
 const bus=I.stereo(duration);
 for(const e of events)if(e.t<duration)strikeLine(e,I,bus);
 return bus;
}
module.exports={play,check:events=>events.forEach(controls)};

return module.exports})();
bundle[43]=(()=>{const module={exports:{}};
// Concert tenor. Fingering moves the bore resonance, the tongue interrupts
// the stream, and the player's jaw changes pitch and the shape of each pulse.
'use strict';
const SR=48000,tau=Math.PI*2,hop=48,N=57;
const clip=(x,l=0,h=1)=>Math.max(l,Math.min(x,h));
const mix=(a,b,x)=>a+(b-a)*x;
const smooth=x=>{x=clip(x);return x*x*(3-2*x)};
const band=(f,c,w)=>1/(1+((f-c)/w)**2);
const knobs={
  edge:[.49,0,1],subtone:[null,0,1],breath:[.46,0,1],growl:[0,0,1],keys:[.46,0,1],
  vibrato:[.57,0,1],vibratoDelay:[null,0,4],attack:[null,.003,.6],release:[null,.008,.5],
  slide:[null,0,.36],entry:[null,-300,300],fall:[null,-600,250],
  swell:[0,-24,12],ending:[0,-36,12],pan:[0,-1,1]
};
function plan(events,I,seed,params){
  const notes=[];
  for(const [i,ev] of events.entries()){
    const e={...params,...ev},label='tenor note '+i+(ev.beat==null?'':' at beat '+ev.beat);
    const {t,pitch,velocity:v=.7,stroke='auto',seed:key=I.sec(t)}=e,len=e.dur??e.len;
    if(![t,pitch,len,v,key].every(Number.isFinite)||t<0||pitch<44||pitch>76||len<=0||v<0||v>1)
      throw RangeError(label+' needs t ≥ 0, pitch 44–76, positive length, velocity 0–1 and numeric seed');
    if(!v)continue;
    if(!['auto','tongue','slur','air','ghost'].includes(stroke))
      throw RangeError(label+' stroke must be auto, tongue, slur, air or ghost');
    const n={t,pitch,v,stroke,len,key};
    for(const [k,[d,l,h]] of Object.entries(knobs)){
      const x=e[k]??d;
      if(x!==null&&(!Number.isFinite(x)||x<l||x>h))throw RangeError(label+' '+k+' outside '+l+'…'+h);
      n[k]=x;
    }
    const r=I.noise(key^seed^0x32e517c),low=smooth((61-pitch)/16);
    const ghost=stroke==='ghost',air=stroke==='air';
    if(ghost)n.v*=.44;
    n.subtone??=clip(.09+.28*low+.41*air+.56*ghost+.49*(.59-v));
    const delay=.168+.059*r(),attack=(.046+.034*low+.021*r()-.028*v)*(air?2.7:1);
    const release=.066+.045*n.subtone+.016*r();
    n.attack??=Math.max(.011,attack);
    n.release??=release;
    n.vibratoDelay??=delay;
    n.sag=-6-16*n.subtone+21*r();
    n.tune=3.8*r()+2.2*Math.sin(pitch*1.71);
    const touch=.71+.22*r();
    n.tongue=air?.24:ghost?.14:stroke==='tongue'?.96:touch;
    n.rate=5.08+.39*r();n.lip=.51+.12*r();n.hue=.06*r();
    notes.push(n);
  }
  notes.sort((a,b)=>a.t-b.t);
  const runs=[];
  for(const [i,n] of notes.entries()){
    const p=notes[i-1],next=notes[i+1];
    if(p&&I.sec(n.t)===I.sec(p.t))throw RangeError('tenor is monophonic. Split simultaneous notes across tracks');
    if(next)n.len=Math.min(n.len,next.t-n.t);
    const connected=p&&n.t-p.t-p.len<=.01400001;
    const slur=connected&&(n.stroke==='slur'||(['auto','ghost'].includes(n.stroke)&&n.pitch!==p.pitch));
    if(slur){
      const interval=n.pitch-p.pitch;
      p.len=n.t-p.t;
      const slide=n.slide??(.012+.006*smooth(Math.abs(interval)/6));
      n.before=Math.min(.39*p.len,.59*slide);
      n.after=Math.min(.39*n.len,.41*slide);
      n.dip=(interval!==0?.125+.23*smooth(Math.abs(interval)/7):0)+(n.stroke==='ghost'?.16:0);
      n.entry??=clip(interval*2.1,-12,13);
    }else{
      runs.push([]);
      if(connected&&n.stroke!=='air')n.attack=Math.min(n.attack,.025);
      // A fresh tongue closes the previous stream just before the new
      // beat. Keep a very short residual vibration at the next onset.
      if(p){
        if(connected)p.len=Math.min(p.len,n.t-p.t-Math.min(.012,.28*p.len));
        p.release=Math.min(p.release,Math.max(.008,n.t-p.t-p.len+.003));
      }
      n.entry??=n.sag;
    }
    runs.at(-1).push(n);
  }
  return runs;
}
// Use one pressure contour across a run. The notes' attack and exit bends
// live in cents, with a longer approach when a note begins far from pitch.
function shape(e,t){
  const a=clip(t-e.t,0,e.len),u=a/e.len;
  const inTime=Math.min(e.len*.6,.063+.00095*Math.abs(e.entry));
  const outTime=Math.min(e.len*.52,.084+.00052*Math.abs(e.fall??0));
  const pitch=e.pitch+.01*(e.tune+e.entry*(1-smooth(a/inTime))+
    (e.fall??0)*smooth(1-(e.len-a)/outTime));
  const db=e.swell*Math.sin(Math.PI*u)+e.ending*smooth(u);
  const v=e.v*10**(db/20);
  return {pitch,v:v<.91?v:.91+.25*(1-Math.exp(-4*(v-.91))),
    depth:e.vibrato*smooth((a-e.vibratoDelay)/.19),rate:e.rate,
    edge:e.edge+e.hue,breath:e.breath,sub:e.subtone,lip:e.lip,
    growl:e.growl,keys:e.keys,pan:e.pan,dip:0,tap:0};
}
function finger(run,i,t){
  const n=run[i],a=t-n.t;
  const r=a<n.len/2?i:i+1,p=run[r-1],q=run[r];
  if(!q||!p)return shape(n,t);
  const dt=t-q.t,w=Math.min(.053,.38*p.len,.38*q.len);
  if(dt< -Math.max(w,q.before)||dt>Math.max(w,q.after))return shape(n,t);
  const x=shape(p,t),y=shape(q,t),b=smooth((dt+w)/(2*w));
  for(const k of ['v','rate','depth','edge','breath','sub','lip','growl','keys','pan'])x[k]=mix(x[k],y[k],b);
  x.pitch=mix(x.pitch,y.pitch,q.before+q.after?smooth((dt+q.before)/(q.before+q.after)):Number(dt>=0));
  x.dip=q.dip*(1-smooth(Math.abs(dt)/Math.min(w,.019)));
  x.tap=q.dip*4*(1-smooth(Math.abs(dt+.004)/.013));
  return x;
}
// The valve's two unequal edges interfere. Their changing separation moves
// dips through the upper partials. Fixed bell colour and a shifting mouth
// resonance sit behind this. All coefficients are procedural.
function pulse(s,f,drive,sub,lip,wet,spark,leak,drift){
  const high=smooth((f-210)/286),low=smooth((221-f)/122);
  const knee=628+232*drive-103*sub+45*lip;
  const slope=3.22-1.13*drive+.23*sub+.23*high;
  const gap=.142+.094*(1-drive)+.051*lip+.025*wet;
  const center=910+542*lip+158*drive;
  const reed=2550+512*lip+445*drive;
  let sum=0;
  for(let h=1;h<=N;h++){
    const x=h*f;
    if(x>=11900){s.n=h-1;break}
    s.n=h;
    const k=x/knee,body=Math.sqrt(k/(1+k**(1+2*slope)));
    const valve=Math.sin(tau*(gap*h+.14*wet));
    const hollow=1-.52*band(x,1087+174*lip,152+44*leak);
    const peak=.92+(.4+1.27*drive)*band(x,center,251)+(1.59+6.78*drive)*band(x,reed,682);
    const holes=1+.16*Math.cos(.0094*x+2.1*Math.sin(.038*f))+.13*Math.sin(.0141*x+drift+.27*h);
    const warm=(1-high)*sub;
    const core=h===1?2.37-.31*low-.52*high+1.19*warm:h===2?1.53-.49*high:h===3?1.13:.95;
    const notch=h<=2?1:h===3?.89+.19*valve:.84+.38*valve;
    const reedNoise=.034*(.48+drive**3*1.97)*(1-sub*.78)*band(x,3420,1650);
    const edge=h===1?1:(.74+.39*drive)*(1-.49*sub)*(1+.06*spark);
    const a=core*holes*edge*((body*hollow*peak+reedNoise)*notch)*
      (1-smooth((x-7900)/4000))*(1+leak*.12*Math.sin(h*2.2+drift));
    // Move the phase of the partials as the pressure rises. A common
    // fundamental oscillator keeps the pulse continuous during a slide.
    const phase=1.03*Math.sin(x*.0039+.51*lip)+.39*Math.cos(.61*h+valve)+
      .58*valve+.47*Math.sin(h*2.18+drift)+.064*h*wet;
    s.re[h]=a*Math.cos(phase);s.im[h]=a*Math.sin(phase);
    sum+=a*a;
  }
  return 1/Math.sqrt(.56+sum*.72);
}
function frame(){return {re:new Float64Array(N+1),im:new Float64Array(N+1)}}
function sound(run,I,seed,[L,R]){
  const first=run[0],last=run.at(-1),at=first.t,off=last.t+last.len;
  const start=I.sec(at),stop=Math.min(L.length,I.sec(off+last.release));
  if(stop<=start)return;
  const attack=Math.min(first.attack,.63*(off-at));
  const hand=I.noise(seed^first.key^0x2c04c17),wind=I.noise(seed^first.key^0x67c4a82);
  let i=0,lfo=Math.PI*hand(),breath=0,lift=0,jaw=0,ripple=0,quiver=0,grain=0;
  const handPhase=hand()*Math.PI,throat=94+7*hand();
  function update(s,j){
    const t=j/SR,age=Math.max(0,t-at),left=off-t;
    while(i+1<run.length&&t>=run[i+1].t)i++;
    const g=finger(run,i,t);
    const bite=1-smooth(age/(attack+.058));
    const startTone=bite*first.tongue+g.dip*1.21;
    const relax=smooth((age-attack*.81)/.168)*(1-.82*smooth((g.pitch-58)/8));
    const closing=smooth(-left/last.release),strike=smooth(age/attack);
    const lose=smooth(1-left/Math.min(.082,(off-at)*.26));
    const gate=strike*(1-closing)*(1-g.dip);
    const press=1+.106*bite-.105*lose-.34*closing;
    // A slow lean of the breath, quick movement of the jaw and small
    // cycle-level reed fluctuations follow different clocks.
    breath+=.012*(hand()-breath);lift+=.006*(hand()-lift);
    jaw+=.042*(hand()-jaw);ripple+=.29*(hand()-ripple);grain+=.16*(hand()-grain);
    lfo+=tau*hop/SR*(g.rate+3.2*lift+.21*Math.sin(4.7*age+handPhase));
    const vib=g.depth*(Math.sin(lfo+.18*Math.sin(lfo*2))-.12)*(1+1.05*breath);
    quiver+=tau*hop/SR*(throat+17*lift+10*jaw+3.6*Math.sin(8.12*age));
    const growl=g.growl*(Math.sin(quiver)+.45*Math.sin(quiver*2.01));
    const cents=42*vib+74*lift+32*jaw+(5+18*bite+19*g.dip+11*closing)*ripple+
      38*growl-(last.fall==null?9*lose+23*closing:4*closing);
    const f=I.hz(g.pitch+.01*cents);
    const force=press*(1+.81*breath+.33*lift+.063*vib+.083*grain+.22*growl);
    const air=g.v*force,wet=jaw+.14*growl+.33*grain+.24*vib;
    const sub=clip(g.sub+.16*relax+.16*lose+.23*closing-.19*startTone);
    const drive=clip(.56*air+.68*g.edge-.11-.24*sub-.21*g.dip-.15*closing+
      .24*startTone+.066*vib+.19*jaw+.1*growl-.08*relax);
    const lip=g.lip+.66*lift+.28*jaw+.07*vib+.046*Math.sin(age*8.5+handPhase)+.22*startTone-.16*relax;
    const phaseShift=.41*Math.sin(age*6.7+handPhase)+2.3*breath+.63*growl;
    const norm=pulse(s,f,drive,sub,lip,wet,bite,g.dip+grain,phaseShift);
    s.amp=.136*gate*air*norm*(1-.26*sub);
    s.inc=tau*f/SR;
    // Rapid air onset, then a rush as the reed stops. Noise runs through
    // the same pitched loop with unequal losses at high and low frequencies.
    const flow=smooth(age/Math.min(.009,attack*.56))*(1-closing);
    s.air=.125*g.breath*flow*g.v*(.41+1.13*sub+1.84*bite+.46*lose+1.32*closing+2.67*g.dip);
    s.thwack=.093*flow*first.tongue*g.v*(1-smooth(age/(attack+.013)));
    s.tap=.077*g.keys*flow*g.v*(g.tap+.94*(1-smooth(age/.021))+.35*closing);
    s.pan=g.pan;
    s.flare=(.13*bite+.24*g.dip+.06*closing)*(.27+.73*smooth((f-154)/144));
  }
  let a=frame(),b=frame();
  let contactLow=0,reed=0,slit=0,fork=Math.PI*hand(),ph=Math.PI*hand();
  let lo=0,mid=0,hi=0,low=0,hp=0,key=0,eddy=0,pipe=0,hiss=0;
  const path=new Float64Array(2048);
  update(a,start);
  for(let j=start;j<stop;j+=hop){
    update(b,j+hop);
    const count=Math.max(a.n,b.n),end=Math.min(j+hop,stop);
    for(let h=1;h<=count;h++){
      if(h>a.n)a.re[h]=a.im[h]=0;
      if(h>b.n)b.re[h]=b.im[h]=0;
    }
    for(let k=j;k<end;k++){
      const u=(k-j)/hop,w=mix(a.inc,b.inc,u);
      ph+=w;if(ph>tau)ph-=tau;
      const c=Math.cos(ph),s=Math.sin(ph);
      let x=c,y=s,z=0;
      for(let h=1;h<=count;h++){
        z+=mix(a.re[h],b.re[h],u)*x+mix(a.im[h],b.im[h],u)*y;
        const t=c*x-s*y;
        y=s*x+c*y;x=t;
      }
      const n=wind(),m=wind();
      lo+=.046*(n-lo);mid+=.21*(n-mid);hi+=.51*(n-hi);
      const delay=k-tau/w+1.5,base=Math.floor(delay);
      eddy+=.37*(mix(path[base&2047],path[(base+1)&2047],delay-base)-eddy);
      path[k&2047]=.861*eddy+(.92*mid-.64*lo+.12*hi)*(1+.38*s+.17*c);
      pipe+=.14*(eddy-pipe);hiss+=.45*(hi-mid-hiss);
      key+=.102*(m-key);hp+=.038*(key-hp);
      const windTone=(.71*eddy-.12*pipe+.13*hiss+.41*(mid-lo))*mix(a.air,b.air,u);
      contactLow+=.067*(mid*1.6-contactLow);
      const contact=mix(a.thwack,b.thwack,u)*(1.26*contactLow+.76*eddy+.41*hiss);
      const taps=(key-hp)*mix(a.tap,b.tap,u)+contact;
      // Air pulses against the reed at the bore frequency. A high, dry
      // rasp follows the moving lip, roughest as the tongue lifts.
      slit+=.42*(m-slit);reed+=.29*(slit-reed);
      const rasp=(slit-reed)*(1+.62*s+.63*z)*mix(a.air,b.air,u);
      fork+=w*.5017;
      const split=(.79*Math.sin(fork)+.34*Math.sin(3*fork)+.41*Math.sin(5*fork));
      const center=(z+mix(a.flare,b.flare,u)*split)*mix(a.amp,b.amp,u)+windTone+taps+.33*rasp;
      low+=.11*(center-low);
      const side=.068*(center-low)+.13*windTone-.29*taps;
      // Leave normal playing linear. At extreme combinations of swell,
      // growl and breath, round both sides of the impulse together.
      const peak=Math.abs(center)+Math.abs(side);
      const soften=peak<=.39?1:(.39+.25*Math.tanh(4*(peak-.39)))/peak;
      const pan=mix(a.pan,b.pan,u);
      L[k]+=soften*(center+side)*Math.sqrt(1-pan);
      R[k]+=soften*(center-side)*Math.sqrt(1+pan);
    }
    const x=a;a=b;b=x;
  }
}
function play(events,I,{duration,seed=427,params={}}={}){
  if(I.SR!==SR)throw RangeError('tenor expects 48 kHz');
  if(!Number.isFinite(seed))throw RangeError('Invalid tenor seed');
  const runs=plan(events,I,seed,params),last=runs.at(-1)?.at(-1);
  duration??=last?last.t+last.len+last.release:0;
  if(!Number.isFinite(duration)||duration<0)throw RangeError('Invalid tenor duration');
  const out=I.stereo(duration);
  for(const run of runs){
    if(run[0].t>=duration)break;
    sound(run,I,seed,out);
  }
  return out;
}
module.exports={name:'tenor',play,check:(events,I,c)=>plan(events,I,c.seed,c.params)};

return module.exports})();
bundle[45]=(()=>{const module={exports:{}};
'use strict';
const sr=48000,tau=2*Math.PI;
const clamp=(x,lo=0,hi=1)=>Math.min(hi,Math.max(lo,x));
const smooth=x=>x<=0?0:x>=1?1:x*x*(3-2*x);
function check(v,lo,hi,id){
  if(!Number.isFinite(v)||v<lo||v>hi)throw RangeError(id+' must be '+lo+'…'+hi);
  return v;
}
// A two-pole filter in transposed direct form. The bandpass has unity peak.
function filter(type,hz,q=Math.SQRT1_2,rate=sr){
  const w=tau*hz/rate,c=Math.cos(w),a=Math.sin(w)/(2*q),n=1/(1+a);
  const b=type==='band'?a*n:(1+(type==='lo'?-c:c))*.5*n;
  const b1=type==='band'?0:type==='lo'?2*b:-2*b,b2=type==='band'?-b:b;
  const a1=2*c*n,a2=(a-1)*n;
  let s=0,t=0;
  return x=>{
    const y=x*b+s;
    s=x*b1+y*a1+t;t=x*b2+y*a2;
    return y;
  };
}
function curve(values,lo,hi,id){
  const v=Array.isArray(values)?values:[values];
  if(!v.length)throw RangeError(id+' needs at least one point');
  if(Array.isArray(v[0])){
    let prev=-1;
    for(const row of v){
      if(!Array.isArray(row)||row.length!==2||check(row[0],0,1,id)<=prev)
        throw RangeError(id+' needs increasing [fraction, value] pairs');
      prev=row[0];check(row[1],lo,hi,id);
    }
    return x=>{
      if(x<=v[0][0])return v[0][1];
      let j=1;
      while(j<v.length&&x>=v[j][0])j++;
      if(j===v.length)return v[j-1][1];
      const [a,y]=v[j-1],[b,z]=v[j];
      return y+(z-y)*smooth((x-a)/(b-a));
    };
  }
  for(const y of v)check(y,lo,hi,id);
  if(v.length===1)return ()=>v[0];
  return x=>{
    const at=clamp(x)*(v.length-1),j=Math.min(v.length-2,Math.floor(at));
    return v[j]+(v[j+1]-v[j])*smooth(at-j);
  };
}
function context(source,I,{duration,seed=715,params={}}){
  if(I.SR!==sr)throw RangeError('Breaks requires 48 kHz');
  check(seed,-Infinity,Infinity,'seed');
  const events=source.map((s,j)=>{
    const e={...params,...s};
    e.dur??=e.len;
    check(e.t,0,Infinity,'Event time');check(e.dur,.000001,Infinity,'Event duration');
    check(e.velocity??=.8,0,1,'velocity');check(e.pitch,0,127,'pitch');
    e.seed??=seed+Math.imul(j+1,1664525);
    check(e.seed,-Infinity,Infinity,'event seed');
    return e;
  }).sort((a,b)=>a.t-b.t||a.pitch-b.pitch);
  const out=I.stereo(check(duration,0,Infinity,'duration'));
  return {events,out};
}
module.exports={sr,tau,clamp,smooth,check,filter,curve,context};

return module.exports})();
bundle[46]=(()=>{const module={exports:{}};
// A close mic for each head, wire and cymbal. Cut and room processing follow.
'use strict';
const {sr,tau,clamp,smooth,filter}=bundle[45];
const {exp,sin,tanh}=Math;
const keys=Object.freeze({kick:36,rim:37,snare:38,clap:40,closed:42,pedal:44,
  floor:45,open:46,rack:47,crash:49,ride:51});
const tails={36:.36,37:.21,38:.42,40:.38,42:.128,44:.17,45:.61,46:.72,47:.48,49:2.1,51:1.15};
const color={36:.358,37:.28,38:.325,40:.241,42:.159,44:.155,45:.33,46:.165,47:.32,49:.171,51:.169};
const metallic=p=>p===42||p===44||p===46||p===49||p===51;

// Integrate a double falling exponential in closed form for the struck head.
// Separate beater, rim and membrane decays keep both the point and the note.
function kick(x,{tail,v,r,tone}){
  const f=52.6+.4*r(),bite=filter('band',2900+1750*tone,.82);
  const box=filter('band',565+21*r(),.93),flap=filter('band',1280+129*r(),1.8);
  const rate=.95+.095*v,fall=.0245*tail,beater=.0033+.0003*r();
  for(let i=0;i<x.length;i++){
    const t=i/sr,u=t/tail,a=exp(-t/beater),b=exp(-t/fall);
    const p=tau*(f*t+43*fall*(1-b)+rate*144*beater*(1-a));
    const head=sin(p+.32)*(.91+.09*a)*exp(-((u/.104)**1.59));
    const shell=.26*sin(1.78*p-.21)*exp(-u/.036)+.19*sin(2.7*p+.57)*exp(-u/.018);
    const n=r(),click=(bite(n)*1.1+flap(n)*1.14)*(.24+.67*tone)*(.48+.52*v)*exp(-t/.0058);
    const skin=box(n)*.92*exp(-u/.023);
    x[i]=1.23*head+shell+click+skin;
  }
}

// A softer hand strikes farther off centre. This makes quiet notes change
// pitch, shell balance and wire response together, even on a shared tuning.
function head(x,{v,r,p,tail,tone,edge,wires}){
  const rim=p===37,snare=p===38;
  const radial=snare?clamp(edge??(.2+.55*(1-v)+.23*r())):rim?1:0;
  const rebound=snare?Math.round(sr*(.009+.012*radial+.003*r())):0;
  const ring=filter('band',1130+395*radial+165*r(),4.71);
  const paper=filter('band',1344+446*radial+116*r(),1.21);
  const root=(rim?410:snare?170+26*radial:p===45?89:128)*(1+.011*r()+.085*(v-.58));
  const snap=filter('band',1750+910*radial+625*tone+165*r(),1.31);
  const splat=filter('band',4980+1550*tone+530*r(),1.03);
  const skin=filter('band',835+135*r(),1.74),wire=filter('band',2420+904*radial+380*r(),2.4);
  const air=filter('band',8810+650*r(),1.38),hiss=filter('band',4230+1700*radial,1.3);
  const contact=.89+.2*r(),strike=.76+.21*v+.09*r(),tune=1+.014*r();
  const timbre=.36+.66*tone+.32*radial,bright=.41+.6*v;
  let rattle=0,slip=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,u=t/tail,click=exp(-u/.0053),b=exp(-u/.014),d=exp(-u/.053);
    const phi=tau*root*(t+tail*strike*(.0045*(1-b)+.0012*(1-click)));
    const core=sin(phi+.13),rim1=sin(phi*(rim?1.44:1.603)*tune+.67);
    const shell=sin(phi*(rim?2.51:2.34)*tune+.84);
    const modes=(.39+.61*v)*(1-.44*radial)*core*exp(-u/(rim?.025:snare?.052-.015*radial:.093))+
      (.13+.31*radial)*rim1*d+(.2+.19*radial)*shell*exp(-u/.022)+.16*sin(3.73*phi+.28)*b;
    const n=r();
    const stick=timbre*bright*click*(1.77*snap(n)+1.21*splat(n)+
      (1.11+.66*radial)*sin((5.13+.41*radial)*phi)*click);
    const flick=skin(n)*(.28+contact*.76)*exp(-u/.032);
    // Moving wire tension roughens the tail as the bottom head turns.
    const pressure=.66+.31*Math.abs(rim1)+.25*core+.16*shell;
    slip+=.08*(r()-slip);
    const noise=r()*(.72+slip)*pressure;
    const buzz=wire(noise)*1.85+air(noise)*1.12*timbre+hiss(noise)*.91;
    const wood=ring(n)*(.35+radial)*b+paper(n)*(.38+.41*contact)*d;
    const second=i<rebound?0:exp((rebound-i)/345);
    const scatter=smooth(t/.0027)*(.55*exp(-u/.068)+.47*exp(-u/.026)+.39*second);
    rattle+=.13*(buzz-rattle);
    const bed=(buzz+.69*rattle)*scatter;
    x[i]=(rim?.47:1.15)*modes+stick+flick+(snare?1.61*wires*bright:rim?.135:.037)*bed;
    if(snare)x[i]+=wood*(.72+.85*radial)+second*(.34+.41*radial)*flick;
  }
}

// Four displaced fingers and a later, wider palm reflection.
function clap(x,{v,r,tone,tail}){
  const palm=filter('band',882+70*r(),1.12),tips=filter('band',1880+350*tone,1.13);
  const top=filter('band',5240+1230*tone,1.27);
  const a=.007+.001*r(),b=a+.006+.001*r(),c=b+.009+.0015*r();
  const env=(t,d)=>t<0?0:exp(-t/d);
  for(let i=0;i<x.length;i++){
    const t=i/sr,n=r(),u=t/tail;
    const e=.9*env(u,.0042)+.71*env(u-a,.0048)+1.2*env(u-b,.0052)+
      .86*env(u-c,.009)+.48*env(u-c,.067);
    x[i]=e*(2.35*palm(n)+2.61*tips(n)+(1.14+tone*v)*top(n));
  }
}

// Interacting inharmonic resonances on two cymbals. A common stick impulse
// is followed by noisy contact, then a more loosely excited bell and edge.
function metal(x,{v,r,p,tail,tone}){
  const ride=p===51,crash=p===49,open=p===46,pedal=p===44;
  const life=crash?.387:ride?.217:open?.092:pedal?.029:.019;
  const bend=1+.022*r(),spread=.035+.018*r();
  const f=ride?[511,825,1434,1660,2528,3743,4316,5577,6740,8113,9685,12265]:
    crash?[635,1106,1633,2679,3411,4351,5541,5997,7276,8268,9953,11414]:
    [1299,2104,3391,4116,5127,5773,6641,7153,8441,9375,11156,13237];
  const modes=f.map((freq,j)=>{
    const q=(ride?72:crash?20:28)*(1+.36*r());
    const h=freq*(1+(j%2?spread:-spread))*bend;
    return filter('band',h,q);
  });
  const tip=filter('band',ride?2741:5138+540*r(),1.78);
  const fizz=filter('band',7960+2180*tone,1.06);
  const low=filter('hi',ride?1040:crash?1520:4070-1260*tone,.69);
  const top=filter('lo',12400+4140*tone);
  let wash=0,last=0,loose=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,u=t/tail,point=exp(-u/.0058),edge=exp(-u/life);
    loose+=.007*(r()-loose);
    const n=r(),a=n*(1+loose*2.5);
    let body=0;
    for(let j=0;j<12;j++){
      const y=modes[j](j%2?a:last);
      body+=y*((j<4&&ride)?2.44:j>7?1.11:1.44);
    }
    const contact=tip(n)*point*(pedal?.55:ride?1.38:crash?.44:.91);
    const shimmer=fizz(a)*(.57+.91*tone)*(.71+.37*Math.abs(wash));
    wash+=.26*(body-wash);last=n+.42*wash;
    const ring=ride?.32:crash?.31:open?.29:.53;
    const onset=crash?smooth(t/.027):open?.81+.19*smooth(t/.015):1;
    const shimmerEnv=crash?.35+.65*exp(-u/.32):1;
    x[i]=top(low(contact+onset*edge*(ring*body+shimmer*shimmerEnv*(.53+.36*v))));
  }
}

function strike(e,I){
  const p=e.pitch,v=e.velocity,r=I.noise(e.seed),tone=clamp(e.tone+.055*r());
  const tail=e.tail*(1+.051*r())*(p===38?.56+.44*v:.84+.16*v);
  const length=Math.round(sr*tails[p]*tail),x=new Float64Array(length);
  const generate=p===36?kick:p===40?clap:metallic(p)?metal:head;
  generate(x,{v,r,p,tail,tone,edge:e.edge,wires:e.wires});
  const hp=filter('hi',p===36?23:p===38?105:p===37?206:metallic(p)?643:46);
  const lp=filter('lo',p===36?6400+5000*tone:10300+8250*tone);
  const drive=(.93+.78*e.grit)*(.75+.29*v);
  const g=color[p]*(.78+.22*v)*v**(p===38?1.26:.81)*(.99+.019*r());
  for(let i=0;i<x.length;i++){
    const y=lp(hp(x[i]))*drive;
    x[i]=g*tanh(y)*smooth(i/11)*smooth((x.length-i-1)/364);
  }
  return x;
}
module.exports={keys,metallic,strike};

return module.exports})();
bundle[47]=(()=>{const module={exports:{}};
'use strict';
const {sr,clamp,smooth,filter,check}=bundle[45];
// Catmull–Rom interpolation for variable tape speed. Pre-filter the source
// at the fastest ratio used by this edit to bound the foldover from pitching up.
function read(x,t){
  const i=Math.floor(t),u=t-i;
  const a=x[i-1]??0,b=x[i],c=x[i+1]??0,d=x[i+2]??0;
  return b+.5*u*((c-a)+u*((2*a-5*b+4*c-d)+u*(3*(b-c)+d-a)));
}
function antiAlias(x,rate){
  if(!x||rate<=1.03)return;
  const hz=19100/rate;
  for(const q of [.541196,1.306563]){
    const lo=filter('lo',hz,q);
    for(let i=0;i<x.length;i++)x[i]=lo(x[i]);
  }
}
// A score can also replay a passage of the printed stereo track, including
// the room between strokes. Work backwards through disjoint edits so every
// read hears the original performance. Reading only earlier material keeps
// excerpts identical to the corresponding audio in a whole-track render.
function splice(out,edits,time,I){
  if(!Array.isArray(edits)||typeof time!=='function')throw TypeError('edits needs an array and a beat clock');
  let next=Infinity;
  for(let j=edits.length-1;j>=0;j--){
    const row=edits[j];
    if(!Array.isArray(row)||row.length<3||row.length>4)throw TypeError('Use [at, from, beats, options] for each edit');
    const [at,from,beats,q={}]=row;
    check(at,-Infinity,Infinity,'edit at');check(from,-Infinity,Infinity,'edit from');
    check(beats,.0001,Infinity,'edit length');
    if(!q||Array.isArray(q)||typeof q!=='object')throw TypeError('Expected edit options');
    for(const k of Object.keys(q))if(!['roll','tune','step','mix','reverse'].includes(k))
      throw RangeError('Unknown edit option '+k);
    const {roll=1,tune=0,step=0,mix=1,reverse=false}=q;
    check(roll,1,32,'edit roll');check(tune,-12,12,'edit tune');
    check(step,-12,12,'edit step');check(mix,0,1,'edit mix');
    if(!Number.isInteger(roll)||typeof reverse!=='boolean')throw RangeError('Use an integer roll and boolean reverse');
    const first=I.sec(time(at)),start=I.sec(time(from)),end=I.sec(time(at+beats));
    if(end-first<roll*3)throw RangeError("Edit needs at least three samples for each repeat");
    if(start<0||start>=first)throw RangeError('Edit from must start inside the earlier performance');
    if(end>next)throw RangeError('Order edits by beat and avoid overlaps');
    next=first;
    if(!out||first>=out[0].length||!mix)continue;
    for(let r=0;r<roll;r++){
      const begin=I.sec(time(at+beats*r/roll)),stop=I.sec(time(at+beats*(r+1)/roll));
      const n=stop-begin,fade=Math.min(102,n*.22);
      const rate=2**(clamp(tune+step*r,-24,24)/12);
      if(begin>=out[0].length)break;
      for(const x of out){
        const pre=Math.min(48,start);
        const a=x.slice(start-pre,Math.min(first,start+Math.ceil(n*rate)+2));
        antiAlias(a,rate);
        const last=Math.min(n,out[0].length-begin);
        for(let i=0;i<last;i++){
          const pos=pre+(reverse?n-i-1:i)*rate;
          const y=pos>=a.length?0:read(a,pos)*smooth((first-start+pre-pos)/48);
          const gain=mix*smooth(Math.min(i,n-1-i)/fade);
          x[begin+i]+=gain*(y-x[begin+i]);
        }
      }
    }
  }
}
module.exports={splice,read,antiAlias};

return module.exports})();
bundle[48]=(()=>{const module={exports:{}};
// One continuous low oscillator, two beating pairs and a moving resonant band.
// The nonlinear path runs at twice the project rate, the sub bypasses it.
'use strict';
const {sr,smooth,filter,check,curve,context}=bundle[45];
const {sin,tanh}=Math;
const controls={attack:[.008,.0003,1],release:[.057,.002,2],glide:[.069,0,1],
  sub:[1,0,1.5],mid:[1,0,1.5],width:[.85,0,1.5],grit:[.52,0,1],drift:[1,0,3]};
function prepare(source,I,options){
  const {events,out}=context(source,I,options);
  const notes=events.filter(e=>e.velocity>0);
  for(let j=0;j<notes.length;j++){
    const e=notes[j],prev=notes[j-1];
    if(prev&&I.sec(prev.t)===I.sec(e.t))throw RangeError('reese is monophonic. Stagger notes or use another track');
    for(const [id,[d,lo,hi]] of Object.entries(controls))check(e[id]??=d,lo,hi,id);
    e.motion=curve(e.shape??[.18,.79,.31,.08],0,1,'shape');
    e.bending=curve(e.bend??0,-24,24,'bend');
    if(e.cycle!=null){
      check(e.cycle,.03125,256,'cycle in beats');
      if(typeof options.beatAt!=='function')throw TypeError('cycle needs a beatAt function');
      e.firstBeat=options.beatAt(e.t);
    }
    e.slur=!!prev&&e.t<=prev.t+prev.dur+.002;
  }
  return {notes,out};
}

// Trapezoidal state variable resonance. The drive feeds its own low band
// through a moving notch, without ever running the separate sub through it.
function path(){
  const dec1=filter('lo',14750,.541196,sr*2),dec2=filter('lo',14750,1.306563,sr*2);
  let b=0,c=0,d=0,f=0;
  return (x,g,h,edge)=>{
    const q=.51-.16*edge;
    const band=(b+g*(x-c))/(1+g*(g+q));
    const low=c+g*band;
    b=2*band-b;c=2*low-c;
    const y=tanh((.97+edge*2.38)*(x-.87*band+.24*low));
    const peak=(d+h*(y-f))/(1+h*(h+.8));
    const round=f+h*peak;
    d=2*peak-d;f=2*round-f;
    return dec2(dec1(round+.68*peak));
  };
}
function play(source,I,options){
  const {notes,out}=prepare(source,I,options),[L,R]=out;
  const {beatAt}=options;
  let ph=0,offset=0,lean=0,wiggle=0;
  let pitch=0,m=0,a=0,edge=0,drift=0,sub=0,mid=0,width=0;
  let left,right,highMid,highSide;
  for(let j=0;j<notes.length;j++){
    const e=notes[j],next=notes[j+1],join=next?.slur;
    const start=I.sec(e.t),duration=I.sec(e.dur);
    const end=I.sec(next?.t??Infinity),release=I.sec(e.release);
    const stop=join?end:Math.min(start+duration+release,end);
    if(start>=L.length)break;
    const prev=pitch;
    const glide=e.slur?Math.min(.96*duration,e.glide*sr):0;
    if(!e.slur){
      const random=I.noise(e.seed);
      ph=0;offset=.76+random()*.177;lean=1.38+random()*.227;wiggle=2.4*random();
      m=e.motion(0);a=e.velocity;drift=e.drift;edge=e.grit;sub=e.sub;mid=e.mid;width=e.width;
      left=path();right=path();
      const high=f=>{
        const p=filter('hi',f,.541196),q=filter('hi',f,1.306563);
        return x=>q(p(x));
      };
      highMid=high(110);highSide=high(237);
    }
    let target=m;
    for(let i=start;i<stop&&i<L.length;i++){
      const k=i-start,u=k/Math.max(1,duration);
      if(!(k&7)){
        const t=e.cycle==null?u:Math.max(0,(beatAt(i/sr)-e.firstBeat)/e.cycle)%1;
        target=e.motion(t);
      }
      m+=.005*(target-m);a+=.005*(e.velocity-a);
      edge+=.004*(e.grit-edge);drift+=.004*(e.drift-drift);
      sub+=.006*(e.sub-sub);mid+=.006*(e.mid-mid);width+=.006*(e.width-width);
      const dest=e.pitch+e.bending(u);
      pitch=glide?prev+smooth(k/glide)*(dest-prev):dest;
      const hz=I.hz(pitch),w=Math.PI*hz/sr;
      const form=(225+1588*m*m+93*sin(lean))*Math.PI/(2*sr);
      const cutoff=(361+6570*m*m+907*edge*m)*Math.PI/(2*sr);
      const extent=(.14+edge)*(.38+2.94*m);
      const detune=(.0076+.0077*m)*drift;
      let l,r;
      for(let s=0;s<2;s++){
        ph+=w;offset+=w*detune;lean+=w*detune*1.87;
        wiggle+=w*(.0023+.0022*m);
        const fm=sin(3*ph+.3*sin(wiggle))*extent;
        const curl=sin(2*ph+fm +.31*sin(lean))*.65;
        const tongue=sin(13*ph+1.8*fm+.71*sin(lean))*m*edge;
        const buzz=sin(7*ph+curl+2.4*tongue)*m*m*edge;
        const common=.61*sin(ph+curl+1.16*buzz)+.24*sin(3*ph+fm+tongue);
        const leftPair=sin(ph-offset+fm+.72*tongue)+.61*sin(2*ph+lean+curl+buzz);
        const rightPair=sin(ph+offset+fm-.72*tongue)+.61*sin(2*ph-lean+curl-buzz);
        l=left(common+.84*leftPair+.23*rightPair,form,cutoff,edge);
        r=right(common+.84*rightPair+.23*leftPair,form,cutoff,edge);
      }
      const body=highMid((l+r)*.5),air=highSide((l-r)*.5);
      const root=sin(ph)+(.135+.06*m)*sin(2*ph-.16)+.07*sin(3*ph+.3);
      const attack=e.slur?1:smooth(k/(sr*e.attack));
      const fade=join?1:smooth((stop-i-1)/Math.min(release,stop-start));
      const amp=attack*fade*a;
      const center=amp*(.231*sub*root+.154*mid*body);
      const side=amp*width*.182*mid*air;
      if(amp){L[i]=center+side;R[i]=center-side}
    }
  }
  return out;
}
module.exports={name:'reese',play,check:(events,I,c)=>prepare(events,I,{...c,duration:0})};

return module.exports})();
bundle[44]=(()=>{const module={exports:{}};
// A performed kit. Each hit is struck once, then spliced like a piece of tape.
'use strict';
const {sr,clamp,smooth,filter,check,context}=bundle[45];
const {keys,metallic,strike}=bundle[46];
const pitches=Object.values(keys);
const hat=p=>p===42||p===44||p===46;
const controls={tone:[.63,0,1],grit:[.63,0,1],tail:[1,.16,3],pan:[0,-1,1],
  tune:[0,-12,12],sweep:[0,-24,24],step:[0,-12,12],room:[.55,0,1],wires:[.69,0,1],roll:[1,1,32]};
function prepare(events){
  let close=Infinity;
  for(let i=events.length-1;i>=0;i--){
    const e=events[i];
    if(!pitches.includes(e.pitch))throw RangeError('breaks uses kit pitches '+pitches.join(', '));
    for(const [id,[d,lo,hi]] of Object.entries(controls))check(e[id]??=d,lo,hi,id);
    if(e.edge!=null)check(e.edge,0,1,'edge');
    if(!Number.isInteger(e.roll))throw RangeError('roll must be an integer');
    for(const id of ['cut','reverse'])if(e[id]!=null&&typeof e[id]!=='boolean')throw TypeError(id+' must be boolean');
    if(hat(e.pitch)&&e.velocity){
      if(e.pitch===46)e.choke=close;
      if(e.pitch!==46)close=e.t;
    }
  }
}

// Room microphones share a fixed position across the whole part. Reflections
// and their short diffuse tail are printed before the edits, including reversals.
function print(x,e){
  const {pitch:p,room}=e;
  if(!room)return null;
  const side=new Float64Array(x.length),body=new Float64Array(x.length);
  const h=filter('hi',p===36?440:175),l=filter('lo',10290);
  const g=(p===36?.24:metallic(p)?.7:.84)*room;
  for(let i=0;i<x.length;i++){
    const s=l(h(x[i]));
    body[i]=s+(i<701?0:.27*body[i-701])-(i<1669?0:.32*body[i-1669]);
  }
  for(const [d,b,w] of [[133,.39,-.75],[241,.35,.89],[350,-.31,.56],[535,.28,-.92],
      [919,.28,.67],[1337,-.22,-.78],[1791,-.154,.72],[2207,.113,-.98]]){
    for(let i=d;i<x.length;i++){
      const a=g*b*body[i-d];x[i]+=a;side[i]+=w*a;
    }
  }
  if(p===38||p===37||p===40){
    // A compressed, diffuse overhead arrives after the direct crack.
    // Independent all-pass paths keep the early shell sound off centre.
    for(const dir of [-1,1]){
      const diffuse=body.slice(),offset=dir===1?309:401;
      for(const n of [181+dir*24,296-dir*43,523+dir*68,841-dir*86]){
        const line=new Float64Array(n);
        let at=0;
        for(let i=0;i<diffuse.length;i++){
          const a=diffuse[i],v=line[at]-.64*a;
          line[at]=a+.64*v;
          if(++at===n)at=0;
          diffuse[i]=v;
        }
      }
      for(let i=offset;i<x.length;i++){
        const wet=.087*room*Math.tanh(diffuse[i-offset]*7.3);
        x[i]+=wet;side[i]+=dir*wet;
      }
    }
  }
  return side;
}
const {splice,read,antiAlias}=bundle[47];
function play(source,I,options){
  const {events,out}=context(source,I,options);
  const [L,R]=out;
  prepare(events);
  for(const e of events){
    if(!e.velocity||e.t>=options.duration)continue;
    const x=strike(e,I),side=print(x,e);
    const rate=z=>2**(clamp(z,-24,24)/12);
    const maxRate=rate(e.tune+Math.max(0,e.sweep)+Math.max(0,e.step*(e.roll-1)));
    antiAlias(x,maxRate);antiAlias(side,maxRate);
    const gL=Math.sqrt(1-e.pan),gR=Math.sqrt(1+e.pan);
    const duration=e.dur/e.roll;
    for(let j=0;j<e.roll;j++){
      const t=e.t+duration*j,start=I.sec(t),span=I.sec(t+duration)-start;
      const cut=e.cut||e.roll>1||e.reverse;
      const len=Math.min(cut?span:Infinity,I.sec((e.choke??Infinity)-t)+192);
      if(start>=L.length||len<=0)break;
      const tune=e.tune+j*e.step;
      let speed=rate(tune),pos=0;
      const mul=rate(e.sweep/Math.max(1,span));
      for(let k=0;k<len&&pos<x.length;k++){
        const i=start+(e.reverse?len-1-k:k);
        if(i>=L.length&&!e.reverse)break;
        if(i<L.length){
          const amp=smooth((len-1-k)/Math.min(198,.23*len))*
            smooth((x.length-1-pos)/Math.min(296,.19*x.length));
          const a=read(x,pos)*amp,b=side?read(side,pos)*amp:0;
          L[i]+=(a+b)*gL;R[i]+=(a-b)*gR;
        }
        pos+=speed;if(k<span)speed=clamp(speed*mul,.25,4);
      }
    }
  }
  // Parallel saturation keeps the low drum intact as the room fills up.
  for(const row of out)for(let i=0;i<row.length;i++){
    const x=row[i];row[i]=.57*x+.19*Math.tanh(2.86*x);
  }
  if(options.params?.edits!=null)splice(out,options.params.edits,options.time,I);
  return out;
}
function validate(source,I,c){
  const {events,out}=context(source,I,{...c,duration:0});
  prepare(events);
  if(c.params?.edits!=null)splice(out,c.params.edits,c.time,I);
}
module.exports={name:'breaks',keys,play,check:validate,reese:bundle[48]};

return module.exports})();
bundle[21]=(()=>{const module={exports:{}};
'use strict';
// Instruments that share the entire written phrase, beat clock and stereo bus.
module.exports=Object.freeze({
  ribbon:bundle[22],
  strings:bundle[23],
  bowed:bundle[27],
  soundboard:bundle[32],
  wind:bundle[40],
  brass:bundle[41],
  timpani:bundle[42],
  tenor:bundle[43],
  breaks:bundle[44],
  reese:bundle[48]
});

return module.exports})();
bundle[50]=(()=>{const module={exports:{}};
// English phones for a speaking voice. Timings are compositional choices in ms.
'use strict';
const vowels = {
  // F1-5 targets, opening. The nucleus takes its own path through the targets.
  AA:[754,1170,2510,3390,4290,.99],  AE:[705,1730,2520,3400,4320,.97],
  AH:[568,1370,2460,3390,4290,.88],  AX:[477,1470,2490,3400,4310,.63],
  EH:[574,1790,2530,3440,4370,.81],  IH:[414,1990,2600,3470,4430,.65],
  IY:[300,2300,2890,3510,4540,.54],  E:[480,1980,2630,3450,4400,.68],
  OH:[487,920,2480,3340,4200,.64],   AWL:[588,862,2430,3350,4220,.78],
  UW:[306,872,2230,3260,4100,.43],   UH:[439,1140,2350,3330,4180,.57],
  ER:[477,1340,1610,3360,4240,.72],  R:[376,1220,1490,3340,4170,.60],
  L:[337,1300,2650,3430,4320,.53],   W:[247,654,2180,3260,4170,.36],
  Y:[260,2450,3060,3560,4580,.48],   M:[263,949,2120,3240,4120,.24],
  N:[299,1630,2490,3310,4220,.26],   NG:[313,1920,2240,3290,4250,.28],
  OI:[550,907,2460,3330,4210,.77]
};
const glides = {
  AY:['AA','IH'], AW:['AA','UH'], EY:['E','IY'], OW:['OH','UW'], OY:['OI','IH'],
  OR:['OH','R'], IR:['IH','R'], AR:['AA','R'], AIR:['EH','R'], UR:['UH','R']
};
const lengths={
  b:68,p:86,d:55,t:78,g:71,k:84,ch:103,j:91,flap:28,
  f:84,v:65,th:80,dh:53,s:100,z:75,sh:105,zh:79,h:63,
  m:75,n:66,ng:81,l:72,r:76,w:69,y:58
};
const extra={
  // Override function words where the sung pronunciation is intentionally fuller.
  a:'_ AX _', the:'dh AX _', and:'_ AE nd', an:'_ AE n', of:'_ AH v',
  am:'_ AE m', at:'_ AE t', or:'_ OR _', up:'_ AH p', by:'b AY _', if:'_ IH f',
  but:'b AH t', it:'_ IH t', its:'_ IH ts', "it's":'_ IH ts', was:'w AH z',
  is:'_ IH z', are:'_ AR _', "you're":'y OR _', "we're":'w IR _', "i'm":'_ AY m',
  had:'h AE d', have:'h AE v', has:'h AE z', him:'h IH m', his:'h IH z', our:'_ AR _', he:'h IY _', her:'h ER _',
  she:'sh IY _', did:'d IH d', do:'d UW _', down:'d AW n',
  this:'dh IH s', that:'dh AE t', those:'dh OW z', these:'dh IY z',
  they:'dh EY _', them:'dh EH m', there:'dh AIR _', then:'dh EH n', what:'w AH t',
  where:'w AIR _', who:'h UW _', well:'w EH l', right:'r AY t', left:'l EH ft',
  not:'n AA t', "don't":'d OW nt', "can't":'k AE nt', would:'w UH d', could:'k UH d',
  should:'sh UH d', got:'g AA t', get:'g EH t', give:'g IH v', put:'p UH t',
  took:'t UH k', keep:'k IY p', kept:'k EH pt', look:'l UH k', think:'th IH ngk',
  stop:'st AA p', tell:'t EH l', said:'s EH d', try:'tr AY _', real:'r IY l',
  first:'f ER st', next:'n EH kst', name:'n EY m', beat:'b IY t', back:'b AE k',
  two:'t UW _', three:'thr IY _', four:'f OR _', five:'f AY v', six:'s IH ks',
  eight:'_ EY t', nine:'n AY n', ten:'t EH n', more:'m OR _', long:'l AWL ng',
  door:'d OR _', floor:'fl OR _', kid:'k IH d', kids:'k IH dz', big:'b IH g',
  ma:'m AA _', dad:'d AE d', like:'l AY k', house:'h AW s', good:'g UH d',
  bad:'b AE d', both:'b OW th', side:'s AY d', sound:'s AW nd', life:'l AY f',
  key:'k IY _', keys:'k IY z', old:'_ OW ld', show:'sh OW _', world:'w ER ld',
  off:'_ AWL f', through:'thr UW _', yeah:'y EH _', hey:'h EY _', boy:'b OY _'
};
const reduced={
  to:'t AX _', for:'f ER _', and:'_ AX n', of:'_ AX v', at:'_ AX t', an:'_ AX n',
  can:'k AX n', or:'_ ER _', from:'fr AX m', them:'dh AX m', your:'y ER _',
  as:'_ AX z', was:'w AX z', that:'dh AX t', have:'h AX v', her:'h ER _'
};
const weak=new Set(('a the and of to an or for from my at in on by with is am are your it as was can '+
  'that i we he she they you me them have her his our').split(' '));
function cluster(str, word) {
  if(str==='_')return [];
  const seq=str.match(/flap|sh|zh|ch|th|dh|ng|./g)||[];
  for(const c of seq)if(!Object.hasOwn(lengths,c))throw Error('Unknown consonant '+c+' in '+word);
  return seq;
}
function parse(word,stress,lexicon={},defaults={}){
  const lookup=(dict)=>Object.hasOwn(dict,word)?dict[word]:undefined;
  const text=lookup(lexicon)??(stress<.38?lookup(reduced):undefined)??lookup(extra)??lookup(defaults);
  if(!text)throw Error('Add a pronunciation to the rap lexicon for '+word);
  const [h,v,t,...rest]=String(text).trim().split(/\s+/);
  if(rest.length||!h||!v||!t||!(Object.hasOwn(vowels,v)||Object.hasOwn(glides,v)))
    throw Error('Use three fields like "tr AY _" for '+word);
  return {head:cluster(h,word),vowel:v,tail:cluster(t,word)};
}
module.exports={vowels,glides,lengths,weak,parse};

return module.exports})();
bundle[51]=(()=>{const module={exports:{}};
// A continuous glottal source, tongue and lips for one speaking voice.
// All frequencies in Hz. Control frames update every ms, pulses every cycle.
'use strict';
const {vowels,glides}=bundle[50];
const {sin,cos,min,max,sqrt,exp,PI}=Math,TAU=2*PI,sr=48000;
const clamp=(x,lo=0,hi=1)=>max(lo,min(hi,x));
const mix=(a,b,u)=>a+u*(b-a);
function rise(t,a,b){const u=clamp((t-a)/(b-a));return u*u*(3-2*u)}
function arc(t,a,b,c,d){return rise(t,a,b)*(1-rise(t,c,d))}
function pull(f,g,u){for(let i=0;i<g.length;i++)f[i]=mix(f[i],g[i],u)}
function nucleus(s,t){
  const path=glides[s.vowel];
  if(!path)return vowels[s.vowel].slice();
  const shape=vowels[path[0]].slice(),span=s.end-s.start;
  const center=s.end-min(.43*span,.129)+.054*span*s.lean;
  const width=min(.37*span,.119);
  pull(shape,vowels[path[1]],rise(t,center-width,center+width));
  return shape;
}
// Shapes at the teeth and behind the lips. Level and three center-width pairs.
const noise={
  s:[.021,4750,1620,6920,1750,9630,3220], z:[.016,3470,1510,6160,1920,9360,3400],
  sh:[.022,2230,921,3450,1180,5710,2600], zh:[.015,2210,882,3360,1350,5910,2600],
  f:[.010,1610,1160,4610,2930,9310,4900], v:[.009,917,703,2290,1360,4990,2510],
  th:[.011,2150,1490,3830,2510,7810,4350], dh:[.008,1320,940,3100,1910,5990,3150],
  p:[.032,840,636,1560,1260,4620,3190], b:[.036,790,620,1580,1260,3350,2840],
  t:[.032,3330,1570,5140,1830,8230,3380], d:[.028,2230,1400,3920,1930,6980,2640],
  k:[.046,1730,790,2460,925,4630,2630],
  frontK:[.061,1690,530,2200,620,2890,973], g:[.037,1300,683,2130,902,4220,2230]
};
class Resonance{
  x=0;y=0;p=0;q=0;
  tune(f,w){
    const r=exp(-PI*w/sr);
    this.a=2*r*cos(TAU*f/sr);this.b=-r*r;
    this.energy=sqrt(1.5*(1+this.b));
  }
  pass(x,g=this.energy){
    const v=g*(x-this.q)+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=v;this.q=this.p;this.p=x;
    return v;
  }
}
// Resolve the moving vocal tract at the individual harmonics. The complex
// coefficients drift and interpolate independently of the pulse clock.
function harmonics(g,x,grains,rand){
  const f0=g.frequency,centers=g.F.slice(0,5);
  centers.push(centers[4]*1.29,centers[4]*1.67,centers[4]*2.16);
  const amps=[1,.85,.64,.35,.25,.20,.14,.10];
  const widths=[76,103,143,223,305,518,877,1364];
  const n=min(176,Math.floor(11800/f0)),c=g.closure;
  let sum=0;
  for(let m=1;m<=n;m++){
    const f=m*f0;
    let body=.0018,p=0;
    for(let j=0;j<8;j++){
      const d=(f-centers[j])/(widths[j]*(1.12-.24*c+.19*g.softness));
      body+=amps[j]**2/(1+d*d)**1.48;
      p-=Math.atan(d)*1.01;
    }
    const a=sqrt(body)+ (m===1?.65-.43*c:m===2?.093:.030);
    const nasal=1.09/(1+((f-267)/96)**2)+.13/(1+((f-1230)/144)**2)
      +.067/(1+((f-2270)/224)**2)+.027;
    const slope=(f/470)**(-1.02+.48*c)/sqrt(1+(f/(1660+3630*c))**2);
    const alpha=1.08+.22*c;
    const beta=.52*exp(-((m-1)**2)*(.19-.09*c));
    const delay=TAU*m*(.32-.157*c);
    const peak=alpha-beta*cos(delay),opening=beta*sin(delay);
    const rough=.94*g.texture+.73*g.creak;
    const intensity=grains[2*m]=.84*grains[2*m]+.16*rand();
    const phase=grains[2*m+1]=.84*grains[2*m+1]+.16*rand();
    p+=Math.atan2(opening,peak)+phase*rough*min(3.95,f/920);
    const v=slope*mix(a,nasal,g.nose)*sqrt(peak*peak+opening*opening)*
      (1-rise(f,8700,11800))*(1+rough*intensity*min(.92,f/3200));
    x[2*m]=v*cos(p);x[2*m+1]=v*sin(p);
    sum+=v*v;
  }
  const scale=.061*g.voice/sqrt(.0001+sum*.5);
  for(let k=2;k<=2*n+1;k++)x[k]*=scale;
  x.fill(0,2*n+2);
  return n;
}

// Interpolate a line of accent, passing and boundary tones. The endpoints
// of ordinary syllables are deliberately free. Slopes are in semitones/s.
function contour(S){
  const points=[];
  function add(t,p){
    const last=points.at(-1);
    if(last&&t<last.t+.012)return;
    points.push({t,p,m:0});
  }
  for(const s of S){
    const x=s.stress,y=s.phase,m=s.pitch,r=s.range;
    const decline=(1-2*y)*1.47;
    const high=m+r*(decline+4.8*(x-.49)+1.26*s.tone+.43*s.lean);
    const span=s.end-s.start;
    const place=s.start+span*(.35+.13*s.crest+.085*s.lean);
    if(s.first||!s.link)
      add(s.begin-.014,m+r*(-1.38+.80*s.lean));
    const accent=x>.77;
    if(accent&&span>.11&&place-points.at(-1).t>.19){
      add(place-min(.116,.5*(place-points.at(-1).t)),high-r*(2.39+.82*s.timing));
    }
    add(place,high);
    if(s.final||!s.linkOut){
      const d=s.final?({fall:-6.4,rise:5.7,cut:-3.7,hang:-.45})[s.cadence]:-2.39;
      add(s.end+min(.042,.33*(s.stop-s.end)),high+r*(d+.87*s.crest));
    }
  }
  for(let i=1;i<points.length-1;i++){
    const a=points[i-1],b=points[i],c=points[i+1],l=(b.p-a.p)/(b.t-a.t),h=(c.p-b.p)/(c.t-b.t);
    b.m=l*h<=0?0:clamp(2*l*h/(l+h),-58,58);
  }
  let i=0;
  return t=>{
    while(i+1<points.length&&t>=points[i+1].t)i++;
    const a=points[i],b=points[i+1];
    if(!b||t<a.t)return a.p;
    const span=b.t-a.t,u=(t-a.t)/span;
    return mix(a.p,b.p,u*u*(3-2*u))+span*u*(1-u)*((1-u)*a.m-u*b.m);
  };
}

function performance(plan,I,seed){
  const {syllables:S,phones:C,breaths}=plan;
  const rand=I.noise(seed^0xc4972ba2),pitchAt=contour(S);
  let i=0,ci=0,bi=0,tilt=0,sway=0,noise=0,pitch=S[0]?.pitch??48,previous,pressure=.43,tension=.44,wind=0,volume=0;
  return t=>{
    while(i<S.length-1&&t>=(S[i].stop+S[i+1].begin)*.5)i++;
    const s=S[i],a=S[i-1],b=S[i+1],x=s.stress;
    const span=s.end-s.start,u=clamp((t-s.start)/span);
    const crest=clamp(.23+.09*s.crest+.08*(1-x),.15,.49);
    const front=rise(u,0,crest),back=rise(u,crest,1);
    const opening=rise(t,s.start-.027,s.start+min(.076,span*.49));
    const ending=rise(t,s.end-min(.129,span*.77),s.end+.019);
    const weight=sin(PI*u**(.63+.21*s.lean));
    const F=nucleus(s,t);
    // The tongue body needn't stop at each consonant. Carry vowel motion
    // across the middle of the interval not occupied by the two nuclei.
    function cross(left,right){
      const center=.5*(left.end+right.start);
      const w=min(.19,.072+(right.start-left.end)*.56,.68*(left.end-left.start+right.end-right.start));
      return rise(t,center-w,center+w);
    }
    if(a&&s.link&&t<s.start+.09)pull(F,nucleus(a,t),1-cross(a,s));
    if(b&&s.linkOut&&t>s.end-.09)pull(F,nucleus(b,t),cross(s,b));
    const central=.15*(1-x)**2+.04*(1-weight)+.06*ending;
    F[0]+=central*(486-F[0])+27*weight*s.jaw+41*(s.drive-.56);
    F[1]+=central*(1440-F[1])-.12*weight*s.jaw*(F[1]-1600);
    F[2]+=34*s.jaw*weight;
    const effortJaw=.40*weight-.20*ending+.29*s.lean*back+.17*(1-front);
    F[0]+=71*effortJaw-26*ending+16*sway;
    F[1]+=98*effortJaw+72*s.crest*back+37*sway;
    F[2]+=112*effortJaw+40*s.lean*front+137*sway;
    F[3]-=143*effortJaw+185*sway;
    const stretch=s.size*(1+.009*s.tone-.018*ending+.016*opening);
    let voice=1,air=0,jet=0,key='',nose=/^(M|N|NG)$/.test(s.vowel)?1:0,contact=0,shut=0,unvoiced=0;
    while(ci<C.length&&C[ci].end<t-.13)ci++;
    for(let j=ci;j<C.length&&C[j].start<t+.13;j++){
      const c=C[j],q=c.key;
      if(c.vowel)continue;
      const d=c.len,h=t-c.start;
      const pre=c.liquid?.078:c.nasal?.059:.050;
      const post=c.liquid?.085:c.nasal?.057:c.stop&&/^[pb]$/.test(q)?.023:.048;
      if(h< -pre-.008||h>d+post+.008)continue;
      const tongue=arc(h,-pre,.27*d,.76*d,d+post);
      const seal=arc(h,-min(.012,.23*d),min(.012,.19*d),.83*d,d+min(.019,.22*d));
      const lab=/^[bpvf]$/.test(q),back=F[1]<1430;
      let target=null,jetLevel=0,jetKey=q,motion=tongue;
      if(c.liquid){
        target=vowels[q.toUpperCase()];
        voice*=1-(q==='w'?.34:q==='l'?.20:.13)*seal;contact-=.08*tongue;
      }else if(c.nasal){
        target=vowels[q.toUpperCase()];
        nose=max(nose,.26*tongue+.74*seal);voice*=1-.25*seal;contact-=.08*tongue;
      }else if(c.stop){
        const aff=q==='ch'||q==='j',velar=q==='g'||q==='k',tap=q==='flap';
        const release=d*(aff?.35:tap?.82:c.voiced?.76:c.afterS?.73:.51);
        const delta=h-release;
        if(q==='k'&&!back)jetKey='frontK';
        const tight=arc(h,-min(.013,.24*d),min(.012,.34*release),release-.001,release+min(.023,d*.32));
        const stop=arc(h,-.014,.003,d-.004,d+min(.025,d*.44));
        target=lab?[273,936,2150]:velar?(back?[283,1350,2060]:[267,1970,2140]):
          aff?[333,1900,2480]:[318,1780,2560];
        motion*=.87;
        if(tap){voice*=1-.66*tight;contact-=.28*stop}
        else{
          voice*=1-(c.voiced?.90:1)*(c.voiced?tight:stop);
          nose=max(nose,c.voiced?.71*tight:0);shut=max(shut,tight);
          if(!c.voiced)unvoiced=max(unvoiced,stop);
          contact-=.22*stop;
          if(aff){
            jetKey=c.voiced?'zh':'sh';
            jetLevel=arc(delta,-.001,.005,.43*d,.70*d)*1.18;
          }else{
            jetLevel=rise(delta,-.001,.0015)*exp(-max(0,delta)/(lab?.009:velar?.014:.011));
          }
          air+=arc(delta,.0001,.009,d-release,d-release+.031)*
            (c.voiced?.19:c.afterS?.53:c.onset?(velar?.83:1.04):.74)*min(1,c.strength*1.28);
        }
      }else if(q==='h'){
        const breath=arc(h,-.029,.19*d,.82*d,d+.041);
        voice*=1-.98*breath;air+=1.43*breath;contact-=.15*tongue;
      }else{
        const hiss=/^(s|z|sh|zh)$/.test(q);
        target=lab?[315,1120,2190]:hiss?[369,1850,2520]:[323,1690,2480];
        motion*=.68;
        const hissEnv=arc(h,-.009,.23*d,.78*d,d+.011);
        voice*=1-(c.voiced?.57:q==='th'?.87:1)*seal;
        if(!c.voiced)unvoiced=max(unvoiced,seal);
        jetLevel=hissEnv*(.67+.34*sin(PI*clamp(h/d)));
        air+=hissEnv*(c.voiced?.12:.46);contact-=.15*seal;
      }
      if(target)pull(F,target,motion);
      const v=jetLevel*c.strength;
      if(v>jet){jet=v;key=jetKey}
    }
    while(bi<breaths.length&&breaths[bi].end<t)bi++;
    const breath=breaths[bi];
    let inhale=0;
    if(breath&&t>=breath.begin){
      const v=clamp((t-breath.begin)/(breath.end-breath.begin));
      inhale=sin(PI*v**.69)**1.3*breath.level;
      pull(F,[523,1510+310*v,2590,3540,4510],min(1,inhale*4));
    }
    // Spoken contours land at different points in each vowel. The line's
    // cadence can fall through an accent, stay open, rise or end abruptly.
    const terminal=s.final;
    sway+=.023*(rand()-sway);noise+=.15*(rand()-noise);tilt+=.041*(rand()-tilt);
    const target=pitchAt(t)+s.range*(.88*unvoiced-.47*nose-.5*shut
      +2.05*sway+.5*noise+.18*sin(11.7*t)+.1*sin(43.3*t));
    pitch+=.099*(target-pitch);
    const high=clamp((pitch-47)/17);
    const effort=clamp(s.drive+.40*(x-.63)+.13*weight+.074*s.tone+.19*tilt
      +contact-.093*ending-.10*(1-opening)+.12*high);
    const finish=terminal&&s.cadence==='fall'?ending:0;
    const creak=s.grain*clamp(.46*finish+.47*rise(48-pitch,1,8)+.23*(1-opening)+.08*shut);
    const softness=s.air*(.57+.49*(1-effort)+.55*ending+.21*finish+.35*unvoiced+.18*(1-opening));
    const closure=clamp(.36+.58*effort-.26*softness+.08*noise+.27*tilt-.12*nose+.076*weight-.09*ending);
    const frontGate=s.link?1:rise(t,s.begin+.002,s.begin+min(.026,.32*(s.stop-s.begin)));
    const endGate=s.linkOut?1:1-rise(t,s.stop-min(s.tail.length?.028:.095,span*.57),s.stop+.025);
    const gate=frontGate*endGate;
    const loud=(.50+.68*x)*(.69+.48*s.drive)*(.75+.32*weight-.25*ending-.23*finish)
      *(.85+.21*F[5])*(1+.16*sway+.10*s.tone);
    for(let k=0;k<5;k++){
      F[k]*=stretch*(1+.018*high+.007*tilt);
      if(previous)F[k]=mix(previous[k],F[k],k>2?.108:.24);
    }
    previous=F;
    pressure+=.12*(effort-pressure);tension+=.13*(closure-tension);
    const amplitude=voice*loud*gate;
    wind+=.13*(softness*gate*(1-shut)*voice-wind);
    volume+=(amplitude>volume?.20:.27)*(amplitude-volume);
    return {F,frequency:I.hz(clamp(pitch,31,79)),voice:volume,closure:tension,nose,effort:pressure,
      texture:s.grain,creak,jet:jet*s.consonants,key,size:s.size,breath:inhale,
      air:air*(.87+.22*s.drive),softness:wind};
  };
}

function perform(plan,I,{duration,seed}){
  if(I.SR!==sr)throw Error('Rap voice needs a 48 kHz instrument context');
  const bus=I.stereo(duration),out=bus[0];
  if(!plan.syllables.length)return bus;
  const frame=performance(plan,I,seed);
  const rolls=I.noise(seed^0x944391),breath=I.noise(seed^0x29da5d),fric=I.noise(seed^0xbca2d94a);
  const bank=n=>Array.from({length:n},()=>new Resonance());
  const teeth=bank(3),wind=bank(6);
  const broad=[162,238,366,583,917,2200];
  const grains=new Float64Array(356),color=I.noise(seed^0x3b45a56);
  // Leave generous pre-roll for formant and voice state to settle. There is
  // no reason to synthesize minutes of silence ahead of a late entrance.
  const first=max(0,Math.floor((min(plan.syllables[0].begin,plan.breaths[0]?.begin??Infinity)-.60)*1000)*48);
  const stop=min(out.length,Math.ceil((plan.syllables.at(-1).stop+.6)*1000)*48);
  if(first>=stop)return bus;
  let g=frame(first/sr),phase=0,skew=0,jitter=0,shimmer=0,prev=0,dc=0;
  let x=grains.slice(),y=grains.slice(),z=grains.slice(),count=harmonics(g,x,grains,color);
  let level=0,lastKey='s',odd=1;
  for(let i=first;i<stop;){
    const h=frame((i+48)/sr),F=g.F;
    const next=harmonics(h,y,grains,color),n=max(count,next);
    for(let k=2;k<=2*n+1;k++)z[k]=(y[k]-x[k])/48;
    for(let k=0;k<5;k++){
      wind[k].tune(F[k],broad[k]);
    }
    wind[5].tune(F[4]*1.52,broad[5]);
    const key=g.key||h.key||lastKey,spec=noise[key];
    lastKey=key;
    for(let k=0;k<3;k++)teeth[k].tune(spec[1+2*k]*g.size,spec[2+2*k]);
    for(let j=0;j<48&&i<stop;i++,j++){
      const f=j/48;
      const frequency=mix(g.frequency,h.frequency,f);
      phase+=frequency*(1+jitter)/sr;
      if(phase>=1){
        phase--;odd=-odd;
        jitter=(.020*g.texture+.127*g.creak)*rolls()+.071*odd*g.creak;
        shimmer=(.082*g.texture+.26*g.creak)*rolls()-.32*odd*g.creak;
        skew=rolls()*(.078*g.texture+.12*g.creak);
      }
      level+=.023*(shimmer-level);
      const a=cos(TAU*phase),b=sin(TAU*phase);
      let re=1,im=0,value=0;
      for(let k=2;k<=2*n;k+=2){
        const d=re*a-im*b;im=re*b+im*a;re=d;
        value+=re*x[k]-im*x[k+1];x[k]+=z[k];x[k+1]+=z[k+1];
      }
      const glottal=value*(1+level);
      const aperture=sin(PI*clamp(phase/(.89-.32*g.closure+.33*skew)))**2;
      const w=breath();
      const turbulence=.52*wind[0].pass(w)+.82*wind[1].pass(w)
        +.71*wind[2].pass(w)+.46*wind[3].pass(w)
        +.37*wind[4].pass(w)+.24*wind[5].pass(w);
      const windAmp=(.0105*g.softness*(.23+1.48*aperture)+.0096*mix(g.air,h.air,f)
        +.0043*g.breath)*(1-.68*g.nose);
      const r=fric(),v=fric();
      const hiss=.65*teeth[0].pass(r)+.81*teeth[1].pass(v)
        +.69*teeth[2].pass(r);
      const wave=glottal+windAmp*turbulence+spec[0]*mix(g.jet,h.jet,f)*hiss*(.93+.17*g.effort);
      dc=.995*dc+wave-prev;prev=wave;
      out[i]=Math.tanh(4.1*dc)/4.1;
    }
    g=h;count=next;[x,y]=[y,x];
  }
  bus[1].set(out);
  return bus;
}
module.exports={perform};

return module.exports})();
bundle[49]=(()=>{const module={exports:{}};
// One monophonic rhythmic speech part. It can share the score's tempo map,
// seeded event edits, automation, mixer and offline score packer.
'use strict';
const {glides,lengths,weak,parse}=bundle[50];
const {perform}=bundle[51];

const clamp=(x,lo,hi)=>Math.max(lo,Math.min(hi,x));
function check(x,label,lo=-Infinity,hi=Infinity){
  if(!Number.isFinite(x)||x<lo||x>hi)throw Error('Rap '+label+' must be in '+lo+'…'+hi);
  return x;
}
function events(lines){
  if(!Array.isArray(lines)||!lines.length)throw Error('Rap needs at least one line');
  const out=[];
  for(const line of lines){
    if(!line||typeof line.words!=='string')throw Error('Rap needs words in each line');
    const {words,flow,stress,bend,cadence='fall',shift=0}=line;
    let at=check(line.at,'starting beat');
    const tokens=words.replace(/[’]/g,"'").match(/[A-Za-z0-9]+(?:'[A-Za-z0-9]+)*/g)??[];
    if(!tokens.length||!Array.isArray(flow)||flow.length!==tokens.length)
      throw Error('One flow duration per syllable for "'+words+'" ('+tokens.length+' expected)');
    for(const values of [stress,bend])if(values!=null&&(!Array.isArray(values)||values.length!==tokens.length))
      throw Error('Use one stress or bend value per syllable of "'+words+'"');
    if(!['fall','rise','hang','cut'].includes(cadence))throw Error('Choose fall, rise, hang or cut');
    const count=tokens.length;
    for(let i=0;i<count;i++){
      const token=tokens[i],word=token.toLowerCase(),accent=token===token.toUpperCase();
      const weight=check(stress?.[i]??(accent?.94:weak.has(word)?.22:.58),'stress',0,1);
      const d=check(flow[i],'flow duration',.001);
      const pitch=48+check(shift,'shift',-18,18)+check(bend?.[i]??0,'bend',-18,18);
      const options={word,position:i,count,cadence};
      if(line.offset!=null)options.offset=check(line.offset,'offset',-.4,.4);
      if(line.inhale!=null&&i===0)options.inhale=check(line.inhale,'inhale',0,1);
      if(line.drive!=null)options.drive=check(line.drive,'drive',0,1);
      if(line.consonants!=null)options.consonants=check(line.consonants,'consonants',0,2);
      if(line.stretch!=null)options.stretch=check(line.stretch,'stretch',.4,4);
      out.push([at,pitch,d,weight||.001,options]);
      at+=d;
    }
  }
  return out;
}
function track({lines,params={},lexicon=params.lexicon??{},...mix}){
  if(!lexicon||typeof lexicon!=='object'||Array.isArray(lexicon))
    throw Error('Rap lexicon should map a token to a pronunciation');
  return {preset:'vocal',...mix,instrument:module.exports,events:events(lines),params:{...params,lexicon}};
}
const nasal=c=>c==='n'||c==='m'||c==='ng';
const stop=c=>/^(?:[bdgktp]|ch|j|flap)$/.test(c);
const liquid=c=>/^[lrwy]$/.test(c);
const voiced=c=>/^(?:[bdgmnlrwyvzj]|dh|ng|zh|flap)$/.test(c);
function consonants(s,seq,onset,rand){
  return seq.map((key,j)=>{
    const cluster=seq.length>1,plosive=stop(key),end=!onset;
    const len=.001*lengths[key]*(cluster?.79:1)*(end&&!s.final?.86:1)*
      (.86+.24*s.stress+.087*rand())*s.articulation;
    return {key,len,onset,stop:plosive,voiced:voiced(key),liquid:liquid(key),nasal:nasal(key),
      afterS:j>0&&seq[j-1]==='s',strength:(.9+.18*rand())*(onset?1:.91)};
  });
}
const span=cs=>cs.reduce((v,c)=>v+c.len,0);
function scale(cs,f){for(const c of cs)c.len*=f}
function plan(events,I,{params={},seed=731}={}){
  const S=[],phones=[],breaths=[];
  for(const e of events){
    const {word,position,count,cadence}=e;
    if(!word||typeof word!=='string')throw Error('Use Rap.events(lines) for this instrument');
    check(e.pitch,'event pitch',0,127);
    check(e.t,'event time',0);check(e.dur,'event duration',0);
    const stress=check(e.velocity,'stress',0,1), first=position===0, final=position===count-1;
    const rand=I.noise((e.seed??seed)^0x879ab513);
    const base=check(e.base??params.base??119,'base Hz',65,285);
    const flex=check(e.flex??params.flex??.86,'flex',0,1);
    const start=e.t+flex*clamp(.008*rand()+.006*(stress-.55),-.1*e.dur,.1*e.dur);
    const {head,vowel,tail}=parse(word,stress,e.lexicon??params.lexicon,I.words);
    const phase=count>1?position/(count-1):.5;
    const s={word,first,final,phase,cadence,stress,at:e.t,start,span:e.dur,head,vowel,tail,
      pitch:69+12*Math.log2(base/440)+(e.pitch-48),
      drive:check(e.drive??params.drive??.64,'drive',0,1),
      stretch:check(e.stretch??params.stretch??1,'stretch',.4,4),
      range:check(e.range??params.range??1,'range',0,2),
      articulation:check(e.articulation??params.articulation??1,'articulation',.45,1.7),
      size:check(e.size??params.size??1,'size',.75,1.32),
      consonants:check(e.consonants??params.consonants??1,'consonants',0,2),
      grain:check(e.grain??params.grain??.56,'grain',0,1),
      air:check(e.air??params.air??.46,'air',0,1),
      inhale:check(e.inhale??params.inhale??0,'inhale',0,1),
      tone:rand(),lean:rand(),crest:rand(),jaw:rand(),timing:rand()};
    if(S.length&&e.t-S.at(-1).at<.066-1e-9)throw Error('Rap needs at least 66 ms between syllables at '+word);
    if(e.dur<.066-1e-9)throw Error('Rap syllable under 66 ms at '+word);
    S.push(s);
  }
  // Between two vowels a single alveolar stop can come out as a short tap.
  // Combine identical consonants across a tight join to avoid a double release.
  for(let i=0;i<S.length;i++){
    const a=S[i],b=S[i+1],rand=I.noise((events[i].seed??seed)^0x557910d2);
    if(b&&!a.final&&b.start-a.start<.35){
      if(a.tail.length&&a.tail.at(-1)===b.head[0])a.tail.pop();
      if(a.tail.at(-1)==='t'&&b.head[0]==='th')a.closeT=true;
      if(!b.head.length&&a.tail.length===1&&/^[td]$/.test(a.tail[0])&&b.stress<.48&&a.stress>.4)
        a.tail[0]='flap';
      if(a.tail.length>1&&/^[td]$/.test(a.tail.at(-1))&&stop(b.head[0]))a.tail.pop();
    }
    a.onset=consonants(a,a.head,true,rand);a.coda=consonants(a,a.tail,false,rand);
    if(a.closeT){a.coda.at(-1).len*=.52;a.coda.at(-1).strength*=.25}
    // A leading fricative takes room before the grid. A leading stop releases
    // nearer the pulse. Give both the option to pull the vowel slightly late.
    a.start+=Math.min(.045,span(a.onset)*.38,a.span*.15);
  }
  for(let i=0;i<S.length;i++){
    const a=S[i],b=S[i+1];
    const interval=b?b.start-a.start:Infinity;
    const budget=Math.min(a.span,interval);
    const combined=span(a.coda)+(b?span(b.onset):0);
    const minV=Math.min(.54*budget,.045+.039*a.stress+(glides[a.vowel]?.014:0));
    if(combined>interval-minV){
      const squeeze=clamp((interval-minV)/combined,.03,1);
      scale(a.coda,squeeze);scale(b.onset,squeeze);
    }
    const boundary=Math.min(a.at+a.span,b?b.start-span(b.onset):Infinity);
    const allowance=boundary-a.start;
    if(span(a.coda)>Math.max(0,allowance-minV))
      scale(a.coda,clamp((allowance-minV)/span(a.coda),.08,1));
    const maxV=(.081+.128*a.stress+(glides[a.vowel]?.052:0)+
      (a.final?.073:0)+.023*a.timing)*(a.final&&a.cadence==='cut'?.72:1)*a.stretch;
    const free=allowance-span(a.coda);
    let len=Math.min(maxV,free);
    if(!a.final&&free-maxV<.062)len=free;
    if(a.final&&a.cadence==='cut')len*=.82;
    if(!(len>.012))throw Error('Insufficient room for '+a.word+' at '+a.at.toFixed(3)+' s');
    a.begin=a.start-span(a.onset);a.end=a.start+len;a.stop=a.end+span(a.coda);
    if(a.begin<0)throw Error('Increase lead to include consonants before '+a.word);
    const prev=S[i-1],space=a.begin-(prev?.stop??0);
    if(a.first&&a.inhale&&space>.088){
      const dur=Math.min(space-.024,.134+.127*a.inhale);
      breaths.push({begin:a.begin-.018-dur,end:a.begin-.018,level:a.inhale});
    }
    a.link=!!prev&&space<.052;
    if(prev)prev.linkOut=a.link;
    function emit(cs,at){
      for(const c of cs){
        phones.push({...c,start:at,end:at+c.len,syllable:i});
        at+=c.len;
      }
    }
    emit(a.onset,a.begin);
    phones.push({key:a.vowel,vowel:true,start:a.start,end:a.end,syllable:i});
    emit(a.coda,a.end);
  }
  return {syllables:S,phones,breaths};
}
function play(events,I,context={}){
  const p=plan(events,I,context);
  const duration=context.duration??((p.syllables.at(-1)?.stop??0)+.22);
  check(duration,'duration',0);
  return perform(p,I,{...context,duration,seed:check(context.seed??731,'seed')});
}
module.exports={name:'rap',events,track,plan,play};

return module.exports})();
bundle[52]=(()=>{const module={exports:{}};
// A free-time program is a normal studio score. One beat is one second.
// The audio itself can use any clock and can look forward as well as back.
'use strict';
function sound(seconds,tracks,options={}){
  if(!(Number.isFinite(seconds)&&seconds>0))throw Error('sound needs a duration in seconds');
  if(typeof tracks==='function')tracks={out:tracks};
  if(!tracks||typeof tracks!=='object'||Array.isArray(tracks))throw Error('sound needs tracks or a signal function');
  for(const key of ['bpm','tempo','lead','tail','end','tracks'])
    if(key in options)throw Error('sound sets '+key+' itself. Use a normal score for a beat clock.');
  return {...options,lead:0,tail:0,end:seconds,bpm:60,
    tracks:Object.fromEntries(Object.entries(tracks).map(([k,v])=>[k,typeof v==='function'?{signal:v}:v]))};
}
function validate(tracks,seconds){
  const byId=new Map(tracks.map(t=>[t.id,t]));
  const used=new Set(),visiting=new Set(),done=new Set();
  function visit(t){
    const {id,tr,kind}=t;
    if(tr.process!=null||tr.sidechain!=null){
      if(typeof tr.process!=='function')throw Error(id+' needs a process function to read a sidechain');
      const peers=tr.sidechain??[];
      if(!Array.isArray(peers)||peers.some(x=>typeof x!=='string'||!byId.has(x))||new Set(peers).size!==peers.length)
        throw Error(id+' sidechain must list distinct, existing tracks');
      for(const peer of peers)used.add(peer);
    }
    if(done.has(id))return;
    if(visiting.has(id))throw Error('Cycle in signal inputs at '+id+'. Put feedback inside one signal function.');
    visiting.add(id);
    if(kind==='signal'){
      const names=tr.from??[];
      if(!Array.isArray(names)||names.some(x=>typeof x!=='string')||new Set(names).size!==names.length)
        throw Error(id+' needs a list of distinct source tracks in from');
      for(const name of names){
        if(!byId.has(name))throw Error(id+' reads unknown signal input '+name);
        used.add(name);visit(byId.get(name));
      }
      const marks=tr.marks??[];
      if(!Array.isArray(marks)||marks.some(x=>!Array.isArray(x)||x.length!==3||
        !Number.isFinite(x[0])||!Number.isFinite(x[1])||x[0]<0||x[0]>=x[1]||x[1]>seconds+1e-8||
        typeof x[2]!=='string'||!x[2].trim()))throw Error(id+' marks need [startSecond, endSecond, label] inside the piece');
    }
    visiting.delete(id);done.add(id);
  }
  tracks.forEach(visit);
  return {used,byId};
}
function run(track,plan,input,I,seed){
  const {tr,id}=track,{duration,time,beatAt}=plan;
  const frames=I.sec(duration),noise=I.noise(seed);
  const inputs=Object.fromEntries((tr.from??[]).map(name=>[name,input(name)]));
  const value=tr.signal({frames,sr:I.SR,duration,time,beatAt,seed,noise,
    random:()=>.5+.5*noise(),params:tr.params??{},inputs,I,mono:()=>I.samples(duration),stereo:()=>I.stereo(duration)});
  const bus=Array.isArray(value)?value:[value];
  if(![1,2].includes(bus.length)||bus.some(a=>!(a instanceof Float32Array||a instanceof Float64Array)||a.length!==frames))
    throw Error(id+' must return one or two channels of '+frames+' floating-point samples');
  // Never return writable buffers owned by the program to the mixing pass.
  return [Float64Array.from(bus[0]),Float64Array.from(bus.at(-1))];
}
// Sidechains always read pre-strip, pre-process samples. Two inserts may
// consult one another without making a cycle in the generating functions.
function insert(track,bus,plan,input,I,seed){
  const {id,tr}=track;
  if(!tr.process)return bus;
  const {time,beatAt,duration}=plan;
  const inputs=Object.fromEntries((tr.sidechain??[]).map(k=>[k,input(k)]));
  const frames=bus[0].length,noise=I.noise(seed);
  const value=tr.process({bus,inputs,frames,sr:I.SR,duration,time,beatAt,noise,seed,
    random:()=>.5+.5*noise(),params:tr.params??{},I});
  if(!Array.isArray(value)||value.length!==2||[0,1].some(k=>{
    const a=value[k];return !(a instanceof Float32Array||a instanceof Float64Array)||a.length!==frames;
  }))throw Error(id+' process must return two channels of '+frames+' floating-point samples');
  return [Float64Array.from(value[0]),Float64Array.from(value[1])];
}
module.exports={sound,validate,run,insert};

return module.exports})();
bundle[53]=(()=>{const module={exports:{}};
'use strict';
// Read the same function of a turn at musical or audio rates. The table bank
// is built entirely from the supplied code or knots, in memory, on each load.
const wrap=x=>x-Math.floor(x);
const smooth=x=>x*x*(3-2*x);
function finite(x,label){
  if(!Number.isFinite(x))throw RangeError(label+' must be finite');
  return x;
}
function curve(points,{loop=false,linear=false}={}){
  if(!Array.isArray(points)||!points.length)throw Error('Give [position, value] points');
  const rows=[];
  for(const p of points){
    if(!Array.isArray(p)||p.length!==2)throw Error('Expected [position, value]');
    const t=finite(p[0],'Position'),y=finite(p[1],'Value');
    if(loop&&(t<0||t>1))throw RangeError('Cycle positions are in [0, 1]');
    if(rows.length&&rows.at(-1)[0]>=t)throw Error('Positions must increase');
    rows.push([t,y]);
  }
  if(loop){
    const [a,b]=rows[0],[z,w]=rows.at(-1);
    if(a===0&&z===1){
      if(b!==w)throw Error('The ends of a cycle must meet');
    }else{
      rows.unshift([z-1,w]);
      rows.push([a+1,b]);
    }
  }
  const last=rows.length-1;
  return t=>{
    finite(t,'Position');
    if(loop)t=wrap(t);
    if(t<=rows[0][0])return rows[0][1];
    if(t>=rows[last][0])return rows[last][1];
    let a=0,b=last;
    while(b-a>1){
      const m=(a+b)>>1;
      if(t<rows[m][0])b=m;else a=m;
    }
    const u=(t-rows[a][0])/(rows[b][0]-rows[a][0]);
    return rows[a][1]+(linear?u:smooth(u))*(rows[b][1]-rows[a][1]);
  };
}

// In-place radix-2 Fourier transform. Both signs are unnormalised. Used only
// while compiling the cycle, never in the sample loop.
function fft(x,y,sign){
  const n=x.length;
  for(let i=1,j=0;i<n;i++){
    let k=n>>1;
    while(j&k){j^=k;k>>=1}
    j^=k;
    if(i<j){
      const a=x[i],b=y[i];
      x[i]=x[j];y[i]=y[j];x[j]=a;y[j]=b;
    }
  }
  for(let m=1;m<n;m*=2){
    for(let k=0;k<m;k++){
      const theta=sign*Math.PI*k/m,c=Math.cos(theta),s=Math.sin(theta);
      for(let i=k;i<n;i+=2*m){
        const j=i+m,r=c*x[j]-s*y[j],q=c*y[j]+s*x[j];
        x[j]=x[i]-r;y[j]=y[i]-q;
        x[i]+=r;y[i]+=q;
      }
    }
  }
}
function table(real,imag,h){
  // At least 32 table points per period of the highest retained harmonic.
  const n=real.length,m=Math.max(128,2**Math.ceil(Math.log2(h*32)));
  const x=new Float64Array(m),y=new Float64Array(m);
  x[0]=real[0]/n;
  for(let k=1;k<=h;k++){
    x[k]=x[m-k]=real[k]/n;
    y[k]=imag[k]/n;y[m-k]=-y[k];
  }
  fft(x,y,1);
  return x;
}
function sample(row,p){
  const mask=row.length-1,x=p*row.length,i=Math.floor(x),u=x-i;
  const a=row[(i-1)&mask],b=row[i&mask],c=row[(i+1)&mask],d=row[(i+2)&mask];
  // Four-point Lagrange interpolation, periodic at the seam.
  return b+.5*u*((c-a)+u*(a-2*b+c)+(u*u-1)*(d-3*c+3*b-a)/3);
}
function cycle(source,{frames=[],center=false,linear=false,size=2048,sampleRate=48000}={}){
  if(!Number.isInteger(size)||size<32||size>16384||(size&(size-1)))
    throw RangeError('Use a power of two from 32 through 16384 for size');
  if(!(finite(sampleRate,'Sample rate')>0))throw RangeError('Use a positive sample rate');
  if(!Array.isArray(frames))throw TypeError('Frames should be a list of functions or curves');
  // Levels have 1, 2, 3, 4, 6, 8, 12, ... harmonics. Crossfade to a
  // narrower level *before* the outgoing top harmonic hits 0.46 cycles/sample.
  const limits=[1,2,3],fade=[],max=size/2-1;
  for(let h=4;h<=max;h*=2)limits.push(h,h*1.5);
  limits.push(max);
  const stop=limits.map(h=>.46*sampleRate/h);
  for(let j=0;j<stop.length;j++)fade.push(Math.max(stop[j+1]||0,.8*stop[j]));
  const bank=[source,...frames].map(src=>{
    const f=typeof src==='function'?src:curve(src,{loop:true,linear});
    const x=new Float64Array(size),y=new Float64Array(size);
    for(let i=0;i<size;i++)x[i]=finite(f(i/size),'Value at turn '+i+'/'+size);
    fft(x,y,-1);
    if(center)x[0]=0;
    return {dc:x[0]/size,rows:limits.map(h=>table(x,y,h))};
  });
  function read(v,p,j,blend){
    if(j<0)return v.dc;
    const x=sample(v.rows[j],p);
    if(!blend)return x;
    return x+blend*((j?sample(v.rows[j-1],p):v.dc)-x);
  }
  function at(phase,hz=0,morph=0){
    const p=wrap(finite(phase,'Phase')),f=Math.abs(finite(hz,'Rate in Hz'));
    const m=Math.max(0,Math.min(1,finite(morph,'Morph')))*(bank.length-1);
    let j=-1,b=stop.length;
    while(b-j>1){
      const k=(b+j)>>1;
      if(f<stop[k])j=k;else b=k;
    }
    const fadeOut=j>=0&&f>fade[j]?smooth((f-fade[j])/(stop[j]-fade[j])):0;
    const i=Math.floor(m),v=read(bank[i],p,j,fadeOut);
    return m===i?v:v+(m-i)*(read(bank[i+1],p,j,fadeOut)-v);
  }
  function osc(start=0){
    let p=wrap(finite(start,'Start'));
    function next(hz,morph=0){
      const x=at(p,finite(hz,'Rate in Hz'),morph);
      p=wrap(p+hz/sampleRate);
      return x;
    }
    next.reset=(position=start)=>{p=wrap(finite(position,'Start'))};
    Object.defineProperty(next,'phase',{get:()=>p});
    return next;
  }
  return Object.freeze({at,osc,sampleRate});
}
module.exports={cycle,curve};

return module.exports})();
bundle[55]=(()=>{const module={exports:{}};
'use strict';
const hop=96;
const clip=x=>Math.min(1,Math.max(0,x));
function detect(bus){
  const [L,R=L]=bus,n=L.length;
  // 8 kHz, roll off the changing noise at the top. A highpass rejects DC.
  const x=new Float64Array(Math.ceil(n/6));
  let a=0,b=0,c=0,d=0;
  for(let i=0;i<n;i++){
    const v=(L[i]+R[i])*.5;
    a+=.009*(v-a);b+=.176*(v-a-b);c+=.176*(b-c);d+=.176*(c-d);
    if(i%6===0)x[i/6]=d;
  }
  const count=Math.ceil(n/hop)+1;
  const pitch=new Float64Array(count),trust=new Float64Array(count);
  // Use normalized correlation between samples placed symmetrically
  // about each observation. Prefer the shortest clear repetition.
  const cor=new Float64Array(152);
  for(let j=0;j<count;j++){
    const center=j*16;
    let lag=0,best=.48,peak=0;
    for(let k=6;k<cor.length;k++){
      let u=0,w=1e-20;
      const begin=Math.max(0,center-(k>>1)-52),end=Math.min(x.length-k,center-(k>>1)+52);
      for(let i=begin;i<end;i++){
        const a=x[i],b=x[i+k];
        u+=2*a*b;w+=a*a+b*b;
      }
      cor[k]=u/w;
      if(k<8)continue;
      const left=cor[k-2],middle=cor[k-1],right=cor[k];
      if(middle<right||middle<=left)continue;
      // Compare the interpolated maxima too. At high pitches the
      // closest integer lag can otherwise favor a later repetition.
      const sub=.5*(left-right)/(left-2*middle+right);
      const fitted=clip(middle+.25*(right-left)*sub),period=k-1+sub;
      const score=fitted-.0014*period;
      if(score>best){lag=period;best=score;peak=fitted}
    }
    if(lag){
      pitch[j]=8000/lag;
      trust[j]=clip((peak-.55)/.41);
    }
  }
  const hz=new Float64Array(count),mask=new Float64Array(count);
  for(let j=0;j<count;j++){
    let f=0,u=0,t=0;
    for(let k=Math.max(0,j-4);k<=Math.min(count-1,j+4);k++){
      const w=5-Math.abs(k-j);
      t+=w;
      if(trust[j]&&Math.abs(pitch[k]/pitch[j]-1)>.085)continue;
      f+=w*trust[k]*pitch[k];u+=w*trust[k];
    }
    hz[j]=u?f/u:220;
    mask[j]=u/t;
  }
  return {hz,mask,hop};
}
module.exports={detect};

return module.exports})();
bundle[56]=(()=>{const module={exports:{}};
'use strict';
const tau=2*Math.PI,N=40;
const states=()=>new Float64Array(N+1);
const clip=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
module.exports=function modes(s,random,sides){
 const edge=.76*s.damping,bloom=.73*s.bloom;
 const shape=states(),slope=states(),rough=states(),gate=states(),temperature=states(),noiseR=states(),noiseI=states();
 const memory=Array.from({length:sides},()=>({a:states(),b:states(),c:states(),d:states()}));
 const state=Array.from({length:sides},()=>({a:states(),b:states()}));
 const ar=(x,t)=>x*t+random()*Math.sqrt(1-t*t);
 for(let k=1;k<=N;k++){shape[k]=random();slope[k]=random();rough[k]=random()}
 let previous=0;
 let phi=0,forceRate=0,home=0,last=0,rest=0,torque=0,draw=0,turn=0,swirl=0,pressure=0,contact=0,grab=0,core=0,slow=0,grainy=0;
 return (f,confidence,amp,total,K,part)=>{
   // Clear a mode that moves beyond the working band on a pitch jump.
   for(let k=K+1;k<=previous;k++){
     for(const p of memory)p.a[k]=p.b[k]=p.c[k]=p.d[k]=0;
     temperature[k]=0;
   }
   previous=K;
   const dt=.5/f;
   const change=Math.abs(Math.log(f/(last||f)))/dt;
   const drive=clip((total-rest)/(total+rest+1e-9),-.9,.9);
   rest+=(total-rest)*(1-Math.exp(-dt/.069));
   const hit=clip((change-.74)/6+Math.abs(drive)*.8+1-confidence);
   turn=Math.max(turn*Math.exp(-dt/.083),hit);
   grab+=(turn-grab)*(1-Math.exp(-dt/.012));
   draw=ar(draw,Math.exp(-dt/.094));pressure=ar(pressure,Math.exp(-dt/.18));
   swirl=ar(swirl,Math.exp(-dt/.035));grainy=ar(grainy,Math.exp(-dt/.003));
   torque+=(draw-torque)*(1-Math.exp(-dt/.044));
   contact+=(pressure-contact)*(1-Math.exp(-dt/.073));
   const glide=clip(Math.log((core||f)/f),-.028,.028);
   core=f*Math.exp(glide*Math.exp(-dt/.11));
   // Finite mass of the actuator at a moving pitch. The color and
   // amplitude react to the same hand as this small phase excursion.
   const departure=clip(glide*41,-1,1);
   home+=(departure-home)*(1-Math.exp(-dt/.083));
   const gesture=5.7*torque+2.6*draw+2.74*swirl-.86*pressure-6.6*grab-12*departure+8.5*home+5.4*drive;
   forceRate+=(gesture-forceRate)*(1-Math.exp(-dt/.016));
   phi=phi*Math.exp(-dt*(6.3+turn*4.5+35*(1-confidence)))+Math.PI*forceRate*.00057762;
   const liftPhase=.71*s.motion*1.45*Math.tanh(phi/1.45);
   const hold=clip(.6+.23*torque+.11*contact+.41*drive-.26*grab);
   const angle=.13+.023*torque+.003*swirl+.016*contact+.028*grab;
   let high=0,even=0,odd=0;
   const inverse=1/(total+1e-13);
   for(let k=2;k<=K;k++){
     const power=(amp[k]*inverse)**2;
     high+=power*clip((k*f-430)/990);
     if(k%2)odd+=power;else even+=power;
   }
   // Suppress a persistent ridge according to its share of the note.
   // Transfer some load to the lower modes. A dark tone can instead
   // drive a small upper pulse. Respect a weak even series on a reed.
   const bright=clip((Math.sqrt(high)-.19)/.41);
   slow+=(bright-slow)*(1-Math.exp(-dt/.032));
   const burn=slow*.51+bright*.49;
   // A rounded wind tone loses its center quickly if its quieter upper
   // components move as much as those of a strident, rich source.
   const grain=(.78+.49*burn)*s.grain,motion=(.59+.35*burn)*s.motion;
   const fullness=clip(even/(even+odd+.005)*2.23);
   const budget=edge*burn;
   const force=Math.sqrt(budget)*.62*fullness;
   const amount=(1-grab*.54);
   const lift=clip((.47-Math.sqrt(high))/.24);
   const coil=bloom*fullness*lift*(.23+.37*hold+.54*grab+.21*turn+.11*grainy);
   const halo=.98+.7*(.45*hold-.14+.26*turn+.14*torque+.082*swirl);
   for(const {a,b} of part){
     // Store phase and strength in the unused zero-order slot.
     a[0]=Math.atan2(b[1],a[1]);b[0]=Math.sqrt(a[1]*a[1]+b[1]*b[1]);
   }
   let updated=0;
   for(let k=1;k<=K;k++){
     const hz=k*f,freq=hz*.001;
     const h=1-Math.exp(-.42*(k-1)),height=1-Math.exp(-.00089*Math.max(0,hz-310));
     const A=amp[k]*inverse;
     const target=(1.03+.23*hold)/k**.985;
     const excess=(A/target)**2;
     temperature[k]+=(excess-temperature[k])*(1-Math.exp(-dt/.037));
     const stress=clip((temperature[k]-.36)/2.5);
     const q=.65*excess+.35*temperature[k];
     const damp=budget*clip((k-1)/3)*(.58*height+.15*h+.45*Math.log1p(q));
     const open=(1-burn)*h*(.34+.21*hold);
     const stand=force*(k===1?.23:k===2?.31:k===3?.042:0);
     const equilibrium=Math.exp(open+stand-damp);
     const radius=Math.exp(-dt/(.044+.039*(shape[k]+1.76)));
     rough[k]=ar(rough[k],radius);
     gate[k]+=(rough[k]-gate[k])*(1-Math.exp(-dt/.024));
     const r=.29*gate[k]+.19*contact+.28*drive+.16*grab;
     const ph=tau*k*angle+.61*shape[k];
     const move=motion*(.14+.77*h)*(r+.26*Math.cos(ph)+.18*Math.cos(ph*2.16));
     const wobble=motion*k*.024*(swirl*.51+draw*.46+pressure*.34);
     const angular=motion*(.07+.59*h)*(.54*gate[k]+.33*Math.sin(ph)+.43*shape[k])+wobble;
     const scale=equilibrium*Math.exp(clip(move,-1.1,.72));
     const broad=(.012+.096*h+.17*height+.061*stress)*(1+.81*grab)*grain;
     const slip=Math.exp(-dt*tau*(1.1+8.2*h+20*height)*(1+.41*grab));
     noiseR[k]=ar(noiseR[k],slip);noiseI[k]=ar(noiseI[k],slip);
     const x0=scale*(Math.cos(angular)+broad*noiseR[k]*.65);
     const y0=scale*(Math.sin(angular)+broad*noiseI[k]*.76+broad*grainy*.44);
     const angleShift=k*liftPhase;
     const x=x0*Math.cos(angleShift)-y0*Math.sin(angleShift);
     const y=y0*Math.cos(angleShift)+x0*Math.sin(angleShift);
     // Two close modes follow a common movement. The first is the contact
     // under load. Its partner opens during slides and split attacks.
     const left=(1+.18*slope[k])*(.021+.022/(1+freq*freq))/(1+3*hit);
     const right=(1+.22*shape[k])*(.008+.015/(1+freq))/(1+2*hit);
     const offset=(.0042*shape[k]+.0018*torque+.0018*gate[k]+.006*force*stress);
     const moment=tau*dt*hz;
     const rot=clip((offset+.8*glide)*moment,-1.59,1.59);
     const spin=clip((-.93*offset+.33*glide+.0037*slope[k])*moment,-1.59,1.59);
     const t=Math.exp(-dt/left),u=Math.exp(-dt/right);
     const c=t*Math.cos(rot),d=t*Math.sin(rot),e=u*Math.cos(spin),g=u*Math.sin(spin);
     const share=clip(.66*(.58+.29*h)*(.93-.31*grab),0,.94);
     for(let j=0;j<sides;j++){
       const {a,b}=part[j],m=memory[j];
       let v=a[k],w=b[k];
       if(k===2&&force>.05){
         const strength=b[0];
         const step=.92*contact-.34;
         const push=.39*force*clip(1-A/.43)*amount/(strength+1e-12);
         const p=push*(a[1]*a[1]-b[1]*b[1]),q=push*2*a[1]*b[1];
         v+=p*Math.cos(step)-q*Math.sin(step);
         w+=p*Math.sin(step)+q*Math.cos(step);
       }
       if(k>=3&&k<18&&coil>0){
         const knee=Math.max(.42,halo);
         const tilt=.57*(k-3)/knee;
         const radial=(.14+.135*Math.exp(-.5*((k-5.6*knee)/1.7)**2))/(1+tilt**1.39);
         const load=clip(coil*(1-.32*gate[k]),0,1.3);
         const source=b[0]*radial*load*(.79+.21*Math.cos(ph+.42*contact))/(1+A*6.1);
         const q=k*(a[0]+.29*torque+.14*contact+.32*grab+.038*swirl)+1.57+.57*shape[k]+.74*gate[k];
         v+=source*Math.cos(q);
         w+=source*Math.sin(q);
       }
       const p=m.a[k],q=m.b[k],r=m.c[k],im=m.d[k];
       const al=m.a[k]=p*c-q*d+(1-t)*v;
       const bl=m.b[k]=p*d+q*c+(1-t)*w;
       const rightA=m.c[k]=r*e-im*g+(1-u)*v;
       const br=m.d[k]=r*g+im*e+(1-u)*w;
       const vx=v+share*(.59*al+.41*rightA-v);
       const vy=w+share*(.59*bl+.41*br-w);
       const z=state[j];
       z.a[k]=vx*x-vy*y;
       z.b[k]=vx*y+vy*x;
       updated+=z.a[k]*z.a[k]+z.b[k]*z.b[k];
     }
   }
   last=f;
   // Normalize the coupled modes together, so a brightening mode spends
   // some of the energy of its neighbors. Keep the slower pressure curve.
   const norm=clip(total/Math.sqrt(updated/sides+1e-19),.59,1.93);
   const dynamic=1+(.043*contact+.037*torque+.041*drive-.21*grab);
   for(let j=0;j<sides;j++){
     const a=state[j],b=part[j];
     for(let k=1;k<=K;k++){
       b.a[k]=a.a[k]*norm*dynamic-b.a[k];
       b.b[k]=a.b[k]*norm*dynamic-b.b[k];
     }
   }
 };
};

return module.exports})();
bundle[57]=(()=>{const module={exports:{}};
'use strict';
const sr=48000,tau=2*Math.PI;
const clip=(x,a=0,b=1)=>Math.min(b,Math.max(a,x));
const vec=n=>new Float64Array(n);
function low(x,f){
 const y=vec(x.length),a=1-Math.exp(-tau*f/sr);
 let u=0,v=0;
 for(let i=0;i<x.length;i++){u+=a*(x[i]-u);v+=a*(u-v);y[i]=v}
 u=v=0;
 for(let i=x.length-1;i>=0;i--){u+=a*(y[i]-u);v+=a*(u-v);y[i]=v}
 return y;
}
// Short signed resonances excited by irregular contact impulses.
function response(y,rnd){
 const radiance=vec(y.length);
 for(const hz of [196,267,327,429,546,685,869,1086,1332,1521,1830,2124,2397,2678,3208,3598,4435,5173,6311,7829]){
   const f=hz*(1+rnd()*.067);
   const width=.025+.096*clip((hz-280)/5900);
   const w=tau*f/sr,a=.5*width*Math.sin(w),t=1/(1+a);
   const x=2*Math.cos(w)*t,z=(1-a)*t;
   const gain=a*t*(rnd()<0?1:-1)*(1+.25*rnd())/(1+(hz/4220)**2);
   let p=0,q=0;
   for(let i=2;i<y.length;i++){
     const h=x*p-z*q+gain*(y[i]-y[i-2]);
     q=p;p=h;radiance[i]+=h;
   }
 }
 return radiance;
}
// The texture can take away a lead's presence in an ensemble. Compare
// the two signals across a half-second, weighting the top slightly more.
// Return some lost level to the phrase, leaving the quick movement alone.
// Both channels follow the same gain. There is no output loudness target.
function support(source,bus,amount){
 const n=bus[0].length,step=480,count=Math.ceil(n/step)+1;
 function contour(rows){
   const p=vec(count);
   for(const row of rows){
     let low=0;
     for(let i=0;i<n;i++){
       low+=.176*(row[i]-low);
       const v=row[i]+.48*(row[i]-low);
       p[Math.floor(i/step)]+=v*v;
     }
   }
   return p;
 }
 const before=contour(source),after=contour(bus),gain=vec(count);
 for(let j=0;j<count;j++){
   let a=1e-13,b=1e-13;
   for(let k=Math.max(0,j-25);k<=Math.min(count-1,j+25);k++){
     const w=26-Math.abs(j-k);
     a+=before[k]*w;b+=after[k]*w;
   }
   gain[j]=1+.87*(clip(Math.sqrt(a/b),.75,1.46)-1);
 }
 for(let c=0;c<bus.length;c++){
   const x=source[c],y=bus[c];
   for(let i=0;i<n;i++){
     const j=Math.floor(i/step),g=gain[j]+(gain[j+1]-gain[j])*(i/step-j);
     y[i]=x[i]+amount*(y[i]*g-x[i]);
   }
 }
}
module.exports=function surface(source,bus,{hz,mask,hop},s,rnd){
 const cover=1.36*s.damping,skin=.89*s.grain;
 const n=bus[0].length,frames=hz.length;
 // Ahead of a change of note the period may be ambiguous. Track
 // excess energy continuously across the handoff, including the overlap.
 const links=bus.map(x=>[low(x,860),low(x,1930),low(x,6800)]);
 const channels=bus.map(()=>vec(frames));
 const lowE=vec(frames),midE=vec(frames),topE=vec(frames),airE=vec(frames),amp=vec(frames);
 for(let c=0;c<bus.length;c++){
   const [a,b,d]=links[c];
   for(let i=0;i<n;i++){
     const h=(i/hop)|0;
     lowE[h]+=a[i]*a[i];midE[h]+=(b[i]-a[i])**2;
     topE[h]+=(d[i]-b[i])**2;airE[h]+=(bus[c][i]-d[i])**2;
     amp[h]+=bus[c][i]*bus[c][i];channels[c][h]+=bus[c][i]*bus[c][i];
   }
 }
 const level=vec(frames),drive=vec(frames),weight=vec(frames);
 let slip=0,turn=0,old=0,air=0;
 for(let j=0;j<frames;j++){
   let bass=0,middle=0,high=0,hiss=0,energy=0,count=0,trust=0,shunt=0;
   for(let k=Math.max(0,j-14);k<=Math.min(frames-1,j+16);k++){
     trust=Math.max(trust,mask[k]*(1-.014*Math.abs(j-k)));
     if(mask[k]>.73&&k>0&&mask[k-1]>.73)shunt=Math.max(shunt,Math.abs(Math.log(hz[k]/hz[k-1])));
     const w=Math.max(0,6-Math.abs(j-k));
     bass+=w*lowE[k];middle+=w*midE[k];high+=w*topE[k];
     hiss+=w*airE[k];energy+=w*amp[k];count+=w;
   }
   const envelope=Math.sqrt(energy/(hop*count*bus.length));
   const certainty=clip((trust-.38)/.62);
   const tilted=Math.sqrt((high+.67*middle)/(bass+1e-12));
   // The fundamental itself reaches the middle band on high notes.
   const height=clip((hz[j]-265)/300);
   const ratio=clip((tilted-.17-.19*height)/(.47+.18*height));
   const rush=clip((hiss/(energy+1e-12)-.002)/.05);
   const hit=clip(shunt*31+.83*(1-mask[j])+1.5*Math.abs(envelope-old)/(old+envelope+1e-10));
   const tension=ratio*certainty*(1-.42*height)*(.44+.62*turn+.83*(1-mask[j]));
   old+=(envelope-old)*.092;
   turn=Math.max(turn*.984,hit);slip+=(turn-slip)*.23;
   air+=(tension-air)*(tension>air?.47:.048);
   weight[j]=air;
   level[j]=envelope*certainty;
   drive[j]=(.77+1.12*slip+.34*ratio+.6*air)*(1-.41*rush);
 }
 const grit=vec(n);
 let strain=0,heat=0,chip=0,phase=0;
 for(let i=0;i<n;i++){
   const j=(i/hop)|0,x=i/hop-j;
   const v=level[j]+(level[j+1]-level[j])*x;
   const flow=drive[j]+(drive[j+1]-drive[j])*x;
   const f=hz[j]+(hz[j+1]-hz[j])*x;
   const r=rnd(),impulse=rnd(),m=(bus[0][i]+bus.at(-1)[i])*.5;
   phase+=f/sr;if(phase>=1)phase-=1;
   const a=clip(Math.abs(m)/(v+1e-10),0,2);
   strain+=.0028*(r-strain);
   heat+=.012*(r-heat);
   const loosen=.35+.23*a*a+.39*(phase<.18);
   const contact=1+clip(4.6*strain+1.7*heat,-.68,.78);
   const collision=impulse>.93?1:impulse<-.93?-1:0;
   chip+=.36*((r*.55+1.11*collision)*contact*loosen-chip);
   grit[i]=v*flow*chip;
 }
 const extra=response(grit,rnd);
 for(let c=0;c<bus.length;c++){
   const [a,b,d]=links[c],y=bus[c];
   let gate=0,pan=1;
   const dry=source[c];
   for(let i=0;i<n;i++){
     const j=(i/hop)|0,x=i/hop-j;
     const tilt=cover*(weight[j]+(weight[j+1]-weight[j])*x);
     const tint=Math.exp(-1.71*tilt);
     const voiced=dry[i]!==0?1:0;
     gate+=(voiced-gate)*(voiced?.06:.02);
     const delta=(.074*tilt)*a[i] + (Math.sqrt(tint)-1)*(b[i]-a[i]) +(tint-1)*(d[i]-b[i]) + (.92*(tint-1))*(y[i]-d[i]);
     // Carry the existing pan into this common physical excitation.
     if(bus.length===2)pan+=.012*(Math.sqrt(2*channels[c][j]/(amp[j]+1e-18))-pan);
     const grain=skin*pan*(.175*extra[i]+.013*(grit[i]-.21*(grit[i-1]||0)));
     y[i]+=gate*(delta+grain);
   }
   // Do not fill written rests. Ignore isolated sample zero crossings.
   for(let i=0;i<n;){
     if(dry[i]!==0){i++;continue}
     const start=i;
     while(i<n&&dry[i]===0)i++;
     if(i-start>=48||start===0||i===n)y.fill(0,start,i);
   }
 }
 support(source,bus,s.amount);
};

return module.exports})();
bundle[54]=(()=>{const module={exports:{}};
'use strict';
// Offline processing for one melodic voice, before the room or any sends.
// The channels share one pitch clock, pressure path and contact excitation.
const {detect}=bundle[55];
const modes=bundle[56];
const surface=bundle[57];
const sr=48000,N=40,mask=2047;
const vec=n=>new Float64Array(n);
const controls={amount:1,motion:1,damping:1,grain:1,bloom:1,seed:42};
function settings(options){
  const s={...controls,...options};
  for(const [k,v] of Object.entries(s)){
    if(!Object.hasOwn(controls,k))throw new Error('Unknown texture control '+k);
    if(k==='seed'){
      if(!Number.isSafeInteger(v))throw RangeError('Use an integer seed');
    }else if(!Number.isFinite(v)||v<0||v>(k==='amount'?1:2))throw RangeError('Texture '+k+' out of range');
  }
  return s;
}
function stream(seed){
  let u=(seed^0x59a2055d)||1;
  return ()=>{
    u^=u<<13;u^=u>>>17;u^=u<<5;
    return 3.464101615*((u>>>0)/4294967296-.5);
  };
}
function project(bus,out,track,s){
  const {hz,mask:trust,hop}=track,n=bus[0].length;
  const bank=modes(s,stream(s.seed),bus.length);
  const part=bus.map(()=>({a:vec(N+1),b:vec(N+1)})),amp=vec(N+1);
  // A ring holds two periods even at the lowest detected pitch. Advance a
  // half-cycle at a time. Analysis and synthesis use the same changing phase.
  const odd=vec(2048),even=vec(2048),sin=vec(2048),cos=vec(2048),p=vec(2048),mid=vec(8);
  function frame(j,end){
    const i=mid[j&7],first=j<2?0:mid[(j-2)&7];
    const f=sr*p[i&mask],q=Math.floor(i/hop),w=i/hop-q;
    const win=j%2?odd:even,sign=j%4>1?-1:1;
    const confidence=trust[q]+(trust[q+1]-trust[q])*w;
    const K=Math.min(N,Math.floor(11000/f));
    amp.fill(0);
    for(let side=0;side<bus.length;side++){
      const {a,b}=part[side],x=bus[side];
      a.fill(0);b.fill(0);
      if(confidence<=.1)continue;
      for(let r=first;r<end;r++){
        const t=r&mask,X=cos[t],Y=sin[t],v=x[r]*(1+sign*win[t])*p[t];
        let c=X,d=Y;
        for(let k=1;k<=K;k++){
          a[k]+=v*c;b[k]+=v*d;
          const tmp=c*X-d*Y;d=d*X+c*Y;c=tmp;
        }
      }
      for(let k=1;k<=K;k++)amp[k]+=a[k]*a[k]+b[k]*b[k];
    }
    let power=0;
    for(let k=1;k<=K;k++){power+=amp[k];amp[k]=Math.sqrt(amp[k]/bus.length)}
    bank(f,confidence,amp,Math.sqrt(power/bus.length),K,part);
    if(confidence<=.1||!power)return;
    // Only overlap-add the change in the periodic part. The original
    // waveform still carries incidental breath, transients and release.
    const wet=.25*Math.min(1,(confidence-.1)/.85);
    for(let side=0;side<bus.length;side++){
      const {a,b}=part[side],y=out[side];
      for(let r=first;r<end;r++){
        const t=r&mask,X=cos[t],Y=sin[t];
        let c=X,d=Y,add=0;
        for(let k=1;k<=K;k++){
          add+=a[k]*c+b[k]*d;
          const tmp=c*X-d*Y;d=d*X+c*Y;c=tmp;
        }
        y[r]+=wet*add*(1+sign*win[t]);
      }
    }
  }
  let count=0,phase=0;
  for(let i=0;i<n;i++){
    const j=Math.floor(i/hop),t=i&mask;
    if(2*phase>=count){
      if(count>=2)frame(count-2,i);
      mid[count++&7]=i;
    }
    p[t]=(hz[j]+(hz[j+1]-hz[j])*(i/hop-j))/sr;
    odd[t]=Math.sin(Math.PI*phase);even[t]=Math.cos(Math.PI*phase);
    sin[t]=2*odd[t]*even[t];cos[t]=1-2*odd[t]*odd[t];
    phase+=p[t];
  }
  for(let j=Math.max(0,count-2);j<count;j++)frame(j,n);
}
function apply(source,options={}){
  const s=settings(options),multi=Array.isArray(source),bus=multi?source:[source];
  // A portable score can share typed arrays across separate JS contexts.
  const floating=x=>ArrayBuffer.isView(x)&&/^\[object Float(32|64)Array\]$/.test(Object.prototype.toString.call(x));
  if(![1,2].includes(bus.length)||bus.some(x=>!floating(x)||x.length!==bus[0].length))
    throw TypeError('Supply one or two matching floating point channels');
  const out=bus.map(x=>Float64Array.from(x));
  for(const x of out)for(let i=0;i<x.length;i++)if(!Number.isFinite(x[i]))throw Error('Nonfinite texture input');
  if(s.amount&&bus[0].length){
    const track=detect(bus);
    if(track.mask.some(v=>v>.1)){
      project(bus,out,track,s);
      surface(bus,out,track,s,stream(s.seed+7149));
    }
  }
  return multi?out:out[0];
}
function player(instrument,options={}){
  if(typeof instrument?.play!=='function')throw TypeError('Use a phrase player with play()');
  settings(options);
  return {...instrument,play(events,I,context={}){
    if(I.SR!==sr)throw RangeError('Texture expects 48 kHz');
    return apply(instrument.play(events,I,context),{seed:context.seed??42,...options});
  }};
}
module.exports={apply,player};

return module.exports})();
bundle[60]=(()=>{const module={exports:{}};
'use strict';
const sr=48000,tau=2*Math.PI;
const {sqrt,cos,sin,exp,tanh}=Math;
const frames=t=>Math.round(sr*t);
const rise=x=>x<=0?0:x>=1?1:x*x*(3-2*x);
const attack=(x,a,b)=>rise((x-a)/(b-a));
const slope=hz=>1-exp(-tau*hz/sr);
const read=(p,x)=>{
  const k=Math.floor(x),u=x-k;
  return (p[k]||0)*(1-u)+(p[k+1]||0)*u;
};
// Fixed-Q resonant filter with constant peak gain. Operates sample by sample.
function filter(hz,q=.707,mode='band'){
  const w=tau*hz/sr,c=cos(w),alpha=sin(w)/(q*2),norm=1/(1+alpha);
  const A=-2*c*norm,B=(1-alpha)*norm;
  let [a,b,d]=mode==='low'?[(1-c)*.5,1-c,(1-c)*.5]:
    mode==='high'?[(1+c)*.5,-1-c,(1+c)*.5]:[alpha,0,-alpha];
  a*=norm;b*=norm;d*=norm;
  let z1=0,z2=0;
  return x=>{
    const y=a*x+z1;
    z1=b*x-A*y+z2; z2=d*x-B*y;return y;
  };
}
function band(row,low=0,high=0){
  const hp=low?filter(low,.707,'high'):null,lp=high?filter(high,.707,'low'):null;
  for(let j=0;j<row.length;j++){
    const x=hp?hp(row[j]):row[j];
    row[j]=lp?lp(x):x;
  }
  return row;
}
// Bounces belong to the instrument, leaving room for a separate shared send.
// Scatter groups avoid a comb of fixed, equally spaced echoes.
function near(bus,I,seed,amount,stretch=1,low=150,high=4800){
  const r=I.noise(seed),[L,R]=bus,mono=Float64Array.from(L,(l,i)=>(l+R[i])*.5);
  band(mono,low,high);
  for(const [ms,g,pan] of [[3.6,.58,-.73],[6.4,.5,.81],[9.1,-.42,-.18],[14.6,.42,.6],
    [20.3,-.33,-.91],[27.5,.32,.37],[34.3,.25,-.46],[45.7,-.21,.94],[59.3,.17,-.65]]){
    for(let k=0;k<4;k++){
      const t=(ms+r()*(.25+.057*ms))*stretch*.001,p=pan*.87+r()*.12,
        amp=g*amount*(k===0?.71:r()*.68);
      I.add(L,mono,t+.00029*p,amp*sqrt(1-p));
      I.add(R,mono,t-.00029*p,amp*sqrt(1+p));
    }
  }
  return bus;
}
// Channel-linked slow transport error. Both the hand and the space behind it move.
// Filtered randomness adds non-cyclic high-frequency speed error to the two arcs.
function deck(bus,I,seed,{wander=1,drive=1.6,grit=.004,top=8900,cut=70}={}){
  const [L,R]=bus,r=I.noise(seed+51391),a=slope(10),b=slope(1.8);
  const p=tau*r(),q=tau*r();
  for(let c=0;c<2;c++){
    const x=bus[c],v=x.slice(),ch=I.noise(seed+157*c+26519),common=I.noise(seed+62931);
    const lp=filter(top,.66,'low'),hp=filter(cut,.71,'high'),air=filter(3700,.71,'high');
    let slow=0,slow2=0,flutter=0,servo=0,activity=0;
    for(let i=0;i<x.length;i++){
      const t=i/sr;
      slow+=b*(common()-slow);slow2+=b*(slow-slow2);flutter+=a*(ch()-flutter);
      const d=wander*(21*sin(tau*.46*t+p)+7.6*sin(tau*1.2*t+q)+2.45*sin(tau*3.75*t+q*.3)
        +23*flutter+650*slow2);
      const y=read(v,i-d);
      servo+=.004*(y-servo);activity+=.002*(Math.abs(y)-activity);
      const z=drive*(y+.15*servo);
      x[i]=hp(lp((tanh(.117+z)-.1164695)/drive+air(ch())*grit*activity));
    }
  }
  return bus;
}
module.exports={sr,tau,frames,rise,attack,slope,read,filter,band,near,deck};

return module.exports})();
bundle[59]=(()=>{const module={exports:{}};
'use strict';
const {sr,tau,frames,rise,attack,band,filter,near}=bundle[60];
// Brush several moving fibres with a common pressure. Microscopic contacts
// are coherent in time but heard through separate surfaces. The resonances
// inherit the pitch of the underlying gesture and the higher modes die away quickly.
function skin(e,I){
  const r=I.noise(e.seed+16371),v=e.velocity;
  const d=e.brush??.09,front=e.front??.012,tail=e.tail??.042,direction=e.direction??1;
  const f=I.hz(e.pitch),x=I.samples(d+front+tail);
  const hit=filter(1410+390*r(),1.3),wire=filter(4110+430*r(),1.65);
  const color=filter(6560+1300*r(),.74),edge=filter(8800+700*r(),1.13);
  const fibres=Array.from({length:8},(_,k)=>{
    const q=1+r()*.082;
    const hz=Math.min(14120,q*f*(2.97+2.41*k+.51*r()));
    const resonate=filter(hz,17+2*k+7*r());
    const strength=.59+.17*r();
    let z=0;
    return n=>{z=.13*z+n;return strength*resonate(z)};
  });
  let pressure=0,drag=0,move=0,grain=0,body=0;
  const origin=frames(front),shift=1.2*r();
  for(let i=0;i<x.length;i++){
    const t=(i-origin)/sr;
    const z=i<=origin?rise(i/origin):Math.exp(-t*2.56/d);

    const wobble=.83+.17*Math.sin((shift+41*t+77*t*t)*tau);
    pressure+=.031*(z*wobble-pressure);
    move+=.002*(r()-move);
    const slip=pressure*(.9+3*move),n=r();
    const strike=n>.84-slip*.09?Math.pow((n-.7)*3.33,2)*r():0;
    drag=.57*drag+strike*slip;
    const dry=drag+.71*slip*r();
    body=0;
    for(let k=0;k<fibres.length;k++)body+=fibres[k](dry);
    grain+=.043*(r()-grain);
    const direct=dry+.97*hit(dry)+.73*wire(dry)+.62*edge(dry);
    x[i]=v*(1-attack(t,d,d+tail))*.31*Math.tanh(1.17*body+.39*color(direct)+.15*grain*slip);
  }
  if(direction>0){
    // At lift-off a short, uneven contact excites both a hard surface and the
    // pitched surface. Let the off-pitch modes lose their energy first.
    const count=12,mu=.42+.13*r();
    for(let k=0;k<count;k++){
      const wide=k%3===1;
      const hz=wide?1800+(r()+1)*2800:Math.min(11000,f*(k+2)*(1+.0034*k*r()));
      const tau0=(wide?.008:.025)*(.85+.35*r())/(1+hz/11200);
      const m=tau*hz/sr,h=Math.sin(m),c=Math.cos(m);
      const drop=Math.exp(-1/(tau0*sr));
      const vol=v*(wide?.031:.038)*Math.pow(hz/2050,.12)*(.9+.21*r());
      const start=frames(front+.00058*k+.00046*r());
      let a=0,b=vol*Math.sin((k+1)*mu*Math.PI);
      for(let i=start;i<Math.min(x.length,start+frames(tau0*5));i++){
        const temp=(a*c+b*h)*drop;b=(b*c-a*h)*drop;a=temp;
        x[i]+=a;
      }
    }
  }
  band(x,810,14700);
  if(direction===-1)x.reverse();
  return x;
}
function touch(){
  return {name:'Touch',play(events,I,{duration,seed}){
    const bus=I.stereo(duration);
    for(const e of events){
      if(e.t>duration+.4)continue;
      const x=skin(e,I),at=e.t-(e.lead??.012);
      I.pan(bus,x,at,1,e.pan??0);
      if(e.lift){
        const y=skin({...e,brush:.023,seed:e.seed+6717,velocity:e.velocity*.38},I);
        I.pan(bus,y,e.t+e.dur,.9,-.52*(e.pan??0));
      }
    }
    near(bus,I,seed,.42,1.16,320,8900);
    return bus;
  }};
}
module.exports={skin,touch};

return module.exports})();
bundle[61]=(()=>{const module={exports:{}};
'use strict';
const {sr,tau,attack,rise,filter,near,deck}=bundle[60];
// Render broad partials as pairs of complex envelopes. One follows the
// musical pitch tightly. The second flickers, with a wider spectrum at the
// top of the note. A soft shared arc opens the middle partials independently.
function float(e,I,options={}){
  const freq=I.hz(e.pitch),r=I.noise(e.seed+60342),v=e.velocity;
  const total=e.dur,tail=e.tail??.28;
  const x=I.samples(total+tail),slow=options.slow;
  const block=32,n=Math.ceil(x.length/block),per=sr/block;
  const tilt=e.tilt??options.tilt??1.22,wind=options.wind??.32;
  const duration=total*(.91+.06*r()),twist=.36+.15*r(),sz=1+r()*.05;
  const start=e.from??0,from=e.turn??.106,end=e.bend??0,out=e.turnOut??.116;
  const f0=new Float64Array(n+1),effort=f0.slice(),amp=f0.slice(),noise=f0.slice();
  const phi=tau*r(),rate=4.8+.5*r(),wait=.15+.03*r();
  let a=0,b=0;
  for(let j=0;j<=n;j++){
    const t=j/per;
    a+=.033*(r()-a);b+=.006*(r()-b);
    const semis=start*(1-attack(t,.003,from))+end*attack(t,total-out,total)
      +.039*Math.sin(13*t+phi)+.047*Math.sin(9.2*t+phi*.18)
      +(e.vib??.097)*Math.sin(t*tau*rate+phi+.67*Math.sin(7.3*t))*attack(t,wait,wait+.2)
      +.092*a;
    f0[j]=freq*2**(semis/12);
    const demand=rise(t/(e.attack??(slow?.24:.044)))*(1-attack(t,duration,total+tail));
    const swell=attack(t,.04,.24)*(1-attack(t,total*.43,total));
    effort[j]=(.08+.69*swell+.4*attack(t,total*.58,total*.86)+.19*a)*demand;
    amp[j]=v*demand*(.95+.072*a+.37*b)*(.61+.41*Math.exp(-t*1.8)+.22*swell);
    noise[j]=.87+.64*Math.exp(-t/.101)+.33*(1-swell);
  }
  const partials=Math.min(28,Math.floor(11800/freq));
  // 0 folds a moving band back onto its centre, retaining expected energy.
  // 1 lets its two complex envelopes move freely. Control density per gesture.
  const spread=e.spread??options.spread??1;
  if(!(spread>=0&&spread<=1))throw Error('spread must be between 0 and 1');
  for(let k=1;k<=partials;k++){
    const f=freq*k,oct=Math.log2(k);
    const drift=k/partials,motion=(.23+.37*oct+2.6*drift);
    const fuzz=5+f*.049;
    const nearPole=1-Math.exp(-tau*motion/per),farPole=1-Math.exp(-tau*fuzz/per);
    const nearNorm=Math.sqrt(3*(2-nearPole)/nearPole),farNorm=Math.sqrt(3*(2-farPole)/farPole);
    const locked=(k===1?.83:k===2?.62:.28)*Math.exp(-k*.052);
    const unstable=.37+.46*drift,grain=wind*(.32+.51*oct);
    const absorb=1/(1+(f/8100)**2);
    const form=.59+1.47*Math.exp(-((Math.log(f/(560*sz))/.45)**2))
      +1.31*Math.exp(-((Math.log(f/(1370*sz))/.31)**2))
      +1.76*Math.exp(-((Math.log(f/(3240*sz))/.31)**2));
    const loud=.119*absorb*form*k**(-tilt)*(.91+.15*r());
    const bright=(k===1?.89:.46)*Math.exp(-f/3600);
    const dynamic=1.0+.45*Math.sin(k*twist);
    let y1=r()/nearNorm,z1=r()/nearNorm,y2=r()/farNorm,z2=r()/farNorm;
    const phase=tau*r();
    let y=Math.sin(phase),z=Math.cos(phase),a1=0,b1=0;
    for(let j=0;j<n;j++){
      const u=.5*(f0[j]+f0[j+1]),hz=u*k*(1+.000006*k*k);
      const m=tau*hz/sr,h=Math.sin(m),c=Math.cos(m);
      y1+=nearPole*(r()-y1);z1+=nearPole*(r()-z1);
      y2+=farPole*(r()-y2);z2+=farPole*(r()-z2);
      const amplitude=loud*amp[j+1]*(bright+effort[j+1]*dynamic);
      const narrow=amplitude*unstable*nearNorm,broad=amplitude*noise[j+1]*grain*farNorm;
      const moving=unstable*unstable+(noise[j+1]*grain)**2;
      const centre=spread===1?locked:Math.sqrt(locked*locked+2*(1-spread*spread)*moving);
      const a2=amplitude*centre+spread*(narrow*y1+broad*y2);
      const b2=spread*(narrow*z1+broad*z2);
      const da=(a2-a1)/block,db=(b2-b1)/block;
      for(let i=j*block;i<Math.min(x.length,(j+1)*block);i++){
        const temp=y*c+z*h;z=z*c-y*h;y=temp;
        a1+=da;b1+=db;x[i]+=a1*y+b1*z;
      }
    }
  }
  const sand=filter(4650,.67),fold=filter(2050,.82);
  for(let i=0;i<x.length;i++){
    const n=r(),j=i>>5;
    x[i]=Math.tanh(x[i]+wind*amp[j]*(.032*fold(n)+.019*sand(n)))*.88;
  }
  return x;
}
function light(settings={}){
  return {name:'Light',play(events,I,{duration,seed}){
    const bus=I.stereo(duration);
    for(const e of events){
      if(e.t>duration+.5)continue;
      const gain=e.gain??1;
      const x=float(e,I,settings);
      I.pan(bus,x,e.t,gain,e.pan??0);
      if(settings.pair){
        const z=float({...e,seed:e.seed+1517,pitch:e.pitch-.087,from:(e.from??0)*.75,
          attack:(e.attack??.05)+.02},I,settings);
        I.pan(bus,z,e.t+.027,gain*.76,-(e.pan??0));
      }
    }
    near(bus,I,seed,settings.room??.52,1.5,180,6770);
    return deck(bus,I,seed,{wander:.58,grit:.016,drive:1.66,cut:145,top:10100,...settings.deck});
  }};
}
module.exports={light,float};

return module.exports})();
bundle[63]=(()=>{const module={exports:{}};
'use strict';
const {frames,read,band,attack}=bundle[60];
// Borrow the harmonics from one gesture. Stretch energy independently of pitch.
// Every strand has one anchor somewhere in the original attack or decay.
// The anchors start in the decay, converge on the attack, then fan out again.
function bloom(bus,mono,event,I,{width=.76,mix=.64,pre=.12,hang=.52,octave=.22}={}){
  const r=I.noise(event.seed+41737);
  const v=mono.slice();
  band(v,156,5600);
  const n=event.dur+hang;
  const org=frames(event.t);
  for(let strand=0;strand<7;strand++){
    const half=strand%2?1:-1;
    const pan=width*(strand===6?.1:half*(.65+r()*.33)),shift=strand===6?2:1;
    const ratio=shift*(1+(.0021*r()+.0028*half));
    const level=mix*(strand===6?octave:1)*.54;
    const l=level*Math.sqrt(1-pan),g=level*Math.sqrt(1+pan);
    for(let t=-pre-.09+.065*r();t<n;){
      const length=(.17+.077*r())/Math.sqrt(shift);
      const mid=t+length/2;
      const at=Math.min(.72,event.dur*.66);
      const depth=Math.min(at,Math.abs(mid)*.45);
      const origin=.016+depth*.31+(depth+.05)*(r()+1)*.37;
      const point=frames(origin);
      const reverse=(mid<0||strand%3===0)?-1:1;
      const j0=org+frames(t),count=frames(length);
      const vol=(.78+.21*r())*attack(mid,-pre-.08,.089)*(1-attack(mid,event.dur-.02,n));
      const h=Math.sin(Math.PI/count),k=Math.cos(Math.PI/count);
      let a=0,b=1;
      for(let j=0;j<count;j++){
        const dest=j0+j;
        const source=point+(reverse===1?j:count-j)*ratio;
        if(dest>=0&&dest<bus[0].length){
          const u=read(v,source)*vol*a*a;
          bus[0][dest]+=u*l;bus[1][dest]+=u*g;
        }
        const e=b*h+a*k;b=b*k-a*h;a=e;
      }
      t+=length*(.55+.085*r());
    }
  }
  return bus;
}
module.exports={bloom};

return module.exports})();
bundle[62]=(()=>{const module={exports:{}};
'use strict';
const {sr,tau,attack,rise,filter,near,deck}=bundle[60];
const {bloom}=bundle[63];
// A contact travels in a closed loop. Its shape determines the partials.
// Each turn loses a little energy, first at the edges. The path can lengthen
// under the finger without a new attack. The pickup blends movement and displacement.
function wire(e,I,options={}){
  const r=I.noise(e.seed),v=e.velocity,lead=options.lead;
  const f=I.hz(e.pitch)*(1+r()*.0012),period=sr/f;
  const p=.293+.087*r()+.055*(1-v),width=.117+.076*(1-v)+.017*r();
  const slope=lead?.092:.067,tail=e.tail??(lead?.09:.176);
  const x=I.samples(e.dur+tail*3.5);
  const size=Math.ceil(2.4*period+64),buf=new Float64Array(size);
  const loss=Math.exp(-(lead?1.02:.84)/f);
  const brightness=(lead?.51:.54)-v*.076;
  const hf=filter(2130+1870*v,.66,'low'),scrape=filter(1240+400*r(),.73);
  const knock=filter(270+43*r(),1.6),res=filter(610,1.6),iron=filter(1980,1.4);
  const bend=e.from??(.04+.07*r()),turn=e.turn??.092,amount=e.bend??0;
  const vibrate=(e.vib??(lead?1:.26)),rate=4.6+.61*r(),wait=.172+.034*r();
  const phi=tau*r(),pitchMotion=new Float64Array(Math.ceil(x.length/32)+1);
  const fade=e.attack??(lead?.015:.009),bow=e.bow??.008;
  for(let i=0;i<pitchMotion.length;i++){
    const t=i*32/sr;
    const semis=bend*(1-attack(t,0,turn))+amount*attack(t,e.dur-(e.turnOut??.138),e.dur)
      +vibrate*(.091*attack(t,wait,wait+.23)*Math.sin(tau*t*rate+phi+.51*Math.sin(4.3*t))
        +.033*Math.sin(14*t+phi)+.017*Math.sin(22.3*t+phi*.09));
    pitchMotion[i]=period*2**(-semis/12)-brightness/(1-brightness);
  }
  const force=lead?.76:.83;
  const excitation=(z,w)=>{
    const a=Math.abs(z)/w;
    if(a>1)return 0;
    return .5+.5*Math.cos(Math.PI*a);
  };
  let i0=0,u=0,prev=0,lp=0,dc=0,last=0;
  const broad=filter(2470+640*r(),.55,'low');
  for(let i=0;i<x.length;i++){
    const t=i/sr,index=i>>5;
    const d=pitchMotion[index]+(pitchMotion[index+1]-pitchMotion[index])*(i&31)/32;
    let k=i0-d;
    if(k<0)k+=size;
    const m=k|0,z=k-m;
    const y=buf[m]+(buf[(m+1)%size]-buf[m])*z;
    // Tangential drag, plus the two edges left when a loaded contact lets go.
    const u0=i/period;
    const noise=r();
    const pulse=u0<1.4?force*(excitation(u0-.22,width)-excitation(u0-.22-p,width)):0;
    const grit=noise*(.11*Math.exp(-t/.006)+bow*(.33+.67*v)*Math.exp(-t/.28));
    const pressure=broad(grit);
    const raw=pulse+pressure-last;last=pressure;
    lp+= (1-brightness)*(y-lp);
    const contact=raw+loss*lp;
    dc+=.00038*(contact-dc);
    buf[i0]=contact-.17*dc;
    i0++;if(i0===size)i0=0;
    // Pickup is sensitive both to velocity and to displacement. Integrating
    // in the moving coordinate keeps the low tones as round as the high ones.
    u+=tau/period*slope*(contact-u);
    const diff=contact-prev;prev=contact;
    const body=hf(4.8*u+(.035+(.27*v+.13)*Math.exp(-t/.061))*contact+.24*diff);
    const clatter=2.3*knock(noise)*Math.exp(-t/.028)+.39*scrape(noise)*Math.exp(-t/.013)
      +.022*scrape(noise)*Math.exp(-Math.abs(t-e.dur)/.019);
    const air=noise*(.003+.007*v);
    const signal=body+.26*res(body+air)+(.12+.06*v)*iron(body+air);
    const shaped=Math.tanh(signal*(1.17+v*.64)+.125)-.124353;
    const held=rise(t/fade)*Math.exp(-Math.max(0,t-e.dur)/tail);
    const a=(lead?.55:.334)*v;
    x[i]=a*(shaped*held+clatter*rise(t/.0007)*(lead?.32:.32))*(1-attack(t,x.length/sr-.035,x.length/sr));
  }
  return x;
}
function cloth(settings={}){
  return {name:'Cloth',play(events,I,{duration,seed}){
    const bus=I.stereo(duration),lead=settings.lead;
    for(const e of events){
      if(e.t>duration+1)continue;
      const x=wire(e,I,settings);
      I.pan(bus,x,e.t,1,e.pan??0);
      if(settings.bloom!==false)
        bloom(bus,x,e,I,{mix:lead?.86:1.17,pre:lead?.12:.18,hang:lead?.35:.76,
          octave:lead?.18:.5,...settings.bloom,...e.bloom});
    }
    near(bus,I,seed,lead?.31:.43,lead?.93:1.2);
    return deck(bus,I,seed,{drive:lead?1.7:1.86,wander:lead?.77:1,grit:.014,
      top:lead?8200:7110,cut:lead?150:105,...settings.deck});
  }};
}
module.exports={wire,cloth};

return module.exports})();
bundle[64]=(()=>{const module={exports:{}};
'use strict';
const {sr,tau,rise,attack,filter}=bundle[60];
function floor(e,I){
  const r=I.noise(e.seed),f=I.hz(e.pitch),v=e.velocity;
  const x=I.samples(e.dur+.167),pluck=.26+r()*.08,start=e.from??(.15+.15*r());
  const c1=.46+.09*r(),c2=.48+.1*r(),p0=.14*r();
  const thud=filter(310+50*r(),1.6),nick=filter(800+290*r(),2.1),lp=filter(1350,.65,'low');
  const fade=e.attack??.005,tail=e.tail??.032;
  let p=p0;
  for(let j=0;j<x.length;j++){
    const t=j/sr;
    const semis=start*(1-attack(t,.002,e.turn??.09))+(e.bend??0)*attack(t,e.dur-(e.turnOut??.11),e.dur)
      +.047*Math.sin(12*t+p0)+.14*Math.exp(-t/.065);
    p+=tau*f*2**(semis/12)/sr;
    const base=Math.sin(p);
    const edge=Math.exp(-t*2.43),tap=Math.exp(-t*9);
    const wave=base+(.135+c1*(.28*edge+.57*tap))*Math.sin(2*p-.13)
      +(.084+pluck*edge)*Math.sin(3*p+.3)+(.05+c2*.22*tap)*Math.sin(4*p-.54)
      +(.04+.19*tap)*Math.sin(5*p+.22)+.16*tap*Math.sin(7*p);
    const a=rise(t/fade)*Math.exp(-t*.31-Math.max(0,t-e.dur)/tail);
    const grip=r()*(Math.exp(-t/.028)+.31*Math.exp(-Math.abs(t-e.dur)/.013));
    const full=Math.tanh(1.35*(wave+.1))-.13;
    x[j]=.372*v*lp((.48*base+.6*full)*a+(.8*thud(grip)+.32*nick(grip))*rise(t/.001))
      *(1-attack(t,e.dur+.12,e.dur+.165));
  }
  return x;
}
module.exports={floor};

return module.exports})();
bundle[65]=(()=>{const module={exports:{}};
'use strict';
const {sr,tau,frames,attack,rise,filter,near,deck,band}=bundle[60];
// Felt beater, drum shell, then a lightly driven track. The short bright layer
// gives the long, pitch-stable layer an edge without sweeping through the bass.
function boot(e,I){
  const v=e.velocity,r=I.noise(e.seed),x=I.samples(.46),f=56.5+.95*r();
  const edge=filter(2940+810*r(),.73),knock=filter(599+57*r(),1.33);
  const top=filter(8890,.68,'low');
  let p=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,n=r();
    p+=tau/sr*(f+130*Math.exp(-t/.006)+38*Math.exp(-t/.021)+3.5*Math.exp(-t/.11));
    const body=.99*Math.sin(p)*Math.exp(-t/.107)
      +.23*Math.sin(p*1.91+.63)*Math.exp(-t/.036)
      +.19*Math.sin(2.96*p+.18)*Math.exp(-t/.016);
    const fall=rise(t/.00055);
    const hit=(2.3*edge(n)+3.1*knock(n))*Math.exp(-t/.007);
    x[i]=.374*v*top(Math.tanh((body+hit)*1.58)*fall)*(1-attack(t,.341,.46));
  }
  return x;
}
// The moving edge of a palm makes several brief contacts, one broad contact
// and a delayed group of quieter contacts in the room.
function back(e,I){
  const v=e.velocity,r=I.noise(e.seed),x=I.samples(.42),p=188+17*r();
  const rim=e.rim??0;
  const f=filter(1610+220*r(),.73),shell=filter(803+124*r(),1.32);
  const wire=filter(4510+690*r(),.95),sand=filter(7000,.72,'high'),hp=filter(245,.73,'high');
  const taps=[[0,.008,.96],[.004+.0007*r(),.006,.73],[.008+.001*r(),.011,.61],
    [.014+.0015*r(),.036,.83],[.018+.002*r(),.072,.31],[.028,.09,.16]];
  let a=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,n=r(),u=hp(n);
    a+=tau*(p+72*Math.exp(-t/.012))/sr;
    let h=0;
    for(const [start,len,amp] of taps){
      const z=t-start;
      if(z>0)h+=amp*rise(z/.00038)*Math.exp(-z/len);
    }
    const ring=.62*Math.sin(a)*Math.exp(-t/.046)+.29*Math.sin(a*1.51+.24)*Math.exp(-t/.034)
      +.26*Math.sin(a*2.85-.76)*Math.exp(-t/.02)
      +(.14+rim*.8)*Math.sin(a*5.13+.15)*Math.exp(-t/.013);
    const palm=1.43*f(u)+.94*shell(u)+.5*wire(u)+.238*sand(u);
    x[i]=.29*v*Math.tanh(1.84*(ring*(1-.41*rim)*rise(t/.001)
      +h*palm*(1-.57*rim)))*(1-attack(t,.329,.41));
  }
  band(x,124,14700);
  return x;
}
// A cluster falls together, then drifts apart. Each grain strikes a different
// pair of resonances and lands at its own point along the stereo arc.
function beads(e,I){
  const r=I.noise(e.seed),v=e.velocity,open=e.open??0,shake=e.shake??0;
  const length=.21+.47*open+.117*shake,x=I.samples(length);
  let count=Math.round(52+v*67+44*shake);
  for(let k=0;k<count;k++){
    const a=.5+.5*r(),b=.5+.5*r();
    const t0=a*a*(.012+.05*open)+shake*Math.pow(b,1.1)*.044;
    const part=frames(t0);
    const freq=(3900+(1+r())*2920)*(1-.22*shake);
    const q=.002+(.007+.017*open)*b*b;
    const f=filter(freq,1.3+6.5*b);
    const d=Math.exp(-1/(q*sr)),tone=.22+.16*r();
    let decay=tone;
    for(let j=part;j<Math.min(part+frames(q*4),x.length);j++){
      x[j]+=decay*f(r());
      decay*=d;
    }
  }
  const brush=filter(8200,.75),metal=filter(12080,1.65);
  const edge=filter(4060+460*r(),2.4);
  for(let i=0;i<x.length;i++){
    const t=i/sr,n=r();
    const hiss=(.62*brush(n)+.39*metal(n)+.35*edge(n))*Math.exp(-t/(.031+.123*open+.023*shake));
    x[i]=.116*v*Math.tanh(.86*x[i]+hiss)*rise(t/(.00071+.023*shake))*(1-attack(t,length*.7,length));
  }
  band(x,4350-2000*shake,14300);
  return x;
}
function side(e,I){
  const x=I.samples(.24),r=I.noise(e.seed),v=e.velocity;
  const neck=filter(2200,1.9),chest=filter(490,1.7);
  const f=I.hz(e.pitch);
  let p=0;
  for(let i=0;i<x.length;i++){
    const t=i/sr,n=r();
    p+=tau*f*(1+.19*Math.exp(-t/.011))/sr;
    x[i]=.19*v*rise(t/.001)*(1-attack(t,.175,.23))*Math.tanh(
      .75*Math.sin(p)*Math.exp(-t/.037)
      +.37*Math.sin(1.58*p-.03)*Math.exp(-t/.026)
      +.25*Math.sin(2.83*p+.17)*Math.exp(-t/.019)
      +(2*neck(n)+2.6*chest(n))*Math.exp(-t/.008));
  }
  return x;
}
function desk(fn,options={}){
  return {name:'Desk',play(events,I,{duration,seed}){
    const bus=I.stereo(duration);
    for(const e of events){
      if(e.t>duration)continue;
      const x=fn(e,I);
      I.pan(bus,x,e.t,1,e.pan??0);
      if(e.flams){
        for(let k=0;k<e.flams;k++){
          const r=I.noise(e.seed+857*k+332);
          const ghost=fn({...e,seed:e.seed+k+856,velocity:e.velocity*(.58+.14*r()),rim:.34+.23*r()},I);
          I.pan(bus,ghost,e.t+.012*r()+k*.006,.72,(k%2?1:-1)*(.66+r()*.28));
        }
      }
    }
    near(bus,I,seed,options.room??.36,options.length??.72,215,6990);
    return deck(bus,I,seed,{drive:1.92,wander:.24,grit:.003,top:13200,cut:125,...options.deck});
  }};
}
module.exports={boot,back,beads,side,desk};

return module.exports})();
bundle[58]=(()=>{const module={exports:{}};
'use strict';
// Timed contact, long response, harmonic motion and a separate low end.
const {touch}=bundle[59];
const {light}=bundle[61];
const {cloth}=bundle[62];
const {floor}=bundle[64];
const {boot,back,beads,side,desk}=bundle[65];
module.exports=Object.freeze({touch,light,cloth,floor,boot,back,beads,side,desk});

return module.exports})();
bundle[66]=(()=>{const module={exports:{}};
'use strict';
// Traverse a finite grammar in reverse. The states and instructions are user
// values. The engine has no concept of meter, key, samples or even notes.
const check=(condition,message)=>{if(!condition)throw Error('backwards: '+message)};
function backwards(spec){
  check(spec&&typeof spec==='object'&&Object.hasOwn(spec,'end'),'supply the final state as end');
  const {end,start,previous,allow,key,distance,maxSteps,count=1,budget=200000,beam=Infinity,seed=0}=spec;
  for(const fn of ['start','previous'])check(typeof spec[fn]==='function','supply '+fn+'(state, depth)');
  for(const fn of ['allow','key','distance'])if(spec[fn]!==undefined)
    check(typeof spec[fn]==='function',fn+' must be a function');
  check(Number.isSafeInteger(maxSteps)&&maxSteps>=0,'maxSteps is a nonnegative integer');
  for(const [k,value] of Object.entries({count,budget,...(beam===Infinity?{}:{beam})}))
    check(Number.isSafeInteger(value)&&value>0,k+' is a positive integer');
  check(Number.isFinite(seed)||typeof seed==='string','use a number or text as seed');
  let random=2166136261;
  for(const ch of String(seed))random=Math.imul(random^ch.codePointAt(0),16777619)>>>0;
  function tie(){return random=(Math.imul(1664525,random)+1013904223)>>>0}
  const rejected=new Map();
  const stats={tried:0,expanded:0,complete:0,deadEnds:0,atLimit:0,merged:0,
    beamDropped:0,budgetHit:false,deepest:0,peakLive:0};
  const byCost=(a,b)=>a.cost-b.cost||a.tie-b.tie;
  const byPriority=(a,b)=>(a.cost+a.distance)-(b.cost+b.distance)||byCost(a,b);
  const byGap=(a,b)=>a.distance-b.distance||b.depth-a.depth||byCost(a,b);
  const winners=[];
  let closest=null;
  function visit(state,next,event,price,pending){
    const depth=next?next.depth+1:0,cost=(next?.cost??0)+price;
    check(Number.isFinite(cost),'nonfinite cumulative cost at step '+depth);
    const node={state,next,event,price,cost,depth,tie:tie()};
    stats.deepest=Math.max(stats.deepest,depth);
    const done=start(state,depth);
    check(typeof done==='boolean','start must return a boolean');
    if(done){
      stats.complete++;
      if(winners.length<count||byCost(node,winners.at(-1))<0){
        winners.push(node);
        winners.sort(byCost);
        if(winners.length>count)winners.pop();
      }
      return;
    }
    node.distance=distance?distance(state,depth):0;
    check(Number.isFinite(node.distance)&&node.distance>=0,'distance must be finite and nonnegative');
    if(!closest||byGap(node,closest)<0)closest=node;
    if(depth===maxSteps)stats.atLimit++;
    else pending.push(node);
  }
  function select(pending){
    // Same key at the same depth declares identical future expansions and
    // prices. Keeping count cheapest suffixes preserves the K best complete
    // paths under that contract, including variable-length predecessors.
    let result=pending;
    if(key){
      const visits=new Map();
      result=[];
      for(const node of pending.sort(byCost)){
        const k=key(node.state,node.depth);
        check(['number','string','bigint','boolean','symbol'].includes(typeof k),
          'key must return a stable primitive such as a number or string');
        const seen=visits.get(k)||0;
        if(seen<count){result.push(node);visits.set(k,seen+1)}
        else stats.merged++;
      }
    }
    if(result.length>beam){
      stats.beamDropped+=result.length-beam;
      result.sort(byPriority);
      result.length=beam;
    }
    return result;
  }
  let live=[];
  visit(end,null,null,0,live);
  search:while(live.length){
    stats.peakLive=Math.max(stats.peakLive,live.length);
    const pending=[];
    for(const node of live){
      stats.expanded++;
      const moves=previous(node.state,node.depth);
      check(moves&&typeof moves[Symbol.iterator]==='function','previous must return an iterable');
      let advanced=false;
      for(const move of moves){
        if(stats.tried===budget){stats.budgetHit=true;break search}
        stats.tried++;
        check(move&&Object.hasOwn(move,'state')&&Object.hasOwn(move,'event'),
          'each predecessor needs state and event');
        const price=move.cost===undefined?0:move.cost;
        check(Number.isFinite(price),'cost must be finite, use allow for hard constraints');
        if(allow){
          const ok=allow(move,node.state,node.depth+1);
          if(ok!==true){
            check(ok===false||(typeof ok==='string'&&ok.trim()),'allow must return true, false or a reason');
            const reason=ok||'blocked';
            rejected.set(reason,(rejected.get(reason)||0)+1);
            continue;
          }
        }
        advanced=true;
        visit(move.state,node,move.event,price,pending);
      }
      if(!advanced)stats.deadEnds++;
    }
    live=select(pending);
  }
  function path(node){
    if(!node)return null;
    const {cost,depth,distance=0}=node,events=[],states=[node.state],costs=[];
    for(;node.next;node=node.next){
      events.push(node.event);
      costs.push(node.price);
      states.push(node.next.state);
    }
    return {events,states,costs,cost,steps:depth,distance};
  }
  const exact=!stats.budgetHit&&stats.beamDropped===0;
  const status=winners.length?'solved':exact?'infeasible':'incomplete';
  return {status,exact,best:path(winners[0]),alternatives:winners.slice(1).map(path),
    partial:winners.length?null:path(closest),diagnostics:{...stats,rejected:Object.fromEntries(rejected)}};
}
module.exports={backwards};

return module.exports})();
bundle[68]=(()=>{const module={exports:{}};
// Narrow-band frequency translation. A resonant pickup extracts changing
// phase and amplitude from a live signal. A second rotation at a different
// frequency lets a new body carry that exact local motion into the room.
'use strict';
const tau=2*Math.PI;
function num(v,min,max,label){
 if(!Number.isFinite(v)||v<min||v>max)throw Error(label+' must lie in '+min+'…'+max);
 return v;
}
function translate(input,relations,{sr=48000}={}){
 num(sr,8000,384000,'sample rate');
 const rows=Array.isArray(input)?input:[input],n=rows[0]?.length;
 if(!(rows.length>=1&&rows.length<=2&&n&&Array.from(rows).every(row=>(row instanceof Float64Array||row instanceof Float32Array)&&row.length===n)))
   throw Error('Give one or two floating-point source channels of equal length');
 if(!Array.isArray(relations))throw Error('Give a list of source and destination frequencies');
 const left=new Float64Array(n),right=new Float64Array(n);
 const x=rows[0],y=rows.at(-1),smooth=u=>u>=1?1:u<=0?0:u*u*(3-2*u);
 for(const item of relations){
  if(!item||typeof item!=='object')throw Error('A resonance needs from and to in Hz');
  const from=num(item.from,1,.47*sr,'from'),to=num(item.to,1,.47*sr,'to');
  const start=Math.round(sr*num(item.start??0,0,n/sr,'start'));
  const end=Math.round(sr*num(item.end??n/sr,0,n/sr,'end'));
  if(start>=end)throw Error('A resonance needs a positive span');
  const attack=num(item.attack??.012,0,12,'attack')*sr;
  const release=num(item.release??.045,0,12,'release')*sr;
  const bend=num(item.phase??0,-1e6,1e6,'phase');
  const decay=num(item.decay??.39,.004,32,'decay');
  const amount=num(item.level??1,-64,64,'level');
  const pan=num(item.pan??0,-1,1,'pan');
  const delay=Math.round(num(item.delay??0,0,n/sr,'delay')*sr);
  const a=Math.sqrt(1-pan)*amount,b=Math.sqrt(1+pan)*amount;
  const taps=Array.isArray(item.modes)?item.modes:[1];
  if(!taps.length)throw Error('Give one or more partial strengths');
  for(let h=1;h<=taps.length;h++){
    const gain=num(taps[h-1],-12,12,'mode strength');
    if(!gain||Math.max(from,to)*h>=sr*.47)continue;
    const rate=1-Math.exp(-Math.log(1000)*(1+.18*(h-1))/(decay*sr));
    const wp=tau*from*h/sr,ws=tau*to*h/sr;
    const cp=Math.cos(wp),sp=Math.sin(wp),cs=Math.cos(ws),ss=Math.sin(ws);
    let re=0,im=0,p=1,q=0,r=Math.cos(bend*h),s=Math.sin(bend*h);
    let re2=0,im2=0;
    const length=Math.min(n-delay,end+Math.ceil(decay*sr*1.47));
    for(let i=start;i<length;i++){
      // Two leaky integrators reject the negative-frequency image without
      // imposing a metrical envelope on the new tone.
      const t=i<end?(x[i]+y[i])*smooth((i-start+1)/(attack||1))*smooth((end-i)/(release||1)):0;
      re+=rate*(p*t-re);im+=rate*(q*t-im);
      re2+=rate*(re-re2);im2+=rate*(im-im2);
      const out=gain*(re2*r+im2*s);
      left[i+delay]+=out*a;right[i+delay]+=out*b;
      const top=p*cp-q*sp,bot=r*cs-s*ss;
      q=p*sp+q*cp;p=top;s=r*ss+s*cs;r=bot;
    }
  }
 }
 return [left,right];
}
module.exports={translate};

return module.exports})();
bundle[67]=(()=>{const module={exports:{}};
'use strict';
// A collection of damped modes with writable contact points. The two states
// of a mode have identical energy units. Every step rotates both, then scales
// their radius to decay by 60 dB over the stated number of seconds.
function positive(x,label){
  if(!(Number.isFinite(x)&&x>0))throw RangeError(label+' must be positive');
  return x;
}
function fraction(x,label){
  if(!(x>=0&&x<=1&&Number.isFinite(x)))throw RangeError(label+' must be in [0, 1]');
  return x;
}
const internal=new WeakMap();
function body(modes,{sampleRate=48000}={}){
  positive(sampleRate,'Sample rate');
  if(!Array.isArray(modes)||!modes.length)throw Error('Specify modes as [[Hz, seconds to decay 60 dB], …]');
  const n=modes.length,buffer=()=>new Float64Array(n);
  const f=buffer(),t60=buffer(),c=buffer(),s=buffer(),radius=buffer();
  const v=buffer(),q=buffer();
  let highest=0,ratio;
  for(let i=0;i<n;i++){
    const pair=modes[i];
    if(!Array.isArray(pair)||pair.length!==2)throw Error('Each mode needs [Hz, seconds]');
    f[i]=positive(pair[0],'Frequency');t60[i]=positive(pair[1],'Decay time');
    highest=Math.max(highest,f[i]);
    radius[i]=Math.exp(-Math.log(1000)/(sampleRate*t60[i]));
  }
  function tune(multiplier=1){
    if(multiplier===ratio)return;
    positive(multiplier,'Tuning multiplier');
    if(!(highest*multiplier<sampleRate/2))throw RangeError('A mode reached Nyquist');
    for(let j=0;j<n;j++){
      const w=2*Math.PI*(f[j]*multiplier/sampleRate);
      c[j]=Math.cos(w)*radius[j];s[j]=Math.sin(w)*radius[j];
    }
    ratio=multiplier;
  }
  tune();
  function tick(){
    for(let j=0;j<n;j++){
      const a=v[j],b=q[j];
      v[j]=c[j]*a-s[j]*b;
      q[j]=s[j]*a+c[j]*b;
    }
  }
  function energy(){
    let total=0;
    for(let j=0;j<n;j++)total+=v[j]*v[j]+q[j]*q[j];
    return total*.5;
  }
  // A contact's shape is the signed participation of each mode at its
  // location. Use the same shape to transmit force and to read velocity.
  function port(weights){
    let shape=buffer(),scratch=buffer(),mass=0;
    function set(next){
      const fn=typeof next==='function';
      if(!fn&&next?.length!==n)throw Error('Need one weight per mode');
      let total=0;
      for(let j=0;j<n;j++){
        const a=fn?next(j+1,f[j],t60[j]):next[j];
        if(!Number.isFinite(a))throw Error('Weights must be finite numbers');
        scratch[j]=a;
        total+=a*a;
      }
      if(!Number.isFinite(total)||total<1e-20)throw Error('Choose a finite, nonzero contact');
      const tmp=shape;shape=scratch;scratch=tmp;mass=total;
    }
    set(weights);
    function read(){
      let out=0;
      for(let j=0;j<n;j++)out+=v[j]*shape[j];
      return out;
    }
    function push(impulse){
      if(!Number.isFinite(impulse))throw Error('Impulse must be finite');
      for(let j=0;j<n;j++)v[j]+=shape[j]*impulse;
    }
    // Pressure caps the change in local velocity per sample. If the surface
    // can keep up it sticks. Far from the requested speed, grip falls away.
    function drag(speed,pressure,knee=.06,sliding=.12){
      if(!Number.isFinite(speed)||!Number.isFinite(pressure)||pressure<0)throw Error('Use a finite speed and nonnegative pressure');
      positive(knee,'Slip knee');fraction(sliding,'Sliding fraction');
      if(!pressure)return 0;
      const d=speed-read(),z=d/knee;
      const limit=pressure*(sliding+(1-sliding)/(1+z*z));
      const j=Math.max(-limit,Math.min(d,limit))/mass;
      push(j);return j;
    }
    function damp(amount=1){
      const j=-fraction(amount,'Damping')*read()/mass;
      push(j);return j;
    }
    const api=Object.freeze({read,push,set,drag,damp});
    internal.set(api,{v,get mass(){return mass},get shape(){return shape}});
    return api;
  }
  function clear(){v.fill(0);q.fill(0)}
  return Object.freeze({port,tick,tune,energy,clear});
}
// Equal and opposite impulses reduce relative velocity. If both contacts
// belong to a single body their common modes cancel in the effective mass.
function join(a,b,strength=1){
  const x=internal.get(a),y=internal.get(b);
  if(!x||!y)throw Error('join needs two resonance ports');
  fraction(strength,'Coupling');
  let m=x.mass+y.mass;
  if(x.v===y.v){
    const s=x.shape,t=y.shape;
    m=0;for(let i=0;i<s.length;i++)m+=(s[i]-t[i])**2;
    if(m<1e-20)return 0;
  }
  const j=strength*(a.read()-b.read())/m;
  a.push(-j);b.push(j);
  return j;
}
module.exports={body,join,...bundle[68]};

return module.exports})();
bundle[69]=(()=>{const module={exports:{}};
'use strict';
// Address decisions by meaning, never by the order in which random numbers
// happen to be requested. A named choice can branch *any* part of a program.
const atom=x=>Number.isFinite(x)||typeof x==='string'||typeof x==='boolean';
const id=x=>typeof x==='string'&&/^[A-Za-z0-9][A-Za-z0-9_-]{0,95}$/.test(x);
function choices(){
  const explicit=new Map(),seen=new Map();
  function setChoices(overrides){
    if(seen.size)throw Error('Supply choices before composing');
    if(!overrides||typeof overrides!=='object'||Array.isArray(overrides))throw Error('Expected a choice object');
    for(const [k,v] of Object.entries(overrides)){
      if(!id(k)||!atom(v))throw Error('Use a name and simple value for each choice');
      explicit.set(k,v);
    }
  }
  function choose(key,values,first){
    if(!id(key))throw Error('Use a stable name for each decision');
    const old=seen.get(key);
    if(old&&values==null)return old.value;
    if(!Array.isArray(values)||!values.length||!Array.from(values).every(atom)||new Set(values).size!==values.length)
      throw Error('Give '+key+' distinct text, number or boolean choices');
    if(old){
      if(JSON.stringify(old.values)!==JSON.stringify(values))throw Error('Conflicting choices for '+key);
      return old.value;
    }
    if(first!==undefined&&!values.includes(first))throw Error('Invalid default for '+key);
    const value=explicit.has(key)?explicit.get(key):first??values[0];
    if(!values.includes(value))throw Error('Choice '+key+' must be one of '+JSON.stringify(values));
    seen.set(key,{values:values.slice(),value});
    return value;
  }
  function decisions(){
    return Object.fromEntries([...seen].map(([k,{values,value}])=>[k,{values:values.slice(),value}]));
  }
  function inactive(){return [...explicit.keys()].filter(k=>!seen.has(k))}
  return {choose,decisions,setChoices,inactive};
}
module.exports={choices};

return module.exports})();
bundle[1]=(()=>{const module={exports:{}};
// The music is editable code. The compiled form is an ordered list of timed gestures.
'use strict';
const I=bundle[2];
const Band=bundle[5];
const Performer=bundle[6];
const Ensemble=bundle[7];
const Brushes=bundle[8];
const Upright=bundle[9];
const Duck=bundle[10];
const Polyphony=bundle[12];
const Guitar=bundle[13];
const Stage=bundle[17];
const {conduct}=bundle[20];
const Players=bundle[21];
const Rap=bundle[49];
const Edits=bundle[47];
const Signal=bundle[52];
const Fields=bundle[53];
const Spectrum=bundle[19];
const Texture=bundle[54];
const Soul=bundle[58];
const Search=bundle[66];
const Resonance=bundle[67];
const {choices}=bundle[69];
const names=['grand','felt','wood','bell','voice',Performer.name,Upright.name,Guitar.name,...Object.keys(Players),...Brushes.names,...Band.names];
const clean=/^[A-Za-z0-9][A-Za-z0-9_-]*$/;
const assert=(ok,message)=>{if(!ok)throw Error(message)};
const num=(x,label,lo=-Infinity,hi=Infinity)=>{
  assert(Number.isFinite(x)&&x>=lo&&x<=hi,label+' must be a number in '+lo+'…'+hi+' (got '+String(x)+')');return x;
};
function seedFor(...keys){
  let n=2166136261;
  for(const k of keys.join('\t'))n=Math.imul(n^k.codePointAt(0),16777619)>>>0;
  return n||1;
}
function pitch(value){
  if(typeof value==='number')return num(value,'MIDI pitch',0,127);
  const m=String(value).match(/^([A-Ga-g])([b#♭♯]?)(-?\d)$/);
  assert(m,'Use a pitch such as D4, Eb3 or MIDI 60, got '+String(value));
  return pitch(({C:0,D:2,E:4,F:5,G:7,A:9,B:11})[m[1].toUpperCase()]+(Number(m[3])+1)*12+
    ({'#':1,'♯':1,b:-1,'♭':-1,'':0})[m[2]]);
}
const chordTypes={maj:[0,4,7],m:[0,3,7],dim:[0,3,6],aug:[0,4,8],sus2:[0,2,7],sus4:[0,5,7],
  '7':[0,4,7,10],m7:[0,3,7,10],maj7:[0,4,7,11],add9:[0,4,7,14],m9:[0,3,7,10,14],maj9:[0,4,7,11,14],
  '6':[0,4,7,9],m6:[0,3,7,9],m7b5:[0,3,6,10],'9':[0,4,7,10,14]};
function chord(root,type='maj',inversion=0){
  const r=pitch(root);
  const c=Array.isArray(type)?type:chordTypes[type];
  assert(Array.isArray(c)&&c.length,'Unknown chord '+type);
  assert(Number.isInteger(inversion)&&Math.abs(inversion)<32,'Bad inversion');
  const out=c.map(v=>r+num(v,'chord interval'));
  for(let j=0;j<Math.abs(inversion);j++){
    if(inversion>0)out.push(out.shift()+12);
    else out.unshift(out.pop()-12);
  }
  return out;
}
// All transforms leave their input intact. Mirror is a pitch axis. Reverse
// reflects event times within a span measured in original beats.
function transform(events,{at=0,shift=0,stretch=1,mirror=null,reverse=false,span=null,dynamics=1,gate=1}={}){
  if(!events.length)return [];
  const length=span??Math.max(...events.map(e=>e[0]+e[2]));
  function map(x){return (mirror===null?pitch(x):2*pitch(mirror)-pitch(x))+shift}
  return events.map(([t,p,d,v=.7,...more])=>[
    at+stretch*(reverse?length-t-d:t),Array.isArray(p)?p.map(map):map(p),d*stretch*gate,Math.min(1,v*dynamics),...more
  ]).sort((a,b)=>a[0]-b[0]);
}
function repeat(events,count,span,variation){
  assert(Number.isInteger(count)&&count>=0&&Number.isFinite(span),'Use repeat(events, count, spanInBeats)');
  return Array.from({length:count},(_,i)=>{
    const v=variation?.(i)||{};
    return transform(events,{...v,at:span*i+(v.at||0)});
  }).flat();
}
function pattern(text,step=.25,key=60,velocity=.7){
  const grid=String(text).replace(/[\s|]/g,'');
  assert(/^[.xX1-9-]*$/.test(grid),'Grid accepts X x . - or 1 through 9');
  return Array.from(grid).flatMap((s,i)=>'.-'.includes(s)?[]:[[i*step,key,step*.8,Math.min(1,velocity*(s==='x'?.78:s==='X'?1:+s/9))]]);
}
function helpers(variant='main'){
  const h={variant,pitch,chord,transform,repeat,pattern,seedFor,conduct,rap:Rap.track,sound:Signal.sound,spectrum:Spectrum,fields:Fields,search:Search,resonance:Resonance,...choices(),
    rng:key=>{const r=I.noise(seedFor(key));return ()=>.5+.5*r()}};
  h.texture=Texture;
  h.soul=Soul;
  h.ensemble=spec=>Ensemble.ensemble(h,spec);
  h.counterline=spec=>Polyphony.counterline(h,spec);
  return h;
}
function clockFor(score){
  const lead=num(score.lead??.35,'lead seconds',0);
  const rows=score.tempo??[[0,score.bpm??96]];
  assert(Array.isArray(rows)&&rows.length&&rows[0][0]===0,'Tempo must begin at beat 0');
  let at=0,sec=lead,rate=0;
  const map=rows.map(([beat,bpm],i)=>{
    num(beat,'Tempo beat',0);num(bpm,'Tempo',1,999);
    assert(!i||beat>at,'Tempo beats must increase');
    sec+=(beat-at)*rate;at=beat;rate=60/bpm;
    return {beat,sec,rate,bpm};
  });
  function time(b){
    num(b,'Beat');
    let i=map.length-1;while(i>0&&b<map[i].beat)i--;
    const q=map[i];return q.sec+(b-q.beat)*q.rate;
  }
  // Invert the tempo map for controllers sampled in audio time. A pickup
  // before beat zero uses the opening tempo just like time().
  function beatAt(t){
    num(t,'Seconds');
    let lo=0,hi=map.length;
    while(hi>lo+1){
      const i=(lo+hi)>>>1;
      if(map[i].sec>t)hi=i;else lo=i;
    }
    const q=map[lo];return q.beat+(t-q.sec)/q.rate;
  }
  return {map,time,lead,beatAt};
}
function compile(score){
  assert(score&&typeof score==='object'&&score.tracks,'Score needs a tracks object');
  const {time,map,lead,beatAt}=clockFor(score),seed=score.seed??731;
  const tracks=[],sections=[],voices=[],consonants=[],attacks=[],stage=Stage.hall(score.stage);
  const stemIds=new Set(['roomfx']),ids=new Set(Object.keys(score.tracks));
  let end=0;
  function extend(t){end=Math.max(t,end)}
  for(const [id,tr] of Object.entries(score.tracks)){
    assert(clean.test(id),'Use a short track ID with letters, digits, - or _');
    assert(!stemIds.has(id.toLowerCase()),'Duplicate or reserved stem name '+id+' (case insensitive, roomFX is reserved)');
    stemIds.add(id.toLowerCase());
    const {instrument}=tr;
    const signal=typeof tr.signal==='function';
    if(signal)assert(instrument==null&&tr.lines==null&&tr.events==null,id+' signal is the source. Omit instrument, lines and events.');
    const phrase=!!instrument&&typeof instrument==='object'&&typeof instrument.play==='function';
    assert(signal||names.includes(instrument)||typeof instrument==='function'||phrase,id+' needs signal() or an instrument from '+names.join(', ')+', a note function or a phrase player with play()');
    const kind=signal?'signal':phrase?'phrase':typeof instrument==='function'?'custom':instrument;
    const gain=num(tr.gain??0,id+' gain',-180,48);
    const pan=num(tr.pan??0,id+' pan',-1,1);
    const seat=Stage.position(stage,tr.seat,id,tr.spot);
    const send=tr.send===undefined&&seat?stage.ambience:tr.send==null?null:num(tr.send,id+' room send',-180,12);
    const autom=(tr.automation??[]).map(([beat,db])=>[time(beat),num(db,'automation dB',-180,36)]);
    assert(autom.every((x,k)=>!k||x[0]>autom[k-1][0]),id+' automation points must increase in time');
    const events=[],lines=[];
    let speech;
    if(signal){
      // Signal functions can run continuously, with no triggering events.
    }else if(kind==='voice'){
      assert(Array.isArray(tr.lines)&&tr.lines.length&&!tr.events,id+' needs vocal lines');
      for(const line of tr.lines){
        const at=num(line.at,id+' phrase beat');
        let beat=at;
        const notes=line.notes.map(([key,dur])=>{
          num(dur,id+' note length',.001);
          const start=beat;beat+=dur;
          return [pitch(key),time(beat)-time(start)];
        });
        const settings={lexicon:score.lexicon,...tr.params,...line};
        const groups=line.groups||notes.map(()=>1);
        const seedLine=line.seed??seedFor(seed,id,at);
        let plan;
        try{
          plan=I.plan({...settings,words:line.words,groups,notes,bpm:60,seed:seedLine,
            expression:num(settings.expression??.8,'expression',0,1),vibrato:num(settings.vibrato??.77,'vibrato',0,2),
            scale:num(settings.scale??1,'vocal size',.65,1.5),air:num(settings.air??.245,'air',0,1),
            intensity:num(settings.intensity??.72,'intensity',0,1),fracture:num(settings.fracture??0,'fracture',0,1)});
        }catch(err){throw Error(id+' beat '+at+' ('+line.words+'): '+err.message)}
        const offset=time(at)-plan.notes[0].start;
        assert(offset+plan.events[0].start>=-1e-6,id+' onset truncated. Increase lead by '+(-(offset+plan.events[0].start)).toFixed(3)+' s');
        const start=offset+plan.events[0].start,stop=offset+plan.ts;
        lines.push({offset,at,settings,plan,start,stop});
        voices.push({track:id,start,stop,words:line.words,syll:plan.syll.map((x,j)=>({word:x.word,begin:offset+x.begin,end:offset+(plan.syll[j+1]?.begin??plan.ts)}))});
        for(const e of plan.events)if(e.type==='consonant')consonants.push({track:id,word:e.word,key:e.key,start:offset+e.start,end:offset+e.end});
        extend(beat);
      }
    }else{
      assert(Array.isArray(tr.events)&&!tr.lines,id+' needs events. Each event is [beat, pitch, duration, velocity, options]');
      for(const [k,ev] of tr.events.entries()){
        const label=id+' event '+k;
        assert(Array.isArray(ev)&&ev.length>=3,label+' is incomplete');
        const [b,value,d,v=.7,extra={}]=ev;
        num(b,label+' beat');num(d,label+' duration',.0001);num(v,label+' velocity',0,1);
        assert(extra&&typeof extra==='object'&&!Array.isArray(extra),label+' options should be an object');
        const params={...tr.params,...extra};
        const t=time(b)+(params.offset??0);
        num(t,label+' time, increase lead to allow pickups',0);
        const len=time(b+d)-time(b);
        const keys=Array.isArray(value)?value:[value];
        assert(keys.length,label+' has an empty chord');
        for(const x of keys){
          const p=pitch(x);
          if(kind===Performer.name)num(p,label+' pitch',36,76);
          else if(kind===Upright.name)num(p,label+' pitch',28,67);
          else if(kind===Guitar.name)num(p,label+' pitch',40,88);
          else if(kind==='wood'||kind==='bell')num(p,label+' pitch',36,96);
          else if(kind!=='custom'&&kind!=='phrase')num(p,label+' pitch',21,108);
          const noteSeed=extra.seed??seedFor(seed,id,b,p);
          if(!v)continue;
          events.push({...params,t,beat:b,pitch:p,dur:len,len,velocity:v,seed:noteSeed});
          attacks.push({track:id,beat:b,time:t,pitch:p,velocity:v});
        }
        extend(b+d);
      }
      events.sort((a,b)=>a.t-b.t||a.pitch-b.pitch);
      // Use the actual instrument planners here too. Work on copies so that
      // computed defaults and playing instructions cannot leak into the score.
      const player=phrase?instrument:Players[kind];
      try{
        const ctx={params:tr.params??{},seed:seedFor(seed,id),time,beatAt};
        if(player?.check)player.check(events.map(e=>({...e})),I,ctx);
        if(phrase&&player.name==='rap'&&typeof player.plan==='function'){
          if(tr.protect)throw Error('Put protect on the accompaniment, not the voice');
          speech=player.plan(events.map(e=>({...e})),I,ctx);
          const {syllables,phones}=speech;
          if(syllables.length){
            const syll=syllables.map(s=>({word:s.word,begin:s.begin,end:s.stop}));
            voices.push({track:id,start:syll[0].begin,stop:syll.at(-1).end,words:syll.map(s=>s.word).join(' '),syll});
            for(const p of phones)if(!p.vowel)
              consonants.push({track:id,word:syll[p.syllable].word,key:p.key,start:p.start,end:p.end});
          }
        }
        if(kind===Guitar.name)Guitar.fingering(events,tr.params);
      }catch(e){throw Error(id+' — '+e.message)}
    }
    if(tr.edits!=null){
      try{Edits.splice(null,tr.edits,time,I)}
      catch(e){throw Error(id+' — '+e.message)}
      for(const [at,,len] of tr.edits)extend(at+len);
    }
    tracks.push({id,tr,kind,gain,pan,send,autom,events,lines,speech,duck:Duck.config(tr.duck,id,ids),seat});
  }
  const hasSignals=tracks.some(track=>track.kind==='signal');
  if(hasSignals&&end<=0)assert(Number.isFinite(score.end)&&score.end>0,'Give a signal score an end beat or use sound(seconds, tracks)');
  assert(tracks.length&&(end>0||hasSignals),'Score contains no playable events');
  const beats=num(score.end??end,'end beat',end-1e-6);
  for(const sec of (score.sections??[[0,'Opening']])){
    const [at,name,focus]=Array.isArray(sec)?sec:[sec.at,sec.name,sec.focus];
    assert(typeof name==='string'&&name, 'Section needs a name');
    if(focus!=null){
      const ids=[].concat(focus);
      assert(ids.length&&new Set(ids).size===ids.length&&ids.every(id=>tracks.some(t=>t.id===id)),'Unknown focus track or duplicate '+focus);
    }
    num(at,'section beat',0,beats);
    assert(!sections.length||at>sections.at(-1).at,'Section beats must increase');
    sections.push({at,t:time(at),name,focus});
  }
  const duration=time(beats)+num(score.tail??2,'tail seconds',0);
  assert(attacks.every(a=>a.time<duration),'Note offset starts beyond duration, increase end or tail');
  const roomDuck=Duck.config(score.room?.duck,'roomFX',ids);
  const insert=tracks.some(t=>t.tr.process!=null||t.tr.sidechain!=null);
  const signals=hasSignals||insert?Signal.validate(tracks,duration):null;
  return {score,tracks,seed,sections,voices,consonants,attacks,duration,lead,beats,time,beatAt,tempo:map,roomDuck,stage,signals};
}
module.exports={names,compile,helpers,seedFor,clean};

return module.exports})();
bundle[70]=(()=>{const module={exports:{}};
// Two-edge glottal oscillator with inertial airflow and source-loading resonances.
// Usage: Detail.sing(plan, Instrument.performing(plan)). No samples or fitted weights.
const Detail=(()=>{
'use strict';
const sr=48000, tau=2*Math.PI;
const clamp=(v,a=0,b=1)=>Math.min(b, Math.max(a,v));
const lerp=(a,b,t)=>a+(b-a)*t;
const hz=midi=>440*2**((midi-69)/12);
function random(seed,n){
  let x=Math.imul(n+1,0x9e3779b1)^seed;
  return ()=>{x^=x<<13;x^=x>>>17;x^=x<<5;return (x>>>0)/2147483648-1};
}
class Resonance {
  constructor(){this.x=this.y=this.p=this.q=0}
  set(freq,width){
    const r=Math.exp(-Math.PI*width/sr);
    this.a=2*r*Math.cos(tau*freq/sr);this.b=-r*r;
    this.dc=1-this.a-this.b;this.band=.5*(1+this.b);
  }
  tick(s){
    const z=this.dc*s+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=z;return z;
  }
  pressure(s){
    const z=this.band*(s-this.q)+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=z;this.q=this.p;this.p=s;return z;
  }
}
function aperture(a,b,k){
  // Smooth lesser opening of the lower and upper margins. The two surfaces
  // differ by a small phase delay. Negative displacement indicates contact.
  const v=.5*(a+b-Math.sqrt((a-b)**2+k*k));
  return .5*(v+Math.sqrt(v*v+k*k));
}
// Controls accept numbers in [0,1] or functions (seconds,frame) => number.
// Slew changes so a score can step from one setting to another without clicks.
const defaults=Object.freeze({presence:.55,breath:.38,body:.50,ring:.50,variation:.50});
function control(opts,key){
  const knob=opts[key]??defaults[key];
  let value;
  return frame=>{
    const next=typeof knob==='function'?knob(frame.t,frame):knob;
    if(!Number.isFinite(next))throw Error('Expected a finite '+key+' at '+frame.t);
    if(value===undefined)value=clamp(next);
    else value+=.062*(clamp(next)-value);
    return value;
  };
}
function sing(p,frames,opts={}){
  const {s}=p;
  const mode=opts.mode||'voice';
  if(!['voice','source','consonants'].includes(mode))throw Error('Expected voice, source or consonants');
  const mids=control(opts,'presence'),windLevel=control(opts,'breath'),
    warmth=control(opts,'body'),closure=control(opts,'ring'),movement=control(opts,'variation');
  const out=new Float64Array(Math.round(p.duration*sr));
  const fric=random(s.seed,2),vibrate=random(s.seed,7),turb=random(s.seed,8);
  if(!frames||frames.length<Math.ceil(out.length/48)+1)
    throw Error('Expected performance frames every millisecond, including the endpoint');
  const vowels=[0,1,2,3,4].map(()=>new Resonance()),width=[127,141,168,205,255];
  const trachea=new Resonance(),load1=new Resonance(),load2=new Resonance();
  const oral2=new Resonance(),oral3=new Resonance(),oral4=new Resonance();
  const focus=new Resonance(),throat=new Resonance(),belt=new Resonance(),spark=new Resonance(),air=new Resonance(),top=new Resonance();
  const nasal1=new Resonance(),nasal2=new Resonance(),nasal3=new Resonance(),jet=new Resonance();
  nasal1.set(280,114);nasal2.set(1150,173);nasal3.set(2280,236);
  trachea.set(635*s.scale,157);
  let phase=0,delta=1,amp=1,target=1,shift=0,slide=0;
  let u=0,P=0,prev=0,smooth=0,jetState=0,wind=0,hs=0,vs=0;
  const drift=random(s.seed,52),gust=random(s.seed,53);
  let brightP=0,register=0,balance=0,vocalEnv=1,drift1=0,drift2=0;
  let wobble=0,fast=0,airGlow=0;
  const palate=new Resonance(),body1=new Resonance(),body2=new Resonance();
  const airTop=new Resonance(),airLow=new Resonance();
  let smoothed=frames[0].pitch,tick=0,nidx=0,sidx=0,breath=0,nasal=0,old=0,hp=0,sq=1,slew=0;
  for(let n=0,i=0;i<out.length;n++){
    const g=frames[n],h=frames[n+1];
    const start=hz(g.pitch),end=hz(h.pitch);
    const t=g.t;
    const presence=mids(g),amount=windLevel(g),massControl=warmth(g),ring=closure(g),variation=movement(g);
    // A high ring value makes the opening asymmetric and the closure sharper.
    // Keep turbulence at the lips on separate controls from the fold noise.
    const contact=1.05-.70*ring,skew=-.25-1.22*ring,opening=-.026-.134*ring;
    const edge=.58+.92*ring,adduct=.26+.33*ring,level=1.20-.16*(ring-.50);
    const airiness=.086+.875*amount,airEdge=.16+4.23*amount;
    const projection=.43+.95*presence,chest=.39+1.53*presence,bite=.28+.57*presence;
    const treble=.46+.47*presence,body=.58+.83*massControl,spill=.117+.12*massControl;
    const head=.95-.47*massControl,widths=1.02+.15*massControl;
    const randomize=1.48*variation,express=.24+.69*variation,clear=.34*variation,shimmer=.44*variation;
    while(nidx+1<p.notes.length && p.notes[nidx+1].start<t)nidx++;
    while(sidx+1<p.syll.length && p.syll[sidx+1].start<t)sidx++;
    const note=p.notes[nidx],syll=p.syll[sidx],at=t-note.start,left=note.dur-at;
    const ex=s.expression*express;
    const begin=1-clamp(at/.18),late=1-clamp(left/.25);
    const arch=Math.sin(Math.PI*clamp(at/note.dur));
    smoothed+=.014*(g.pitch-smoothed);
    const pitchDiff=clamp(g.pitch-smoothed,-2,2);
    tick+=.00520*tau*(1+.056*Math.sin(3*t+.35)+.041*Math.sin(18.6*t-.14));
    const roll=Math.sin(tick-.56)*clamp((at-.23)/.41)*clamp((left-.06)/.28);

    const load=.17*Math.sin(4.19*t+.21)+.24*Math.sin(8.3*t+1.84)+.42*Math.sin(1.71*t-.66);
    const animated=ex*(.15*pitchDiff+.17*arch-.18*late+.075*roll+.145*load);
    const e=clamp(g.force+animated,.08,1);
    const v=g.form.slice(),vowel=/^[A-Z]/.test(g.phone);
    for(let k=0;k<5;k++)v[k]*=1+head*[.06,.085,.118,.105,.12][k];

    const jaw=ex*(.47*load+.32*arch-.19*late+.27*pitchDiff+.055*roll)*clamp(Math.min((t-syll.start)*23,(syll.end-t)*23));
    if(vowel){
      v[0]=Math.max(start*1.025,v[0]+jaw*135);
      v[1]+=jaw*.16*(1650-v[1]);v[2]+=jaw*82;v[3]-=jaw*62;
    }
    const magnitude=1+ex*(-.30*late-.16*begin+.09*arch+.125*load+.076*roll);
    const escape=ex*(.17*late+.12*begin+.24*(1-e));
    const pressure=ex*(.51*e+.18*arch+.126*load+.12*roll-.22*late);

    const vowelAge=t-syll.start, toRelease=syll.end-t;
    const atOnset=clamp(1-Math.abs(vowelAge-.025)/.096);
    const joined=clamp(Math.min(vowelAge,toRelease)/.056);
    const vowelEnd=clamp((.22-toRelease)/.22)*joined;
    const egress=clamp((t-p.ts+.26)/.33);
    // Three timescales of tension variation influence adduction and slope.
    drift1+=.095*(drift()-drift1);drift2+=.033*(drift1-drift2);
    const dynamic=randomize*s.expression;
    const color=dynamic*(.68*drift2+.16*drift1+.086*load);
    const mod=dynamic*(.06*Math.sin(12.5*t+.69*load)+.071*Math.cos(5.71*t)+.17*roll);
    const airGoal=(.11+.18*(1-e)+.47*vowelEnd+.51*atOnset+.74*egress)*(.88+color+.37*mod);
    // The tract follows the opening and smooths out note boundaries.
    vocalEnv+=.14*((vowel?magnitude:1)-vocalEnv);
    register+=.06*((e*.60+.205*arch+.15*(1-escape)+color)-register);
    balance+=.12*((.96-.31*egress+.21*atOnset+mod+.21*load)-balance);
    const force=g.force,soft=g.air;
    palate.set(.59*v[1]+.28*v[0]+530,655);
    body1.set(.55*v[0]+680,466); body2.set(.3*v[2]+764,580);
    airTop.set(11320+74*mod+66*load,3360);airLow.set(6320+78*load+420*e,2680);
    for(let m=0;m<5;m++)vowels[m].set(v[m],width[m]*widths*(1+.38*soft-.125*force));
    oral2.set(v[1],225+66*soft);oral3.set(v[2],244+74*soft);oral4.set(v[3],275+92*soft);
    const musculature=(v[3]/3500)**.69;
    focus.set(1260*musculature,1010);throat.set(2080*musculature,1340);
    belt.set(3080*musculature,850);spark.set(6350*musculature,1280);
    air.set(8320*musculature,2420);top.set(12200*musculature,3750);
    jet.set(g.source,.48*g.source);
    load1.set(v[0],118+100*soft);load2.set(v[1],158+105*soft);
    for(let j=0;j<48&&i<out.length;j++,i++){
      const a=j/48,f=lerp(start,end,a),power=e,asp=lerp(g.air,h.air,a)+escape;
      const voice=lerp(g.voice,h.voice,a),ampGain=lerp(g.magnitude,h.magnitude,a)*vocalEnv;
      const bend=lerp(g.bend,h.bend,a);
      phase+=f/sr*delta;
      if(phase>=1){
        phase-=1;
        delta=1+vibrate()*(.006*s.expression*clear+.094*bend);
        target=1+vibrate()*shimmer*(.073*s.expression+.52*bend);
        slide=vibrate()*(.014*s.expression*clear+.126*bend);
        fast=vibrate()*.031*dynamic;
      }
      amp+=.009*(target-amp);
      shift+=.013*(slide-shift);
      const fNorm=clamp((f-145)/275);
      wobble+=.012*(fast-wobble);
      const elasticity=clamp(.51+color+.45*mod+wobble+power*.43-.46*asp-.21*fNorm+.032*s.expression*Math.sin(18*g.t)+shift,.03,.975);
      const lag=.043+.052*elasticity;
      const angle=tau*(phase-.46);
      const phi=angle+skew*(.14+.27*elasticity)*Math.cos(angle);
      const gap=clamp(.85-.53*elasticity+opening+adduct*(.31-pressure),-.13,.98);
      const d=tau*.5*lag;
      const lower=gap+Math.cos(phi+d),upper=gap+Math.cos(phi-d);
      const o=aperture(lower,upper,.095*contact)/(1+gap);
      const area= (.20+(.42*asp+.38*bend)**2)+(14.5-3.4*fNorm)*o*amp; // mm²
      // Flow in mL/s. jet speed U/A comes out in m/s, pressure in pascal.
      // Backward Euler for L dU/dt + R U + K |U| U = ΔP, solved analytically.
      const lung=(318+825*power)*(1-.42*bend);
      const mass=.0012*2.25/area+.000079; // Pa per (mL/s²)
      const linear=.35+29/(area*area*area);
      const loss=.756/(area*area);
      const rhs=Math.max(0,lung-P+mass*sr*u);
      const B=linear+mass*sr;
      const newU=2*rhs/(B+Math.sqrt(B*B+4*loss*rhs));
      const turn=(newU-u)*sr/f/385;
      u=newU;
      P=.60*(1.89*load1.pressure(u)+.825*load2.pressure(u)+.73*trachea.pressure(u));
      // Flow derivative drives a resonant filter. Incomplete closure softens
      // the high harmonics and increases aspiration during the open phase.
      slew+=(.24+.33*elasticity)*(turn-slew);
      const raw=turb();wind+=.32*(raw-wind);hs=.93*(hs+raw-vs);vs=raw;
      breath+=.48*(hs-breath);
      const noise=lerp(1,airiness,voice)*asp*(.15+1.28*o);
      const flare=(.58+.80*elasticity)*(turn-slew);
      const core=level*voice*(slew+edge*(.49+elasticity+color)*flare);
      const excitation=core+noise*wind*5.8;
      const exciteOral=core+.63*noise*(wind*5.8+breath*.9);
      const bright=exciteOral-prev;prev=exciteOral;
      const radiant=core+.34*noise*breath;
      const trans=radiant-brightP;brightP=radiant;
      const brightness=clamp(.59+.64*power-.175*asp,.56,1.2);
      // A broad group of short upper resonances carries the edge of the closing pulse.
      // Their high-frequency radiation follows the open tract and the aspiration envelope.
      const teeth=trans+.84*noise*breath;
      const weight=(.56+.64*brightness);
      const harmonic=chest*(.82+.27*register+.085*balance)*(1.40*focus.pressure(radiant)-.71*throat.pressure(radiant)*bite)
          +bite*brightness*(.87*belt.pressure(radiant));
      const detail=treble*weight*(1.42*spark.pressure(teeth)-1.05*air.pressure(teeth)+.65*top.pressure(teeth));
      let val=excitation;
      for(const filter of vowels)val=filter.tick(val);
      nasal+=.027*(val-nasal);
      const radiation=(oral2.tick(bright)*1.06-oral3.tick(bright)*.87+oral4.tick(bright)*.44)
        *(.69+.35*power)*clamp((v[1]-720)/555,.73,1.17);
      const fr=gust();airGlow+=.0034*(airGoal-airGlow);
      const plume=airGlow*airEdge*fr*(.88+o*.42)*(.76+.36*amp);
      const shimmerVoice=.62*airLow.pressure(plume)+.44*airTop.pressure(plume);
      const direct=(.41*body1.pressure(radiant)-.48*body2.pressure(radiant)+.54*palate.pressure(radiant));
      val=body*(.74-.055*register)*val+projection*(.41+.54*balance)*radiation
          +spill*core+.83*harmonic+.75*direct+detail*(.34+.57*register)+shimmerVoice;
      const hum=nasal1.tick(excitation)+nasal2.tick(bright)*.60+nasal3.tick(bright)*.24;
      const nas=lerp(g.nasal,h.nasal,a);
      val=lerp(val,nasal*.45+hum*.58,nas)*(1+.25*nas);
      const hiss=jet.tick(fric()),friction=(hiss-jetState)*9.1*lerp(g.turb,h.turb,a);
      jetState=hiss;
      smooth+=.31*(val-smooth);
      const wave=lerp(smooth,val,.91)+noise*breath*.48;
      let mix=ampGain*wave+friction*1.14;
      if(mode==='source')mix=4.4*excitation*ampGain;
      if(mode==='consonants')mix=friction;
      hp=mix-old+.997*hp;old=mix;
      sq+=.0006*(hp*hp-sq);
      out[i]=.012*hp/Math.sqrt(1+sq*.0038);
    }
  }
  return out;
}
return {sing,defaults};
})();
if(typeof module!=='undefined')module.exports=Detail;

return module.exports})();
bundle[71]=(()=>{const module={exports:{}};
// A dry, single singer. Each glottal cycle creates its own impulse response.
// The code below has no dependency on recordings or measured waveform data.
const Close=(()=>{
'use strict';
const sr=48000,pi=Math.PI,tau=2*pi;
const lim=(x,a=0,b=1)=>Math.min(b,Math.max(a,x)),mix=(a,b,r)=>a+r*(b-a);
const rise=(x,a,b)=>{const r=lim((x-a)/(b-a));return r*r*(3-2*r)};
const hz=midi=>440*2**((midi-69)/12);
function noise(seed,seq){
  let x=(seed^Math.imul(seq,0x9746b357))||376809;
  return ()=>{x^=x<<13;x^=x>>>17;x^=x<<5;return (x|0)/2147483648};
}
// In-place, unnormalised radix-2 DFT. Direction +1 is synthesis.
function transform(n){
  const S=new Float64Array(n>>1), C=S.slice(), R=new Int32Array(n);
  for(let i=0;i<n;i++){
    if(i<n/2){S[i]=Math.sin(tau*i/n);C[i]=Math.cos(tau*i/n)}
    R[i]=(R[i>>1]>>1)|((i&1)?(n>>1):0);
  }
  return (x,y,dir)=>{
    for(let i=0;i<n;i++){
      const j=R[i];if(i>=j)continue;
      let a=x[i],b=y[i];x[i]=x[j];y[i]=y[j];x[j]=a;y[j]=b;
    }
    for(let h=1;h<n;h*=2){
      const inc=n/(2*h);
      for(let j=0;j<n;j+=2*h){
        for(let k=j,m=0;k<j+h;k++,m+=inc){
          const a=C[m],b=dir*S[m],l=k+h;
          const z=x[l]*a-y[l]*b,w=x[l]*b+y[l]*a;
          x[l]=x[k]-z;y[l]=y[k]-w;x[k]+=z;y[k]+=w;
        }
      }
    }
  };
}
const defaults=Object.freeze({presence:.44,breath:.46,ring:.35,body:.57,variation:.44});
function controls(opts){
  const d={};
  return g=>{
    for(const k in defaults){
      const v=opts[k]??defaults[k],x=typeof v==='function'?v(g.t,g):v;
      if(!Number.isFinite(x))throw Error('Expected a finite '+k+' at '+g.t);
      d[k]=mix(d[k]??lim(x),lim(x),.07);
    }
    return d;
  }
}
// Close the glottis at a fractional sample. Place both the open and closed
// parts of this particular cycle on the timeline without rounding the pitch.
function source(n,p,out,opts){
  const {s}=p;
  const fft=transform(n),x=new Float64Array(n),y=x.slice();
  const air=noise(s.seed,981),cycle=noise(s.seed,912);
  const res=new Float64Array(12),inv=res.slice(),width=res.slice();
  const B=[82,105,138,166,225,305,471,590,765,970,1120,1540];
  const upper=[5410,6370,7480,8380,9550,10410,11450];
  const env=x.slice(),nh=n>>1;
  let tone=.5;
  return (t,g,a,period)=>{
    const {presence,ring,body,breath,variation}=a;
    const f0=sr/period,nas=lim(g.nasal),frac=t-Math.round(t),trunc=Math.round(t);
    const varAmt=variation*s.expression;
    const effort=lim(g.force),high=rise(f0,145,445),soft=lim(g.air/1.1),husky=breath;
    const adduction=lim(.22+.45*ring+.67*effort-.33*soft-.29*high-.24*nas+varAmt*.155*cycle());
    tone+=.28*(adduction-tone);
    const closure=lim(tone+.11*varAmt*cycle());
    const scale=lim(1.09-.138*(body-.5)+.044*high,.94,1.29);
    const v=g.form;
    const force=lim(g.voice);
    const aperture=lim((v[0]-310)/450),front=rise(v[1],1300,2200);
    const open=.186-.121*closure;
    const returnFreq=910+4800*closure**2+450*high;
    const delay=.341-.062*closure+.021*cycle()*varAmt;
    const attack=.135-.047*closure;
    // LF-like differentiated flow. Solve the rising exponential so the
    // opening and return lobes carry equal and opposite signed area.
    const variant=lim(.14+.75*closure+.12*lim((f0-188)/285),.07,1);
    const te=.748-.277*variant;
    const tp=te/(1.51-.285*variant);
    const q=Math.PI/tp;
    const qc=Math.cos(q*te),qs=Math.sin(q*te);
    const ret=.092-.082*variant;
    const last=1-te,tail=Math.exp(-last/ret);
    const endArea=ret-tail*last/(1-tail);
    let low=-3,highBound=35;
    for(let k=0;k<16;k++){
      const b=(low+highBound)/2;
      const area=(b*qs-q*qc+q*Math.exp(-b*te))/(-qs*(b*b+q*q));
      if(area>endArea)low=b;else highBound=b;
    }
    const beta=(low+highBound)/2;
    const offset=q*Math.exp(-beta*te);
    const gain=(beta*beta+q*q)/(q*(Math.exp(beta*tp)+1));
    const entryScale=gain*Math.exp(beta*te);
    const retScale=entryScale*qs/(1-tail);

    const color=.66+.14*presence-.072*soft;
    const bright=.27+.86*presence+.27*closure;
    for(let j=0;j<12;j++){
      const ratio=(j<5?[.76,.91,1,1.07,1.08][j]:1);
      let f=(j<5?v[j]:upper[j-5]*s.scale)*(1+ratio*(scale-1));
      if(j===0)f=mix(Math.max(f,f0*1.04),Math.max(273*s.scale,f0*.99),nas);
      if(j===1)f=mix(f,(g.phone==='ng'?1910:g.phone==='m'?915:1240)*s.scale,nas*.67);
      if(j===2)f=mix(f,2390*s.scale,nas*.54);
      f*=1+varAmt*(j>1?.010:.004)*cycle();
      res[j]=Math.max(j?res[j-1]+(j<5?300:510)*s.scale:135,f);
      inv[j]=1/(res[j]**2);
      width[j]=(B[j]*(.95+.42*soft+.21*high)+Math.min(1,nas)*65)*inv[j];
    }
    // One finite packet of turbulence just before this cycle's closing gesture.
    x.fill(0);y.fill(0);
    const len=Math.min(n*.61,period*.96);
    let sum=0;
    for(let k=0;k<len;k++){
      const w=.49-.45*Math.cos(tau*k/len);
      const i=Math.round(k-.81*len)&(n-1);
      x[i]=air()*w;sum+=w*w;
    }
    fft(x,y,-1);
    const voiced=force*(1+.098*varAmt*cycle());
    const power=.007+.076*husky+.073*soft;
    const flow=(power*(.15+.49*soft)+.105*lim(g.air-1,.0,1.4)+.17*(1-force))*(1-.71*nas);
    const rawStrength=flow*Math.sqrt(3/sum);
    const tract=1/(s.scale*scale);
    let sumH=0,sumN=0;
    const cutoff=Math.min(16200,11000/tract);
    for(let i=1;i<nh;i++){
      const f=i*sr/n,ff=f*f,ft=f*tract,h=f/f0;
      if(f>=cutoff){x[i]=y[i]=x[n-i]=y[n-i]=env[i]=0;continue}
      // Cascade the tract poles, then allow leakage and radiation losses.
      let pr=1,qi=0;
      for(let j=0;j<12;j++){
        const re=1-ff*inv[j],im=f*width[j];
        const b=pr*re-qi*im;
        qi=qi*re+pr*im;pr=b;
      }
      const loss=pr*pr+qi*qi;
      // Approximate the first two terms of the omitted high poles in
      // log magnitude. A broad floor above F2 softens high vowel contrasts.
      const a=ft*ft/12000000;
      const taper=1-rise(ft,8270,11000);
      const correction=Math.exp(color*a*(1+.014*a));
      const anti=1-nas*(.68/(1+((ft-726)/170)**2)+.48/(1+((ft-1840)/215)**2));
      const bodyTone=1.03+.14*lim((ft-150)/290)*(1-rise(ft,630,1400));
      const boost=1+.26*rise(ft,2200,3300)*(1-rise(ft,3700,7200));
      const spectral=correction*taper*loss**(-.5*(1+color))*anti*(1+(bright-1)*rise(ft,820,2680))*bodyTone*boost;
      const oral=Math.sqrt(loss)*spectral;
      const ceiling=4.45+.85*aperture;
      const wall=.58+.31*rise(ft,2600,5100);
      const diff=rise(ft,980,2410);
      const wave=oral**2;
      const flat=Math.sqrt((wave+wall**2)/(1+wave/(ceiling**2)));
      const adjusted=mix(oral,flat*taper,diff*(.76+.12*front));
      const ratio=adjusted/Math.max(Math.sqrt(loss),1e-16);
      pr*=ratio;qi*=-ratio;
      const off=-tau*f*frac/sr;
      const co=Math.cos(off),si=Math.sin(off);
      const z=pr*co-qi*si;
      qi=pr*si+qi*co;pr=z;
      // Evaluate the Fourier integral of the two lobes analytically,
      // referenced to peak closing speed, then add a smoother contact
      // component with a Gaussian opening and a two-pole return.
      const w=tau*h;
      const xr=beta*qs-q*qc+offset*Math.cos(w*te);
      const xi=-w*qs+offset*Math.sin(w*te);
      const dr=beta*beta+q*q-w*w,di=-2*w*beta,den=dr*dr+di*di;
      const y1r=entryScale*(xr*dr+xi*di)/den;
      const y1i=entryScale*(xi*dr-xr*di)/den;
      const E=Math.cos(w*last),D=Math.sin(w*last);
      const ar=1-tail*E,ai=tail*D;
      const r=w*ret;
      const y2r=retScale*(ret*(ar+r*ai)/(1+r*r)-tail*D/w);
      const y2i=retScale*(ret*(ai-r*ar)/(1+r*r)+tail*(1-E)/w);
      const entry=h<8?Math.exp(-.5*(attack*w)**2):0;
      const u=w*open,vv=f/returnFreq;
      const d=(1+u*u)*(1+vv*vv);
      const share=lim(.38+.27*closure+.18*aperture-.11*nas);
      const reC=entry*Math.cos(w*delay)-(1-u*vv)/d;
      const imC=entry*Math.sin(w*delay)+(u+vv)/d;
      let re=mix(.67*(y1r+y2r),reC,share),im=mix(.67*(y1i+y2i),imC,share);
      env[i]=(re*re+im*im)*(pr*pr+qi*qi);
      const salt=1+.47*(1-closure)*rise(f,2200,6500);
      const nscale=rawStrength*(.74+.15*rise(f,100,1600))*salt/Math.sqrt(1+(f/4300)**2)*(1-.25*(1-force));
      const leakage=lim((ft-1300)/2400)*.18+.21-.14*rise(f,2600,7340);
      const lossFactor=(Math.sqrt(pr*pr+qi*qi)+.015);
      const weight=1+.22*rise(ft,1600,6300)*(1-.45*front);
      const hiss=nscale*(.88+rise(ft,1250,7200)*.23)*lossFactor**(-leakage)*weight;
      const nr=x[i]*hiss,ni=y[i]*hiss;
      re=voiced*re+nr;im=voiced*im+ni;
      sumN+=hiss*hiss*sum/3*(pr*pr+qi*qi);
      if(opts.mode==='source'){pr=co;qi=si}
      x[i]=x[n-i]=re*pr-im*qi;y[i]=re*qi+im*pr;y[n-i]=-y[i];
    }
    for(let j=n/period;j<nh;j+=n/period){
      const k=Math.floor(j);
      sumH+=mix(env[k],env[k+1]||0,j-k);
    }
    x[nh]=y[nh]=x[0]=y[0]=0;
    fft(x,y,1);
    // Harmonics sample the envelope. Aperiodic power sees the whole spectrum.
    const scaleRms=Math.sqrt(2*sumH+1.65*period*sumN/n+1e-5);
    const amp=.062*period/n/scaleRms*lim((scaleRms/3)**.32,.62,1.37)*(1+.09*nas)*(.81+.23*aperture)*(.67+.33*force);
    const lower=Math.round(Math.min(period*1.13,n*.36));
    for(let k=Math.max(-lower,-trunc);k<Math.min(n-lower,out.length-trunc);k++)
      out[trunc+k]+=amp*x[k&(n-1)]*rise(k,-lower,-.82*lower)*(1-rise(k,.72*(n-lower),n-lower));
  };
}
class Jet{
  x=0;y=0;p=0;q=0;
  set(hz,width){
    const r=Math.exp(-pi*width/sr);
    this.a=2*r*Math.cos(tau*hz/sr);this.b=-r*r;
    this.g=.5*(1-r*r)*Math.sqrt(6*sr/(tau*width));
  }
  tick(s){
    const z=this.g*(s-this.q)+this.a*this.y+this.b*this.x;
    this.x=this.y;this.y=z;this.q=this.p;this.p=s;return z;
  }
}
// Nominal level and five weights, from the lips to the high sibilant bands.
// The score supplies the burst envelopes and moving velar frequencies.
const sparks={
  s: [.037,.12,.24,.57,1.17,.94],
  z: [.041,.21,.39,.64,.91,.71],
  sh:[.019,.24,.77,1.22,.52,.33],
  f: [.023,.28,.36,.48,.75,.65],
  v: [.008,.81,.66,.39,.26,.22],
  th:[.022,.32,.43,.49,.67,.51],
  dh:[.014,.42,.46,.49,.58,.55],
  p: [.013,.98,.71,.43,.35,.42],
  b: [.009,.99,.71,.33,.19,.28],
  t: [.041,.17,.36,.66,.93,.81],
  d: [.028,.27,.52,.89,.74,.54],
  k: [.013,.46,.97,.54,.29,.26],
  g: [.0083,.62,.96,.52,.21,.19]
};
function jets(p){
  const {s}=p;
  const bands=Array.from({length:5},()=>new Jet());
  const r=noise(s.seed,43),r2=noise(s.seed,57),shape=noise(s.seed,411);
  let current=null,prosody=.95;
  return (g,h,i,out)=>{
    if(Object.hasOwn(sparks,g.phone))current=g.phone;
    if(g.turb===0&&h.turb===0)return;
    const k=Object.hasOwn(sparks,g.phone)?g.phone:Object.hasOwn(sparks,h.phone)?h.phone:current;
    if(!k)return;
    const q=sparks[k],f=tau*g.t;
    const center=g.source;
    const z=.968+.07*Math.sin(f*6.54+.17)+.04*Math.sin(f*4.17+1.7);
    const sibilant=k==='s'||k==='z',velar=k==='g'||k==='k',labial=k==='b'||k==='p';
    const shift=s.scale**.39*z;
    prosody+=.13*(shape()-prosody);
    const weight=1+(.33*prosody+.128*Math.sin(f*8.22+.41)+.063*Math.sin(f*14.8+2.32))*s.expression;
    const gain=q[0]*weight;
    bands[0].set((labial?930:1450)*shift,labial?1260:920);
    bands[1].set((velar?center:2530)*shift,velar?840:1220);
    bands[2].set((k==='sh'?3420:sibilant?5050:4150)*shift,k==='sh'?1340:1780);
    bands[3].set((sibilant?6820:6090)*shift,sibilant?2040:2430);
    bands[4].set((sibilant?9810:9470)*shift,3860);
    for(let j=0;j<48&&i+j<out.length;j++){
      const v=r(),u=r2();
      const air=bands[0].tick(v)*q[1]+bands[1].tick(u)*q[2]+bands[2].tick(v)*q[3]
        +bands[3].tick(u)*q[4]+bands[4].tick(v)*q[5];
      out[i+j]=gain*air*mix(g.turb,h.turb,j/48);
    }
  }
}
// Phrase pressure, pitch, breath and lip opening are coupled, with slower
// tension changes and faster tremor under the note-by-note articulation.
function annotate(p,frames,opts){
  const {s,syll,notes}=p;
  const rnd=noise(s.seed,664),gesture=noise(s.seed,661);
  const aspects=notes.map(()=>({
    stress:gesture()*.9,nudge:gesture()*.135,lilt:.33+.22*gesture(),
    onset:.143+.051*gesture(),rate:5.55+.46*gesture(),
    depth:.37+.127*gesture(),size:gesture()*.013
  }));
  let ni=0,si=0,vib=rnd()*pi;
  let change=0,drift=0,pitch=0,effort=.6;
  let modulation=0,breath=0,mouth0=0,mouth1=0;
  let wander=0,power=0,tremble=0,pitchLag=frames[0].pitch;
  const output=[],control=controls(opts);
  for(let i=0;i<frames.length;i++){
    const g=frames[i],{t}=g;
    const a=control(g),x=s.expression*.96;
    while(ni<notes.length-1&&notes[ni+1].start<t)ni++;
    while(si<syll.length-1&&syll[si+1].begin<t)si++;
    const sy=syll[si],n=notes[ni];
    const style=aspects[ni],span=sy.end-sy.start;
    const age=t-sy.start,rest=sy.end-t,at=t-n.start,left=n.dur-at,progress=lim(age/span);
    const open=lim((g.form[0]-320)/450);
    const attack=rise(age,-.082,-.022)*(1-rise(age,-.006,Math.min(.51*span,style.onset)));
    const release=(1-rise(rest,-.016,Math.min(.38*span,.14)))*rise(rest,-.096,-.036);
    const depart=1-rise(p.ts-t,.036,.295);
    const before=notes[ni-1];
    const gap=before?n.p-before.p:0;
    const reach=rise(at,-.045,.02)*(1-rise(at,.035,.138));
    const loose=1-rise(left,-.02,Math.min(.14,n.dur*.35));
    const held=rise(at,.115,.43)*(1-rise(t,n.start+n.dur-.175,n.start+n.dur+.025));
    change+=.032*(style.stress-change);
    wander+=.041*(rnd()-wander);drift+=.014*(rnd()-drift);tremble+=.126*(rnd()-tremble);
    power+=.074*(wander-power);
    pitchLag+=.028*(g.pitch-pitchLag);
    const strain=lim((g.pitch-pitchLag)/1.8,-1,1);
    vib+=tau*.001*(style.rate+.54*drift+.154*Math.sin(9.2*t));
    const vibrato=held*s.vibrato;
    const vibrate=vibrato*(Math.sin(vib)+.105*Math.sin(2*vib+.19));
    const slope=style.nudge+style.lilt*(.37-lim(at/n.dur))+.064*Math.sin(16*t+1.02);
    const stressed=style.stress*.093+.18*rise(n.p,52,67);
    const onset=(sy.start===n.start?.85:.24)*attack;
    const soften=lim(.5*attack+.46*release+.58*depart+.12*loose+.31*Math.abs(strain));
    const pitchTarget=slope+.141*change+1.08*drift+.816*wander+.198*tremble+vibrate*style.depth
     -.57*onset-.18*release-.56*depart+.19*reach*Math.sign(gap)+.082*strain;
    pitch+=.102*(pitchTarget-pitch);
    const drive=.096*change+.41*power+.71*drift+.062*Math.sin(t*8.28+.29)+.112*vibrate+.08*strain;
    const arch=Math.sin(Math.PI*progress**.81);
    const press=drive+stressed+.116*arch-.48*soften+.043*open;
    effort+=.063*(press-effort);
    modulation+=.15*((.158*change+.116*arch-.25*soften+.56*power+.12*vibrate+.061*strain)-modulation);
    breath+=.066*((.816*soften-.43*drive+.041*change)-breath);
    const jaw=.12*change+.81*power+.36*drift+.16*arch-.18*soften+.25*strain+.08*vibrate;
    const lip=style.size+.012*change+.034*power+.025*drift-.014*arch+.016*soften-.01*strain;
    mouth0+=.07*(jaw-mouth0);mouth1+=.082*(lip-mouth1);
    const form=g.form.slice();
    const env=lim(Math.min(age+.006,rest+.009)/.068);
    for(let j=0;j<5;j++)form[j]*=1+x*mouth1;
    form[0]+=x*132*env*mouth0;
    form[1]+=x*env*((1480-form[1])*.15*mouth0+84*drift+68*power);
    form[2]+=x*env*70*mouth0;
    form[3]+=x*env*91*drive;
    const strength=lim(g.force+x*effort);
    const mag=g.magnitude*lim(1+x*modulation,.4,1.35);
    output.push({...g,a:{...a},magnitude:mag,form,pitch:g.pitch+x*pitch,air:Math.max(.02,g.air+x*breath),force:strength});
  }
  return output;
}

// Coarticulation. Anticipate consonants and diphthongs in the mouth,
// preserving the scored note and consonant times.
function articulate(p,frames){
  const {s,events,syll}=p;
  const x=s.expression,count=frames.length;
  const prev=frames[0].form.slice(),out=[];
  let k=0,e=0,old=0,prevVoice=frames[0].voice,mean=.55;
  const rand=noise(s.seed,311);
  const parms=syll.map(()=>({
    jaw:.76+.22*rand(),stress:rand()*.1,glide:.77+.25*rand(),
    head:.45+.26*rand(),fall:.47+.15*rand()
  }));
  const warm=(i)=>frames[lim(Math.round(i),0,count-1)];
  for(let i=0;i<count;i++){
    const f=frames[i],t=f.t;
    while(k<syll.length-1&&syll[k+1].begin<t)k++;
    while(e<events.length-1&&events[e].end<t)e++;
    const sy=syll[k],ev=events[e],isVowel=ev.type==='vowel',v=isVowel?ev.key:'';
    const before=events[e-1],after=events[e+1],a=parms[k],onset=sy.onset.at(-1)?.key,coda=sy.coda[0]?.key;
    const pos=t-sy.start,left=sy.end-t,span=sy.end-sy.start,u=lim(pos/span);
    const late=rise(u,.43,.98);
    const appear=rise(pos,-.06,Math.min(.16,.43*span))*(1-rise(u,.38,.98));
    const shade=rise(pos,-.056,Math.min(.235,.64*span))*(1-rise(left,-.04,.26));
    const leave=rise(u,.51,.96)*rise(left,-.055,.018);
    const exit=1-rise(p.ts-t,.022,.215);
    const attack=1-rise(pos,-.002,Math.min(.163,.52*span));
    const oral=onset&&/^(d|b|p|k|g|t)$/.test(onset);
    const join=before?.type==='vowel';
    const glide=/^(AY|AW|EY|OW|OR|IR|AR)$/.test(v);
    const strong=lim(.55+.5*f.force+.45*a.stress);
    const advance=(glide ? Math.min(.085,.17*span)*a.glide*rise(u,.25,.67)*(1-rise(u,.69,.99)):0);
    const lookahead=warm(i+1e3*advance);
    const jaw=lim((f.form[0]-300)/470);
    const center=rise(pos,-.015,.062)*rise(left,-.017,.069);
    const breath=x*(.14*attack+.28*leave+.41*exit);
    const rounded=lim((1460-f.form[1])/600);
    const transition=isVowel&&after?rise(t,ev.end-.162,ev.end-.019):0;
    const approach=after&&/^(n|m|ng|l|r|y|w|v|dh)$/.test(after.key);
    const nasal=/^(n|m|ng|M)$/.test(ev.key);
    const stop=/^(p|b|d|t|k|g)$/.test(ev.key);

    const form=lookahead.form.slice();
    if(isVowel){
      const opening=(a.jaw*appear-.49*shade)*jaw;
      const relaxed=(late*.13+.035*(1-strong))*center;
      const toward=after&&approach?warm(1e3*(after.start+.025)).form:null;
      for(let j=0;j<4;j++)if(toward)form[j]=mix(form[j],toward[j],(.19+.11*rounded)*transition);
      form[0]+=x*(opening*118-69*leave*jaw+relaxed*(492-form[0]));
      form[1]+=x*(opening*(1550-form[1])*.09+relaxed*(1470-form[1])*.72);
      form[2]+=x*(opening*81+relaxed*(2440-form[2])*.72);
      form[3]-=x*opening*74;
    }
    const app=attack*rise(pos,-.063,.007);
    const pitchShift=-.29*x*app*a.head-.11*x*leave*a.fall-.24*x*exit;
    const slow=warm(i+(isVowel&&!coda?-8:6)).pitch;
    const pitch=mix(slow,f.pitch,.52)+pitchShift;
    const nearNas=isVowel&&after&&/^(m|n|ng)$/.test(after.key);
    const coming=nearNas?rise(t,ev.end-Math.min(.46*span,.132),ev.end+.018):0;
    const wasNas=isVowel&&before&&/^(m|n|ng)$/.test(before.key);
    const carry=wasNas?(1-rise(pos,-.002,.031)):0;
    const nas=lim(f.nasal+.57*coming+.27*carry);
    const velar=after?.key==='ng',lip=after?.key==='m';
    const palatal=coming*(1-.61*nas);
    if(nearNas){
      form[0]-=palatal*135;
      if(velar){form[1]+=palatal*(2230*s.scale-form[1]);form[2]+=palatal*(2260*s.scale-form[2])}
      else form[1]+=palatal*((lip?1000:1680)*s.scale-form[1]);
    }
    const target=f.magnitude*(nasal?1.28:1)*(1+x*(.12*appear+.075*shade-.21*leave-.105*app+.59*a.stress));
    const voice=f.voice*(1-x*(.09*app+.15*leave+.16*exit));
    const openRate=oral?.26:join?.082:.14;
    const slew=target<old?(isVowel?.097:.24):wasNas?.26:openRate;
    old+=slew*(target-old);
    mean+=.062*(f.force-mean);
    prevVoice+=.17*(voice-prevVoice);
    const power=mix(f.force,mean,.61);
    for(let j=0;j<5;j++)prev[j]+=(nasal||stop?.16:isVowel&&oral&&pos<.05?.135:.077)*(form[j]-prev[j]);
    out.push({...f,form:prev.slice(),pitch,force:power,magnitude:old,voice:prevVoice,
      air:f.air+breath, nasal:nas});
  }
  return out;
}

function sing(p,frames,opts={}){
  const out=new Float64Array(Math.round(sr*p.duration)),{s}=p;
  const mode=opts.mode??'voice';
  if(!['voice','source','consonants'].includes(mode))
    throw Error('Expected voice, source or consonants');
  if(!frames||frames.length<Math.ceil(out.length/48)+1)
    throw Error('Expected 1 ms performance frames including the endpoint');
  frames=articulate(p,annotate(p,frames,opts));
  const write=source(2048,p,out,opts);
  const jitter=noise(s.seed,3),jet=jets(p);
  let next=0,old=0,hp=0;
  const hiss=out.slice(),mag=out.slice();
  for(let k=0,i=0;i<out.length;k++){
    const g=frames[k],h=frames[k+1];
    jet(g,h,i,hiss);
    while(next<i+48&&mode!=='consonants'){
      const f=hz(mix(g.pitch,h.pitch,(next-i)/48));
      if(!Number.isFinite(f))throw Error('Nonfinite pitch at '+g.t);
      const base=sr/lim(f,31,1780);
      // Read the knobs at the start of the opening, never after an output
      // sample they affect. Account for the longest possible jittered period.
      const limit=base*(1+.013*s.expression+.106*Math.abs(g.bend));
      const lead=Math.round(Math.min(limit*1.13,2048*.36));
      const a=frames[Math.max(0,Math.floor((Math.round(next)-lead)/48))].a;
      const dt=base*(1+jitter()*(.013*s.expression*a.variation+.106*g.bend));
      if(!(dt>=1))throw Error('Invalid period at '+g.t);
      write(next,g,a,dt);
      next+=dt;
    }
    for(let j=0;j<48&&i<out.length;j++,i++){
      mag[i]=mix(g.magnitude,h.magnitude,j/48);
    }
  }
  for(let i=0;i<out.length;i++){
    const v=out[i]*mag[i]+(opts.mode==='source'?0:hiss[i]);
    hp=v-old+.996*hp;old=v;
    out[i]=hp;
  }
  return out;
}
return {sing,defaults};
})();
if(typeof module!=='undefined')module.exports=Close;

return module.exports})();
bundle[72]=(()=>{const module={exports:{}};
// Motion, source and air for a single dry singing voice at 48 kHz.
'use strict';
const I=bundle[3];
const SR=48000,PI=Math.PI,TAU=2*PI, {sin,cos,exp,sqrt,max,min,abs}=Math;
const hz=n=>440*2**((n-69)/12);
const mix=(a,b,u)=>a+(b-a)*u;
const sat=(x,lo=0,hi=1)=>max(lo,min(x,hi));
function step(t,a,b){const z=sat((t-a)/(b-a));return z*z*(3-2*z)}
function box(t,a,b,c,d){return step(t,a,b)*(1-step(t,c,d))}
function random(s,key){let x=(s^Math.imul(745621,key))||311;return ()=>{x^=x<<13;x^=x>>>17;x^=x<<5;return (x|0)/2147483648}}
const defaults=Object.freeze({presence:.44,ring:.35,body:.57,breath:.46,variation:.44});
// F1...F5, F2 and F3 spectral weights, lip opening. Targets before changing size.
const vowels={
 AA:[780,1230,2530,3370,4330,.93,.61,.98],AE:[720,1700,2540,3420,4410,.84,.71,.9],
 AH:[650,1300,2510,3380,4340,.87,.67,.79],EH:[580,1830,2530,3420,4450,.9,.76,.77],
 EY:[510,1970,2630,3440,4420,.94,.78,.68],IH:[433,1980,2630,3420,4430,.92,.8,.61],
 IY:[300,2360,3000,3550,4550,.89,.9,.51],OH:[510,875,2450,3370,4220,.78,.51,.63],
 UW:[330,875,2230,3270,4290,.72,.4,.36],UH:[485,1390,2480,3370,4410,.84,.64,.6],
 AWL:[602,902,2480,3350,4210,.84,.49,.69],R:[394,1340,1640,3270,4160,.95,.92,.46],
 M:[272,930,2170,3210,4190,.48,.32,.25],L:[342,1250,2670,3500,4370,.77,.57,.52],
 W:[264,660,2060,3040,4170,.79,.54,.37],Y:[260,2450,3060,3590,4510,.9,.8,.38],
};
vowels.EH2=vowels.EY;
vowels.N=[297,1600,2380,3240,4420,.47,.38,.28];
vowels.NG=[310,1850,2250,3330,4450,.49,.38,.27];
vowels.D=[407,1770,2520,3480,4370,.71,.58,.47];
vowels.B=[314,990,2250,3290,4300,.61,.52,.43];
vowels.K=[399,1690,2180,3180,4110,.71,.62,.47];
const diphthongs={AY:['AA','IH',.19],EY:['EY','IY',.157],AW:['AA','UW',.21],OW:['OH','UW',.21],
 OR:['AWL','R',.145],IR:['IH','R',.145],AR:['AA','R',.157]};
function between(a,b,t){return a.map((v,j)=>mix(v,b[j],t))}
function vowel(A,t){
 const span=A.end-A.start,[key,to,time]=diphthongs[A.vowel]||[A.vowel];
 if(!to)return vowels[key];
 const offset=A.end-min(span*.13,.034);
 return between(vowels[key],vowels[to],step(t,offset-min(.53*span,time*A.glide),offset+.008));
}
function controls(o){
 const c={};return frame=>{
  for(const k in defaults){
   const v=o[k]??defaults[k],u=typeof v==='function'?v(frame.t,frame):v;
   if(!Number.isFinite(u))throw Error('Expected finite '+k+' at '+frame.t);
   c[k]=mix(c[k]??sat(u),sat(u),.079);
  }return c;
 }
}
// Build independent gestures. The lips close faster than the tongue body.
// Both may prepare a consonant while the folds still resonate the vowel.
function gestures(p){
 const {s,syll,events}=p,rand=random(s.seed,140);
 const S=syll.map((a,j)=>{
  const weak=/^(?:a|an|the|on|to|at|in|of|for|and|with|my|is|as|you|your|we|me|i|am|or|it|was|do|so)$/.test(a.word);
  const span=a.stop-a.start,final=j===syll.length-1;
  const stress=sat(.32+.30*step(span,.18,.67)-.39*weak+.17*final+.09*rand()+.13*step(span,.7,1.5));
  return {...a,stress,glide:1.04+.24*rand(),open:.75+.25*rand(),offset:.019*rand(),fall:.62+.27*rand(),relax:.64+.33*rand()};
 });
 const C=[];
 for(let j=0,i=0;j<events.length;j++){
  const e=events[j],k=e.key;if(e.type==='vowel'){i++;continue}
  const onset=i<S.length&&e.start>=S[i].begin-.0001;
  const group=S[onset?i:max(0,i-1)],dur=e.end-e.start;
  const voiced=/^(?:b|d|g|m|n|ng|v|z|dh|l|r|w|y)$/.test(k);
  const nasal=/^(?:m|n|ng)$/.test(k),stop=/^[kbdptg]$/.test(k),liquid=/^[lrwy]$/.test(k);
  const release=e.start+dur*(voiced?.68:.49);
  const near=onset?events[j+1]:events[j-1],window=.43*((near?.end-near?.start)||.17);
  const pre=min(window,(nasal?.039:liquid?.088:stop?.035:.049)*(.91+.23*rand()));
  const post=min(window,(nasal?.034:liquid?.094:.041)*(.97+.16*rand()));
  const strength=(.91+.21*rand())*(.78+.39*group.stress)*(onset?1:.88);
  C.push({...e,k,stop,nasal,liquid,voiced,dur,pre,post,strength,release});
 }
 return {S,C};
}
function tract(S,C,state,t){
 while(state.i+1<S.length&&S[state.i+1].start<t)state.i++;
 const i=state.i,A=S[i],B=S[i+1],prev=S[i-1];
 const age=t-A.start,rest=A.end-t,span=A.end-A.start;
 let F=vowel(A,t).slice();
 // Cross the underlying vowel targets behind labial or tongue closures.
 function join(a,b){
  const mid=(a.end+b.start)*.5+(.47*b.offset);
  const width=min(.192,.055+.61*(b.start-a.end),.7*(a.end-a.start+b.end-b.start));
  return step(t,mid-width,mid+width);
 }
 if(prev&&age<.2)F=between(vowel(prev,t),F,join(prev,A));
 if(B&&rest<.2)F=between(F,vowel(B,t),join(A,B));
 let voice=1,open=1,nose=/^(?:M|N|NG)$/.test(A.vowel)?1:0,asp=0,fric=0,press=0,key='',effort=0,voiceless=0;
 while(state.c<C.length&&C[state.c].end+.19<t)state.c++;
 for(let j=state.c;j<C.length&&C[j].start<t+.19;j++){
  const c=C[j],{k,dur,pre,post,stop,release,voiced,nasal,liquid}=c;
  const u=t-c.start,v=t-c.end,q=release-c.start;
  if(u<-.16||v>.15)continue;
  const tongue=step(u,-pre,min(.019,dur*.31))*(1-step(v,-min(.023,dur*.39),post));
  const w=box(u,-min(dur*.32,.025),dur*.24,dur*.7,dur+min(.02,dur*.36));
  let f=null;
  if(liquid){
   f=vowels[k.toUpperCase()];open*=1-(k==='w'?.36:k==='l'?.23:.17)*w;
   effort-=.11*tongue;
  }else if(nasal){
   const ng=k==='ng';
   f=ng?[327,1940,2170]:k==='m'?[260,856,2080]:[286,1680,2420];
   const velum=box(u,-min(.125,pre),dur*.26,dur*.79,dur+min(.055,post));
   const closed=box(u,-.006,min(.012,dur*.18),dur-min(.013,dur*.15),dur+.004);
   nose=max(nose,.14*velum+.86*closed);open*=1-.14*closed;effort-=.04*velum;
  }else if(stop){
   const labial=k==='b'||k==='p',dental=k==='d'||k==='t',back=F[1]<1450;
   f=labial?[281,917,2270]:dental?[330,1770,2540]:back?[324,1330,2080]:[341,1880,2250];
   const seal=box(u,-min(.019,dur*.32),q*.37,q-.001,q+min(.028,dur*.51));
   const r=t-release,unvoice=box(u,-.011,q*.53,dur*.81,dur+min(.035,dur*.44));
   open*=1-(voiced?.79:.97)*seal;
   voice*=1-(voiced?.34:1)*unvoice;
   nose=max(nose,(voiced?.72:0)*seal);
   const jet=step(r,-.0005,.0018)*exp(-max(0,r)/(labial?.0102:dental?.013:.0145))*(1-step(v,.002,.013));
   if(jet*c.strength>fric){fric=jet*c.strength;key=k}
   asp+=box(r,.001,.009,dur-q,dur-q+.046)*(voiced?.35:.91);
   press+=seal*.26;effort-=.13*unvoice;
   if(!voiced)voiceless=max(voiceless,unvoice);
  }else if(k==='h'){
   asp+=1.22*box(u,-.021,dur*.36,dur*.8,dur+.044);
   voice*=1-.978*box(u,-.018,dur*.17,dur*.65,dur+.023);effort-=.18*tongue;
  }else{
   const hiss=k==='s'||k==='sh'||k==='z';
   f=hiss?[342,1800,2460]:k==='f'||k==='v'?[327,1110,2340]:[345,1700,2490];
   const a=min(.041,.39*dur),b=min(.034,.32*dur);
   const gate=box(u,-a*.6,a,dur-b,dur+b*.67);
   const seal=box(u,-a,.51*a,dur-.44*b,dur+b);
   voice*=1-(voiced?.16:1)*gate;open*=1-(voiced?.55:.79)*seal;
   const amp=c.strength*gate*(.69+.34*sin(PI*sat(u/dur)));
   if(amp>fric){fric=amp;key=k}
   asp+=gate*(voiced?.12:.54);effort-=.14*seal;
   if(!voiced)voiceless=max(voiceless,gate);
  }
  if(f)for(let m=0;m<f.length;m++)F[m]=mix(F[m],f[m],tongue*(liquid?1:nasal?.97:m===0?.74:m===1?.72:.47));
 }
 return {F,A,prev,age,span,rest,voice,open,nose,asp,fric,press,key,effort,voiceless};
}
// Design a new continuous interpretation, preserving changes made to the
// original planner frames by the score (stress, note shape and gesture).
function performance(p,cues,o){
 const {s,notes,ts}=p,{S,C}=gestures(p),g0=I.performing(p);
 const byStart=new Map(S.map(x=>[x.start,x]));
 const rand=random(s.seed,154),roll=random(s.seed,171),ctrl=controls(o);
 const state={i:0,c:0},x=s.expression,start=p.events[0].start;
 const N=notes.map((n,i)=>{
  const a=byStart.get(n.start),gap=i?n.p-notes[i-1].p:0;
  const joined=a&&!a.onset.length;
  const centered=a?min(.069,(a.start-a.begin)*.36):.008;
  const t=n.start+sat(x*((a?.offset??.009*rand())-centered+.023*rand()),-.33*(notes[i-1]?.dur??1),.28*n.dur);
  const width=min(.47*n.dur,.48*(notes[i-1]?.dur??1),.016+x*(.081+.009*abs(gap)+.028*rand()+.039*!!joined));
  return {...n,t,gap,width,accent:rand()*.153,rate:5.47+rand()*.47,depth:.283+rand()*.086,entry:.6+.3*rand(),sleep:.215+.095*rand()};
 });
 const frames=[];let ni=0,trem=rand()*PI,lilt=0,shake=0,drift=0,flutter=0,heat=s.intensity,pressure=0;
 let rough=0,color=0;const grain=random(s.seed,612);let cl=0,leak=0,mag=0,prev;
 for(let i=0;i<cues.length;i++){
  const g=cues[i],b=g0[i],{t}=g;
  const a=ctrl(g);
  while(ni<N.length-1&&N[ni+1].t<t)ni++;
  const n=N[ni],at=t-n.start,left=n.dur-at;
  const {F,A,prev:P,age,span,rest,voice,open,nose,asp,fric,press,key,effort,voiceless}=tract(S,C,state,t);
  const u=sat(age/span),shape=sin(PI*u**.76),finish=step(t,ts-min(.38,span*.52),ts+.01);
  const onset=1-step(age,-.022,min(.151,.63*span)),tail=1-step(rest,-.02,min(.25,.44*span));
  const change=step(t,A.start-.127,A.start+.089);
  const stress=mix(P?.stress??A.stress,A.stress,change);
  const lip=.61*onset+.46*tail;
  const handover=1-step(min(abs(age),abs(rest)),.001,.088);
  const reach=step(t,start-.023,start+.075);
  const ex=x*(.42+1.32*a.variation);
  let pitch=n.p,bend=0,travel=0;
  for(const j of [ni,ni+1]){
   const m=N[j];if(!m||!j)continue;
   const d=t-m.t,w=m.width;
   if(d>=-w&&d<=w)pitch=N[j-1].p+m.gap*step(d,-w,w);
   const lift=m.entry*(m.gap>0?.46:-.23);
   bend+=lift*box(d,-.64*w,.71*w,w,2.83*w);
   travel+=sat(abs(m.gap)*.28)*box(d,-1.42*w,-.52*w,.33*w,1.17*w);
  }
  trem+=.001*TAU*(n.rate+.25*sin(t*7.82)+.19*shake);
  shake+=.095*(roll()-shake);drift+=.012*(roll()-drift);flutter+=.033*(roll()-flutter);

  const vib=s.vibrato*step(at,n.sleep*.64,n.sleep+.21)*step(left,-.06,.117)*(sin(trem)+.09*sin(trem*2+.76));
  lilt+=.038*((n.accent+.217*(1-2*u)+.218*shape-.31*tail*A.fall)-lilt);
  const entry=(1-step(t,N[0].start-.086,N[0].start+.12));
  pitch+=x*(lilt-2.04*entry-1.66*finish-.48*onset-.34*nose+.18*voiceless-.32*travel-.21*handover*onset+bend+n.depth*vib)
    +ex*(1.05*drift+.59*flutter+.127*shake)+g.pitch-b.pitch+g.bend*.55;
  const high=step(pitch,51,70);
  const peak=step(age,-.05,min(.163,span*.29))*(1-step(age,min(.21,.41*span),span+.03));
  const rolloff=1-step(rest,-.046,min(.38,.40*span));
  const life=ex*(.86*drift+.29*flutter+.116*shake);
  const drive=s.intensity+x*(.39*(stress-.57)+.18*(high-.44)+.11*peak+.074*shape-.198*lip
    -.32*finish-.24*travel+.105*vib-.12*(1-reach))+.65*life+effort+(g.force-b.force);
  heat+=.037*(sat(drive,.06,1)-heat);
  pressure+=.058*((.67*heat+.33*drive+press)-pressure);
  const q=step(t,start-.016,start+min(.071,.034+.012*stress))*(1-step(t,ts-(p.events.at(-1).type==='consonant'?.035:min(span*.55,.215)),ts+.013));
  const loud=b.magnitude>1e-8?sat(g.magnitude/b.magnitude,0,10):1;
  const vol=(.41+.76*pressure)*(.92+.09*F[7])*(1+x*(.39*(stress-.54)+.119*peak-.143*lip-.244*finish-.073*travel)+life*.28);
  const amp=vol*open*q*loud*(1-.56*g.bend);
  mag+=.21*(amp-mag);
  const airy=sat(s.air*.53+a.breath*.82+(g.air-b.air)+.3*(.64-heat)+.41*lip*x+.61*x*finish+.29*g.bend,0,2);
  const closure=sat(.06+.86*heat+.51*a.ring-.41*airy-.1*high-.23*nose+life*.39);
  cl+=.074*(closure-cl);leak+=.083*(airy-leak);
  const jaw=x*(.49*A.open*peak-.26*A.relax*rolloff+.29*(heat-.65)-.133*onset+.087*vib)+.44*life;
  const length=1+x*(.026*rolloff-.014*peak+.024*high)-.083*life;
  const size=s.scale*(1.104-.177*(a.body-.5))*length;
  const central=x*(.23*(1-stress)**2+.12*tail+.022*(1-shape));
  F[0]+=97*jaw+central*(490-F[0])*(1-nose);F[1]+=jaw*.23*(1400-F[1])+central*(1500-F[1])*(1-nose);F[2]+=132*jaw;F[3]-=138*jaw;
  for(let k=0;k<5;k++)F[k]=F[k]*size+(g.form[k]-b.form[k]);
  F[0]=max(F[0],hz(pitch)*.985);
  if(prev)for(let k=0;k<7;k++)F[k]=mix(prev[k],F[k],k>=3?.068:.13+.13*nose);
  prev=F.slice();
  const cGain=b.turb>1e-7?sat(g.turb/b.turb,0,6):sqrt(loud);
  const jet=fric*step(t,start-.012,start+.024)*(1-step(t,ts-.025,ts+.007))*cGain;
  rough+=.24*(grain()-rough);color+=.11*(grain()-color);
  frames.push({t,rough:rough*ex*6,flutter:color*ex*5,pitch,mag,F,pressure,closure:cl,air:leak,key,jet,voice:sat(voice+g.voice-b.voice),
   nose:sat(nose+g.nasal-b.nasal),asp:asp*q*sqrt(loud),high,bend:g.bend,pres:a.presence,move:ex});
 }
 return frames;
}
class Band{
 x=0;y=0;p=0;q=0;
 set(fc,bw){
  const r=exp(-PI*bw/SR);
  this.a=2*r*cos(TAU*sat(fc,41,19300)/SR);this.b=-r*r;
  this.g=.5*(1-r*r)*sqrt(3*SR/(PI*bw));
 }
 tick(s){
  const v=this.g*(s-this.p)+this.a*this.y+this.b*this.x;
  this.p=this.q;this.q=s;this.x=this.y;this.y=v;return v;
 }
}
const breathBands=[108,156,224,331,559,1040,2130,3380];
// Resolve the moving formants at exact multiples of F0. Each coefficient
// carries phase as well as strength. The poles change the relative phase,
// while the opening lobe partly cancels the sharper closing pulse.
function coefficients(g,X,source){
 const {F,closure:c,high,pres,nose:n,voice}=g;
 const f0=hz(g.pitch),count=min(136,Math.floor(13000/f0));
 const [a,b,d,e,h]=F;
 const w=[67+f0*.064,86+f0*.094,126+f0*.15,201,285,461,661,1140];
 const centers=[a,b,d,e,h,h*1.25,h*1.57,h*2.14];

 const focus=.51+pres*1.17,brightness=.39+1.03*c;
 const top=brightness*focus*(1-n*.75);
 const loud=[.97,F[5]*top*.87,F[6]*top*.71,.287*top,.264*top,.174*top,.104*top,.081*top];
 let sum=0;
 for(let j=1;j<=count;j++){
  const f=f0*j,fade=1-step(f,9400,13000);
  let amp=.001,phase=0;
  for(let m=0;m<8;m++){
   const dist=(f-centers[m])/w[m],att=1/(1+dist*dist);
   amp+=loud[m]*loud[m]*att**1.51;
   phase-=Math.atan(dist)*.77;
  }
  const tilt=.91-.44*c+.1*high-.19*n;
  const floor=j===1?(.78-.46*c):.018/(1+(f/1300)**2);
  const slope=j**(-tilt)/sqrt(1+(f/(1840+4700*c))**2);
  const mask=(1-n*.77/(1+((f-820)/310)**2))*(1-n*.46/(1+((f-1880)/350)**2));
  const lowpass=.016+.98/(1+((f-258)/(74+.15*f0))**2)+.134/(1+((f-1240)/144)**2)+.045/(1+((f-2290)/220)**2);
  const core=(sqrt(amp)+floor)*mask;
  const sign=sat((j-1)/5);
  const offset=TAU*j*(.347-.167*c+.003*g.rough);
  const lobe=.55*exp(-((j-1)**2)*(.24-.143*c));
  const closing=.93+.15*c,dr=closing-lobe*cos(offset),di=lobe*sin(offset);
  if(source)phase=0;
  phase+=Math.atan2(di,dr)+.061*g.rough*f/1800;
  const color=(1+.057*g.flutter*sign+.038*g.rough*sat(f/2500));
  const v=fade*slope*(source?1:mix(core,lowpass+.14*floor,n))*sqrt(dr*dr+di*di)*color;
  X[j*2]=cos(phase)*v;X[j*2+1]=sin(phase)*v;sum+=.5*v*v;
 }
 const gain=.067*voice*g.mag/sqrt(sum+.000001);
 for(let j=2;j<count*2+2;j++)X[j]*=gain;
 X.fill(0,count*2+2);
 return count;
}
// Energy sent into three short oral cavities. Slots are level, center, width.
const jets={
 s:[.014,4900,1900,7240,1900,9900,3200],
 z:[.011,3250,1700,6160,1900,9570,3700],
 sh:[.012,2100,930,3560,1370,5750,2630],
 v:[.006,910,750,2020,1450,4790,2460],
 f:[.009,1540,1280,4130,2820,8310,4470],
 dh:[.005,1310,1050,3180,2110,5540,3060],
 th:[.007,1550,1240,3730,2710,7550,3970],
 p:[.015,850,620,1850,1480,5230,4130],
 b:[.019,760,670,1620,1240,3380,3120],
 t:[.023,3100,1730,5400,2530,8290,3450],
 d:[.022,2190,1500,3730,2100,6230,2870],
 k:[.037,1540,1020,2410,1130,4820,2910],
 g:[.027,1380,840,2200,1300,3950,1830]
};
function sing(p,cues,o={}){
 const out=new Float64Array(Math.round(p.duration*SR)),mode=o.mode||'voice';
 if(!['voice','source','consonants'].includes(mode))throw Error('Use voice, source or consonants');
 if(!cues||cues.length<Math.ceil(out.length/48)+1)throw Error('Need performance frames including endpoint');
 const G=performance(p,cues,o),air=random(p.s.seed,482),turb=random(p.s.seed,187),fluc=random(p.s.seed,1872),pulse=random(p.s.seed,523);
 const bands=breathBands.map(()=>new Band()),mouth=[new Band(),new Band(),new Band()];
 let x=new Float64Array(274),y=x.slice(),z=x.slice();
 // Ramp from the previous to the current frame. A step in an automated
 // control cannot affect the sound before the step.
 let count=coefficients(G[0],x,mode==='source');
 let phase=0,jitter=0,variation=0,noisy=0,shift=0,prevkey='',pr=0,hp=0;
 for(let i=0,k=0;i<out.length;k++){
  const g=G[Math.max(0,k-1)],h=G[k],{F,nose,pressure,closure:c}=g;
  const next=coefficients(h,y,mode==='source'),n=max(count,next);
  for(let j=2;j<=n*2+1;j++)z[j]=(y[j]-x[j])/48;
  const f=hz(g.pitch),d=(hz(h.pitch)-f)/48;
  for(let j=0;j<8;j++)bands[j].set(j<5?F[j]:F[4]*[1.26,1.61,2.08][j-5],breathBands[j]);
  shift+=.14*(fluc()-shift);
  const key=g.key||h.key||prevkey,jet=jets[key]||jets.s;
  if(key)prevkey=key;
  const pos=(.83+.16*p.s.scale+.13*shift+.033*sin(35*g.t));
  for(let j=0;j<3;j++)mouth[j].set(jet[j*2+1]*pos,jet[j*2+2]);
  for(let j=0;j<48&&i<out.length;i++,j++){
   const t=j/48;
   phase+=(f+j*d)/SR*(1+jitter);
   if(phase>=1){
    phase-=1;jitter=pulse()*(.0067*g.move+.072*g.bend);
    variation=pulse()*(.066*g.move+.35*g.bend);
   }
   noisy+=.023*(variation-noisy);
   const co=cos(TAU*phase),si=sin(TAU*phase);
   let a=1,b=0,v=0;
   for(let m=2;m<=2*n;m+=2){
    const r=a*co-b*si;b=a*si+b*co;a=r;
    v+=a*x[m]-b*x[m+1];x[m]+=z[m];x[m+1]+=z[m+1];
   }
   const aperture=sin(PI*sat(phase/(.825-.27*c)))**2;
   const exc=air()*(.34+.87*aperture);
   const wind=1.01*bands[0].tick(exc)+F[5]*bands[1].tick(exc)+1.32*F[6]*bands[2].tick(exc)
    +.81*bands[3].tick(exc)+.63*bands[4].tick(exc)+.57*bands[5].tick(exc)+.43*bands[6].tick(exc)+.26*bands[7].tick(exc);
   const aspirate=wind*(.0063*g.mag*g.air*(1.31-.58*c)+.0143*g.asp)*(1-.65*nose);
   const r=turb(),s=turb(),jnoise=.52*mouth[0].tick(r)+.81*mouth[1].tick(s)+.69*mouth[2].tick(r);
   const burst=jet[0]*jnoise*mix(g.jet,h.jet,t)*(.85+.17*pressure+.39*shift)*(.91+.32*aperture*g.voice);
   let signal=(1+noisy)*v+aspirate+burst;
   if(mode==='source')signal=v;
   if(mode==='consonants')signal=burst;
   hp=.997*hp+signal-pr;pr=signal;
   out[i]=hp/(1+.42*hp*hp);
  }
  count=next;[x,y]=[y,x];
 }
 return out;
}
module.exports={sing,defaults};


return module.exports})();
bundle[74]=(()=>{const module={exports:{}};
'use strict';
// A single breath. Times are seconds in the singer's local clock.
const {PI,sin,exp,sqrt,min,max,abs}=Math, tau=2*PI;
const unit=(v,l=0,h=1)=>max(l,min(h,v)), mix=(a,b,t)=>a+(b-a)*t;
function smooth(t,l,h){const u=unit((t-l)/(h-l));return u*u*(3-2*u)}
const windowed=(t,a,b,c,d)=>smooth(t,a,b)*(1-smooth(t,c,d));
const db=x=>10**(.05*x);
const between=(a,b,x)=>a.map((v,k)=>mix(v,b[k],x));

// Open A, open and closed E, I, open and closed O, U. Then extra targets
// used by the studio lexicon. The last column is relative mouth opening.
const V={
 AA:[786,1360,2840,3630,4620,1], EH:[662,1900,2810,3680,4760,.82],
 EH2:[563,2050,2840,3720,4790,.59], IY:[317,2500,3190,3820,4840,.36],
 AWL:[598,1010,2740,3550,4430,.72], OH:[478,927,2690,3470,4410,.48],
 UW:[332,795,2520,3490,4360,.27],
 AH:[675,1340,2750,3520,4560,.8], AE:[718,1740,2780,3610,4650,.88],
 UH:[510,1490,2670,3500,4380,.58], IH:[451,2110,2820,3670,4660,.53],
 R:[390,1320,1870,3390,4480,.44],L:[379,1640,2680,3700,4620,.44],
 W:[300,667,2420,3360,4270,.33], Y:[291,2480,3120,3750,4630,.34],
 M:[286,984,2330,3470,4310,.12], N:[292,1780,2590,3550,4430,.17],
 NG:[340,1970,2420,3510,4380,.19], B:[333,984,2450,3480,4490,.2],
 D:[390,1780,2690,3650,4600,.35], K:[395,1790,2310,3610,4580,.38]
};
const diphthong={AY:['AA','IY'],AW:['AA','UW'],EY:['EH','IY'],OW:['OH','UW'],
 AR:['AA','R'],OR:['AWL','R'],IR:['IH','R']};
function vowel(s,t){
 const path=diphthong[s.vowel];if(!path)return V[s.vowel];
 return between(V[path[0]],V[path[1]],smooth(t,s.end-min(.19,.41*(s.end-s.start)),s.end-.009));
}
function controls(opts){
 const values={},defaults={presence:.44,breath:.46,body:.57,ring:.35,variation:.44};
 return frame=>{
  for(const k in defaults){
   const raw=opts[k]??defaults[k],v=typeof raw==='function'?raw(frame.t,frame):raw;
   if(!Number.isFinite(v))throw Error('Expected finite '+k+' at '+frame.t);
   values[k]=mix(values[k]??unit(v),unit(v),.067);
  }
  return values;
 };
}
function parameter(value,dflt,l,h,label){
 const v=value??dflt;
 if(!Number.isFinite(v)||v<l||v>h)throw Error('Expected '+label+' between '+l+' and '+h);
 return v;
}

// Join geminates behind a single closure. A rolled R has a tongue-tip seal
// and its own release, quite unlike the English vowel or approximant.
function consonants(events,rand){
 const out=[];
 for(const e of events){
  if(e.type!=='consonant')continue;
  const last=out.at(-1);
  if(last&&last.key===e.key&&abs(last.end-e.start)<1e-6)last.end=e.end;
  else out.push({...e});
 }
 for(const c of out){
  const k=c.key,d=c.end-c.start;
  c.d=d;c.amplitude=1+.16*rand();
  c.stop=/^[ptkbdg]$/.test(k);c.sonorant=/^(m|n|ng)$/.test(k);
  c.voiced=/^(b|d|g|dh|v|z|m|n|ng|l|r|w|y)$/.test(k);
  c.burst=c.end-min(d*.52,(c.voiced?.014:k==='k'?.032:k==='p'?.032:.023)*(1+.17*rand()));
  if(k==='r'){
   const n=max(1,Math.round(d/.034));
   c.taps=Array.from({length:n},(_,j)=>d*((.44+j+.06*rand())/n));
  }
 }
 return out;
}
function articulation(p,rand){
 const {syll}=p,C=consonants(p.events,rand);
 // Vowel centers move under the consonants. Vowel-to-vowel joins retain
 // their identities even when the same pitch spans both syllables.
 const crossings=syll.map((s,i)=>{
  const a=syll[i-1];if(!a)return null;
  const early=min(.067,(a.end-a.start)*.34), late=min(.067,(s.end-s.start)*.43);
  return [a.end-early,s.start+late];
 });
 let vi=0,ci=0;
 return t=>{
  while(vi+1<syll.length&&t>=crossings[vi+1][1])vi++;
  const a=syll[vi],b=syll[vi+1],u=b?smooth(t,...crossings[vi+1]):0;
  const f=u?between(vowel(a,t),vowel(b,t),u):vowel(a,t).slice();
  let gate=1,nose=/^(?:M|N|NG)$/.test(a.vowel)?1:0,friction=0,key='',asp=0,seal=0,voice=1;
  while(ci<C.length&&C[ci].end+.132<t)ci++;
  for(let i=ci;i<C.length&&C[i].start<t+.13;i++){
   const c=C[i],k=c.key,d=c.d,v=c.voiced,q=t-c.start;
   const touch=(a,b,r,s)=>windowed(q,-a,min(d*.33,b),d-min(.32*d,r),d+s);
   const plume=(amp)=>{if(amp*c.amplitude>friction){friction=amp*c.amplitude;key=k}};
   let target,blend;
   if(c.sonorant){
    target=V[k.toUpperCase()];blend=touch(.032,.022,.017,.019);
    const close=touch(.008,.010,.009,.005);
    nose=max(nose,.24*touch(.107,.042,.016,.063)+.76*close);
    gate*=1-.21*close;seal=max(seal,.41*close);
    if(k==='m')plume(.65*smooth(q,d-.011,d-.003)*(1-smooth(q,d-.003,d+.022)));
   }else if(k==='r'){
    target=V.D;blend=.59*touch(.043,.016,.019,.043);
    gate*=1-.24*touch(.023,.018,.012,.026);
    for(const when of c.taps){
     const r=q-when,w=min(.0075,d*.21),tap=windowed(r,-1.6*w,-.66*w,.43*w,1.8*w);
     gate*=1-.96*tap;seal=max(seal,tap);asp+=.28*tap;
     plume(.92*smooth(r,.002,.005)*exp(-max(0,r-.005)/.007));
    }
   }else if(k==='l'||k==='w'||k==='y'){
    target=V[k.toUpperCase()];blend=k==='l'?touch(.043,.012,.009,.032):touch(.071,.023,.027,.072);
    gate*=1-(k==='l'?.46:.27)*touch(.016,.014,.009,.012);seal=max(seal,.54*blend);
    if(k==='l')plume(.47*smooth(q,d-.016,d-.006)*(1-smooth(q,d-.006,d+.021)));
   }else if(c.stop){
    const labial=k==='p'||k==='b',dental=k==='t'||k==='d',r=t-c.burst;
    target=labial?V.B:dental?V.D:f[1]<1450?[317,1430,2160]:V.K;
    blend=.87*touch(.051,.017,.013,.063);
    const close=windowed(q,-min(.024,.31*d),min(.011,d*.25),c.burst-c.start-.002,c.burst-c.start+.016);
    const silent=touch(.006,.019,.007,.025);
    gate*=1-(v?.82:.99)*close;voice*=1-(v?.22:1)*silent;
    nose=max(nose,(v?.51:0)*close);seal=max(seal,close);
    plume(smooth(r,-.001,.0018)*exp(-max(0,r-.002)/(labial?.011:dental?.008:.011)));
    asp+=(v?.27:.76)*smooth(r,.001,.007)*(1-smooth(q,d-.005,d+.043));
   }else if(k==='h'){
    const h=touch(.015,.024,.013,.033);voice*=1-.995*h;asp+=h*1.3;
   }else{
    const hiss=/^(?:s|z|sh)$/.test(k);
    target=k==='v'||k==='f'?V.B:V.D;blend=.74*touch(.052,.022,.02,.044);
    const cl=touch(.014,.017,.013,.017);gate*=1-(v?.58:.8)*cl;
    seal=max(seal,.86*cl);voice*=1-(v?.06:1)*cl;
    plume(cl*(.72+.35*sin(PI*unit(q/d))));asp+=cl*(hiss?.16:.41);
   }
   if(target)for(let j=0;j<3;j++)f[j]=mix(f[j],target[j],blend*(j===2?.74:1));
  }
  return {f,nose,friction,key,asp,seal,voice,gate};
 };
}

function phrasing(plan,cues,opts,I){
 const {s,syll,ts,events,notes}=plan,art=s.aria||{},x=s.expression;
 if(typeof art!=='object'||Array.isArray(art))throw Error('Use an aria settings object');
 const rate=parameter(art.rate,5.82,4,8,'aria.rate'),glide=parameter(art.portamento,1,0,2,'aria.portamento');
 const inlet=parameter(art.inhale,0,0,1,'aria.inhale'),release=parameter(art.release,.20,.028,.8,'aria.release');
 const cover=parameter(art.cover,.56,0,1,'aria.cover');
 // Rebuild the unedited studio frames to isolate the score's pitch,
 // loudness, force and mouth edits from the other singer's phrasing.
 const ref=I.performing(plan),knobs=controls(opts),start=events[0].start;
 if(!cues||cues.length!==ref.length)throw Error('Aria needs 1 ms cues including the endpoint');
 const r=I.noise(s.seed^0x508ee71d),flutter=I.noise(s.seed^0x59278c31);
 const mouth=articulation(plan,I.noise(s.seed^0x312ef085));
 const first=notes[0].start,syllByTime=new Map(syll.map(q=>[q.start,q]));
 const N=notes.map((n,i)=>{
  const prev=notes[i-1],sy=syllByTime.get(n.start),shape=s.shape?.[i]||{};
  const interval=prev?n.p-prev.p:0,dist=abs(interval),onset=sy?n.start-sy.begin:0;
  const wide=parameter(shape.glide,glide,0,2,'shape.glide');
  const transition=x*(.077+.018*dist+.028*r()+.029*!sy)*wide+.024;
  const width=min((prev?.dur??1)*.67,n.dur*.7,transition);
  const ahead=min(.31*(prev?.dur??1),.53*onset);
  const center=n.start-ahead+x*(.012*r()-(sy?.01:.016));
  const straight=parameter(shape.straight,.077+.044*r(),0,24,'shape.straight');
  const depth=parameter(shape.vibrato,1,0,2,'shape.vibrato');
  const floor=shape.straight==null?(sy?.22:.51):0;
  return {...n,center,width,interval,dist,straight,floor,depth,rate:r()*.23,spread:1+r()*.105,
   attack:1+.31*r(),lift:r()*.09,offset:r()*.07};
 });
 let ni=0,si=0,vphase=r()*PI,breath=0,elastic=0,slow=0,quiver=0,power=s.intensity,
   vowel0=0,body=0,formLast,pitch=N[0].p,volume=0,speed=rate,amplitude=0;
 const inhaleStart=max(0,start-.225+.045*r()),inhaleEnd=first+.024+.034*r();
 const endTime=ts-min(release,notes.at(-1).dur*.65,events.at(-1).type==='consonant'?.042:2);
 const frames=[];
 for(let k=0;k<cues.length;k++){
  const g=cues[k],b=ref[k],{t}=g,a=knobs(g),m=mouth(t);
  while(ni<N.length-1&&N[ni+1].center<=t)ni++;
  while(si+1<syll.length&&syll[si+1].begin<=t)si++;
  const n=N[ni],A=syll[si],age=t-n.start;
  const u=unit(age/n.dur),z=unit((t-A.start)/(A.end-A.start)),line=unit((t-first)/(ts-first));
  const contour=sin(PI*z**.77),support=sin(PI*line**.91),fresh=1-smooth(t,start-.006,first+.092);
  const done=smooth(t,ts-min(.5,.66*notes.at(-1).dur),ts+.012);
  const motion=x*(.32+1.46*a.variation);
  slow+=.006*(flutter()-slow);elastic+=.024*(flutter()-elastic);quiver+=.081*(flutter()-quiver);
  breath+=.011*(flutter()-breath);body+=.015*(flutter()-body);
  let target=n.p,bend=0,moving=0;
  for(let j=max(1,ni);j<=min(ni+1,N.length-1);j++){
   const c=N[j],d=t-c.center,w=c.width;
   const eta=unit(d/w+.57);
   if(eta>0&&eta<1)target=N[j-1].p+c.interval*smooth(eta,0,1);
   const lean=windowed(d,-w*.71,-w*.28,w*.18,w*.65);
   moving=max(moving,lean*unit(.2+c.dist*.27));
   bend+=x*(c.interval>0?.174:-.133)*unit(c.dist*.46)*c.attack*
    windowed(d,-w*.1,w*.53,w*.6,w*1.37);
  }
  // A slow, coupled pulse of pitch, body and color. Pitch leads closure.
  const sustain=smooth(age,n.straight,n.straight+min(.301,.147+.11*n.dur));
  const wake=smooth(t,first-.018,first+.18);
  speed+=.035*(rate+n.rate+.27*done+.19*smooth(u,.67,1)+motion*(2.7*slow+1.18*elastic)+.38*(power-.57)-speed);
  vphase+=tau*.001*speed;
  const depth=mix(n.floor,1,sustain)*unit(.52+1.35*n.dur)*wake*(1-.46*moving)*(1-.66*m.seal);
  const vibrato=x*s.vibrato*n.depth*n.spread*(.42+.33*power)*depth*(1+motion*(1.83*breath+.72*elastic));
  amplitude+=.041*(vibrato-amplitude);
  const osc=amplitude*(sin(vphase)+.106*sin(2*vphase+.57+2*body)+.027*sin(3*vphase-1.02));
  const pressureWave=amplitude*sin(vphase-1.14+.44*body);
  const instability=motion*(1.52*slow+.67*elastic+.193*quiver);
  const under=x*(n.offset+n.lift*sin(PI*u)+.054*support-.083*done-.08*m.seal-.075*moving);
  const scoop=x*(1-smooth(t,first-.077,first+.085))*(n.attack*.99+.3*(1-m.seal));
  const releasePitch=x*.66*smooth(t,endTime,ts+.014);
  const base=target+bend+under+instability-scoop-releasePitch+g.pitch-b.pitch;
  pitch+=.19*(base+osc+.54*g.bend-pitch);
  const hz=I.hz(unit(pitch,24,90)),pitchCenter=I.hz(unit(base,24,90));
  const high=smooth(pitchCenter,356,783);
  const energy=x*(.10*high+.085*support+.082*contour+.073*pressureWave-.064*fresh-.21*done-.081*moving-.058*m.seal-.079);
  const pressure=unit(s.intensity+energy+motion*(.64*breath+.31*elastic)+g.force-b.force,.015,1);
  power+=.044*(pressure-power);
  const mouthAir=unit(s.air*.63+.64*a.breath+.52*(.62-power)+g.air-b.air+.21*fresh+.51*done+.68*g.bend,0,2.35);
  const effort=unit(.22+.67*power+.43*(a.ring-.35)-.27*mouthAir-.081*high+.23*pressureWave+motion*(.51*body+.19*quiver));
  const score=b.magnitude>1e-8?unit(g.magnitude/b.magnitude,0,8):1;
  const jets=b.turb>1e-8?unit(g.turb/b.turb,0,8):sqrt(score);
  const envelope=smooth(t,start-.006,start+min(.046,(events[0].end-start)*.21))*(1-smooth(t,endTime,ts+.01));
  const dyn=db((power-.65)*13+x*(1.62*high+1.72*contour-1.15*moving-1.47*done)+1.13*pressureWave+motion*6.1*breath);
  volume+=.27*(score*envelope*dyn*m.gate*(1-.62*g.bend)-volume);
  const inProgress=(t-inhaleStart)/max(.001,inhaleEnd-inhaleStart);
  const inhale=inlet*windowed(inProgress,0,.45,.56,1)*(1+2.7*breath+.46*quiver)*(.82+.18*m.voice);
  const jet=m.friction*jets*smooth(t,start-.012,start+.015)*(1-smooth(t,ts-.021,ts+.009));

  // Let the jaw follow the note center. The fundamental then moves
  // through the resonance slope on each vibrato cycle.
  vowel0+=.036*(pitchCenter-vowel0);if(!k)vowel0=pitchCenter;
  const F=m.f,open=F[5],size=s.scale*(1-.171*(a.body-.57));
  const stretch=size*(1+x*(.011*high-.009*contour)+motion*(.097*body+.068*slow));
  const jaw=x*(.11*contour-.073*fresh-.14*done+.17*(power-.57)+.058*pressureWave)+.35*body*motion;
  const f1=F[0]*stretch+156*jaw;
  const tuned=vowel0*(1.047+.014*jaw)+14;
  const adjustment=smooth(vowel0,f1*.64,f1*1.03);
  const tuck=cover*high*(1-adjustment);
  F[0]=mix(f1-115*tuck,max(.99*f1,tuned),adjustment)+motion*41*elastic;
  const raised=max(0,F[0]-f1);
  const f2=F[1]*stretch+72*jaw-.13*cover*(F[1]-1430)*high;
  const near=smooth(vowel0,508,849)*(1-smooth(abs(f2-2*vowel0),185,770));
  F[1]=max(F[0]+216,mix(f2+raised*(f2>1960?.14:.62),2.056*vowel0,.79*near))+motion*113*elastic;
  F[2]=max(F[1]+287,F[2]*stretch+136*high+157*jaw);
  F[3]=max(F[2]+398,F[3]*stretch+63*high-146*jaw);
  F[4]=max(F[3]+478,F[4]*stretch+48*high);
  for(let j=0;j<5;j++){
   F[j]=unit(F[j]+g.form[j]-b.form[j],j?F[j-1]+140:160,11500);
   if(formLast)F[j]=mix(formLast[j],F[j],j<2?.15+.117*m.seal:.081);
  }
  formLast=F;
  frames.push({hz,F,effort,high,open,volume,power,air:mouthAir,inhale,inProgress,key:m.key,jet,
   turbulence:m.asp*sqrt(score)*envelope,voice:unit(m.voice+g.voice-b.voice),nasal:unit(m.nose+g.nasal-b.nasal),
   roughness:motion*(1+fresh*.54+done*.66+g.bend*6.2),presence:a.presence,body:a.body});
 }
 return frames;
}
module.exports={phrasing};

return module.exports})();
bundle[73]=(()=>{const module={exports:{}};
'use strict';
// One dry soprano, synthesized from phase-coherent partials and filtered air.
const {phrasing}=bundle[74];
const {PI,sin,cos,exp,sqrt,min,max,abs}=Math, SR=48000, tau=2*PI;
const unit=(v,l=0,h=1)=>max(l,min(h,v)), mix=(a,b,t)=>a+(b-a)*t;
function smooth(t,l,h){const u=unit((t-l)/(h-l));return u*u*(3-2*u)}

// Fourier coefficient of a unit-area half sine of width d periods.
function lobe(n,d){
 const q=2*n*d;
 return abs(1-q)<1e-5?PI/4:cos(.5*PI*q)/(1-q*q);
}
function radiator(){
 const R=new Float64Array(15),d=R.slice(),w=R.slice();
 const bandwidth=[74,108,136,176,221,318,417,553,697,826,967,1080,1240,1350,1630];
 return (g,C)=>{
  const {hz,F,high,effort:e,nasal:N,open,voice,presence:P}=g;
  const count=min(176,Math.floor(13600/hz));
  const scale=F[4]/4620;
  for(let i=0;i<5;i++)R[i]=F[i];
  for(let i=5;i<R.length;i++)R[i]=scale*(4620+1120*(i-4));
  for(let i=0;i<R.length;i++){
   d[i]=1/(R[i]*R[i]);
   w[i]=d[i]*bandwidth[i]*(1.02+.44*high+.37*g.air-.22*e+.16*N);
  }
  // A broad opening followed by a faster returning lobe and a rounded
  // contact transient. All three areas add up to zero at DC.
  const opening=.456-.11*e+.036*high,closing=.28-.106*e+.024*high;
  const contact=.37+.34*e,delay=.5*(opening+closing)+.034;
  const approach=.078-.054*e,leak=.036-.025*e;
  let energy=0;
  for(let j=1;j<=count;j++){
   const f=hz*j,f2=f*f;
   let pr=1,pi=0;
   for(let i=0;i<R.length;i++){
    const x=1-f2*d[i],y=f*w[i];
    const u=pr*x-pi*y;pi=pi*x+pr*y;pr=u;
   }
   const length=sqrt(pr*pr+pi*pi),inv=1/length;
   const u=f/(4400*scale),top=smooth(f,1120,2520),fade=1-smooth(f,9400,13600);
   // Approximate the omitted higher resonances in log magnitude and
   // bound their contribution for a very long simulated vocal tract.
   const correction=exp(min(8.5,u*u*(1+.012*u*u)));
   const cavity=(inv*correction)**.85;
   const gloss=(.66+1.62*P)*(.58+.67*e-.25*high);
   const oral=cavity*(1+(gloss-1)*top);
   const floor=.14+.20*top+.16*(1-open);
   const rim=sqrt(oral*oral+floor*floor)/(1+.06*oral);
   const murmur=(.082+.85/(1+((f-max(290,hz))/134)**2)+.21/(1+((f-1190)/170)**2)+.45/(1+((f-2510)/311)**2));
   const tube=mix(rim,3.14*murmur,.93*N)*fade;
   // Source and tract have separate phase responses. As pitch passes a
   // resonance, the corresponding partial swells and changes lag.
   const shift=tau*j*delay,a=tau*j*approach,b=tau*j*leak;
   const gain=contact/((1+a*a)*(1+b*b));
   const openLobe=lobe(j,opening);
   const vr=openLobe*cos(shift)-(1-contact)*lobe(j,closing)-gain*(1+a*b);
   const vi=openLobe*sin(shift)-gain*(a-b);
   C[j*2]=(vr*pr+vi*pi)*inv*tube;
   C[j*2+1]=(vi*pr-vr*pi)*inv*tube;
   energy+=(vr*vr+vi*vi)*tube*tube;
  }
  const rms=sqrt(max(.000001,.5*energy));
  // Leave part of the acoustic gain intact as a partial meets a resonance.
  const level=.057*g.volume*voice*unit((rms/2.65)**.34,.58,1.43)*(.84+.16*open)/rms;
  for(let i=2;i<=count*2+1;i++)C[i]*=level;
  C.fill(0,count*2+2);
  return count;
 };
}
class NoiseBand {
 a=0;b=0;c=0;z=0;x=0;y=0;u=0;
 set(hz,width){
  const r=exp(-PI*width/SR);
  this.a=2*r*cos(tau*hz/SR);this.b=-r*r;
  this.c=sqrt(1.5*(1-r*r));
 }
 sample(s){
  const z=this.a*this.x+this.b*this.y+this.c*(s-this.u);
  this.y=this.x;this.x=z;this.u=this.z;this.z=s;
  return z;
 }
}
// Lip and tongue jets. Gain, then three center/width pairs.
const place={
 p:[.047,725,680,1650,1170,4610,2450],b:[.010,770,640,1670,1360,4130,2240],
 t:[.023,2530,960,5240,1760,8780,3190],d:[.023,1880,1330,3690,2060,6670,3320],
 k:[.023,1720,1160,2480,1040,5220,2220],g:[.018,1530,910,2240,1440,4330,2230],
 m:[.006,710,420,1610,1110,4380,1970],l:[.009,1650,850,2590,1160,5480,2750],r:[.016,1230,730,1720,970,3460,1350],
 f:[.010,1510,850,3930,2390,8240,4360],v:[.005,1290,900,2210,1530,5560,2460],
 s:[.016,4430,1560,6840,2510,9230,3540],z:[.012,4180,1790,6170,2130,8790,3340],
 sh:[.013,2840,1030,3740,1490,7230,2590],
 th:[.007,1910,1520,3960,2150,6980,3840],dh:[.005,1340,1210,2930,1880,5790,2590]
};
function sing(plan,cues,opts,I){
 const out=I.samples(plan.duration),frames=phrasing(plan,cues,opts||{},I);
 const source=radiator(),noise=I.noise(plan.s.seed^0x56748df1),glottis=I.noise(plan.s.seed^0x8194d37c);
 const flow=I.noise(plan.s.seed^0x6279eabf),jet=I.noise(plan.s.seed^0x214745c6);
 const bands=Array.from({length:8},()=>new NoiseBand()),lips=Array.from({length:3},()=>new NoiseBand());
 const throat=Array.from({length:4},()=>new NoiseBand());
 const width=[155,193,278,396,640,1190,2140,3260],ratio=[1.29,1.72,2.14];
 let C=new Float64Array(356),H=C.slice(),delta=C.slice();
 let phase=0,tick=1,amp=0,change=0,jump=0,color=0,drift=0,old=0,hp=0,previous='s';
 let count=source(frames[0],C);
 for(let i=0,k=0;i<out.length;k++){
  const g=frames[max(0,k-1)],h=frames[k],next=source(h,H),n=2*max(count,next)+1;
  for(let l=2;l<=n;l++)delta[l]=(H[l]-C[l])/48;
  const {hz,F,air,roughness,high,voice}=g,step=(h.hz-hz)/48;
  for(let l=0;l<8;l++)bands[l].set(l<5?F[l]:F[4]*ratio[l-5],width[l]);
  previous=g.key||h.key||previous;
  const p=place[previous],shift=(.98+.23*drift)*(.7+.3*plan.s.scale);
  for(let l=0;l<3;l++)lips[l].set(p[1+l*2]*shift,p[2+l*2]);
  drift+=.084*(flow()-drift);
  const hiss=.00287*air*g.volume*(1-.83*g.nasal)*(1.35-.56*g.effort);
  const aspirate=.0095*g.turbulence;
  const puff=.0052*g.inhale;
  const depth=smooth(g.inProgress,.11,.97)+.33*drift;
  throat[0].set(670+225*depth,484);throat[1].set(1570-360*depth,870);
  throat[2].set(2390+530*depth,1410);throat[3].set(5380+770*depth,3630);
  for(let j=0;j<48&&i<out.length;j++,i++){
   phase+=tick*(hz+step*j)/SR;
   if(phase>=1){
    phase-=1;
    tick=1+glottis()*roughness*.0056;
    change=(.053*glottis()+.086*drift)*roughness;
    jump=.083*glottis()*roughness;
   }
   amp+=.034*(change-amp);color+=.135*(jump-color);
   // Harmonics share the closing instant. Traverse in order with a
   // complex rotation and interpolate both quadratures between frames.
   const co=cos(tau*phase),si=sin(tau*phase);
   let x=1,y=0,v=0,edge=0;
   for(let l=2;l<n;l+=2){
    const q=x*co-y*si;y=x*si+y*co;x=q;
    const val=x*C[l]-y*C[l+1];v+=val;
    if(l>6)edge+=val;
    C[l]+=delta[l];C[l+1]+=delta[l+1];
   }
   const aperture=sin(PI*unit((1-phase)/(.73-.19*g.effort)))**2;
   const a=noise()*(hiss*(.31+1.4*aperture)+aspirate);
   const wind=bands[0].sample(a)+.76*bands[1].sample(a)+.73*bands[2].sample(a)+.58*bands[3].sample(a)
    +.47*bands[4].sample(a)+.42*bands[5].sample(a)+.31*bands[6].sample(a)+.23*bands[7].sample(a);
   const b=jet(),c=jet();
   const fric=(.48*lips[0].sample(b)+.74*lips[1].sample(c)+.67*lips[2].sample(b))*p[0]*
    mix(g.jet,h.jet,j/48)*(.94+.17*voice*aperture+.31*drift)*(.91+.75*high);
   const gasp=puff*(.61*throat[0].sample(c)+.71*throat[1].sample(b)+.87*throat[2].sample(c)+.5*throat[3].sample(b));
   const signal=v*(1+amp)+edge*color+wind+fric+gasp;
   hp=signal-old+.996*hp;old=signal;out[i]=hp;
  }
  count=next;[H,C]=[C,H];
 }
 return out;
}
module.exports={sing};

return module.exports})();
bundle[75]=(()=>{const module={exports:{}};
// Grand. Two close perspectives on struck piano strings and a shared resonator.
// Grand.play(notes, Instrument, {duration,seed}) returns 48 kHz stereo.
// Each note has a time t and held length len in seconds, MIDI pitch, and velocity 0..1.
// A positive integer seed on a note preserves its strike across edits.
// Input time zero is the beginning of the key action. The sounded attack follows.
// Deliberately unmastered. Leave headroom when mixing many simultaneous keys.
// All excitation and vibrations are computed here. No external audio data.
const Grand = (()=>{
  'use strict';
  const sr=48000, tau=2*Math.PI;
  const clip=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
  const ease=x=>(x=clip(x),x*x*(3-2*x));
  function stream(s){
    let a=(s^0x4f62c729)|0;
    if(!a)a=6131;
    return ()=>{a^=a<<13;a^=a>>>17;a^=a<<5;return a/2147483648};
  }

  // Damped sinusoids. Taper the ends of short branches to avoid discontinuities.
  function mode(dst,amp,f,loss,phase,begin=0){
    // Four independently advancing phases, one per interleaved sample.
    // This evaluates the same 48 kHz waveform without an interpolation step.
    const d=Math.exp(-4*loss/sr),w=tau*f/sr;
    const a=2*d*Math.cos(4*w),b=d*d;
    const s=Math.cos(w),h=Math.sin(w),q=Math.exp(-loss/sr);
    const p=phase-8*w;
    let u0=amp*Math.sin(p)/b,z=amp*Math.cos(p)/b;
    let u1=q*(s*u0+h*z);z=q*(s*z-h*u0);
    let u2=q*(s*u1+h*z);z=q*(s*z-h*u1);
    let u3=q*(s*u2+h*z);z=q*(s*z-h*u2);
    let v0=q*(s*u3+h*z);z=q*(s*z-h*u3);
    let v1=q*(s*v0+h*z);z=q*(s*z-h*v0);
    let v2=q*(s*v1+h*z);z=q*(s*z-h*v1);
    let v3=q*(s*v2+h*z);
    const until=Math.min(dst.length,begin+Math.ceil(sr*5.9/loss));
    const roll=until===dst.length?until:Math.max(begin,until-144);
    let i=begin;
    for(;i+3<roll;i+=4){
      const x0=a*v0-b*u0,x1=a*v1-b*u1,x2=a*v2-b*u2,x3=a*v3-b*u3;
      u0=v0;v0=x0;u1=v1;v1=x1;u2=v2;v2=x2;u3=v3;v3=x3;
      dst[i]+=x0;dst[i+1]+=x1;dst[i+2]+=x2;dst[i+3]+=x3;
    }
    for(;i<until;i+=4){
      const x0=a*v0-b*u0,x1=a*v1-b*u1,x2=a*v2-b*u2,x3=a*v3-b*u3;
      u0=v0;v0=x0;u1=v1;v1=x1;u2=v2;v2=x2;u3=v3;v3=x3;
      const g=until===dst.length?1:ease((until-i)/144);
      dst[i]+=x0*g;
      if(i+1<until)dst[i+1]+=x1*g;
      if(i+2<until)dst[i+2]+=x2*g;
      if(i+3<until)dst[i+3]+=x3*g;
    }
  }
  function band(dst,src,f,bw,gain){
    const d=Math.exp(-Math.PI*bw/sr), a=2*d*Math.cos(tau*f/sr), b=d*d;
    const k=gain*Math.sqrt(1-b);
    let u=0,v=0,p=0,q=0;
    for(let i=0;i<src.length;i++){
      const x=a*v-b*u+k*(src[i]-q); u=v;v=x;dst[i]+=x;q=p;p=src[i];
    }
  }
  // While the hammer compresses, integrate the contact force back into the modes
  // and the returning force on the hammer. The velocities set partial amplitudes.
  function hitString(list,vel,key,strike,count,hardness){
    const dt=1/192000, f0=list[0].f,L=Math.min(1.92,.647*2**((60-key)/13.2));
    const mass=745/(4*L*f0*f0),hammer=.0081*2**((60-key)/52);
    const width=.0031/L;
    const stiffness=hardness*(1.4e10+7.6e10*vel**2);
    for(const m of list){
      const w=tau*m.f,b=Math.sin(Math.PI*strike*m.n)*Math.exp(-.5*(width*Math.PI*m.n)**2);
      m.C=Math.cos(w*dt);m.S=Math.sin(w*dt);m.b=b;m.g=b*2/(mass*w);m.X=0;m.V=0;
    }
    let v=.23+4.29*vel**1.34, y=0, k=0;
    for(;k<1728;k++){
      let z=0;
      for(const m of list)z+=m.X*m.b;
      const dent=y-z;
      const impulse=dent<=0?0:Math.min(230,stiffness*dent**2.47)*dt;
      v-=impulse/hammer;y+=v*dt;
      for(const m of list){
        const u=m.X,w=m.V+impulse*m.g/count;
        m.X=m.C*u+m.S*w;
        m.V=m.C*w-m.S*u;
      }
      if(v<0&&y<-.001)break;
    }
    for(const m of list){
      m.a0=m.n*Math.hypot(m.V,m.X);
      m.p0=Math.atan2(m.X,m.V)-tau*m.f*dt*k;
    }
  }

  // Modeled spruce resonances respond to every key, with a different projection
  // at each point along the bridge. High modes spread out and fade quickly.
  function board(out,key,f0,strength,vel){
    const rand=stream(612915), bridge=stream(32621+Math.round(key));
    for(let j=0;j<88;j++){
      const f=74*2**((j+.29*rand())/11.4);
      const loss=(15+f*.032)*(1+.3*rand());
      const coupling=.58+.42*Math.cos(tau*f/f0);
      const broad=.60/(1+Math.pow(f/790,1.16))+.23*Math.exp(-Math.abs(Math.log2(f/f0))*.62);
      const level=.32*strength*coupling*(.18+bridge())*broad*(1+.45*vel);
      mode(out,level,f,loss,rand()*1.4);
    }
  }
  // Airborne attack and a restrained, lower keybed impact. Both are brief and
  // consequently do not create a static noise floor during held notes.
  function action(out,start,level,vel,rand,release=false){
    const size=Math.min(out.length-start,Math.ceil(.14*sr));
    if(size<1)return;
    const x=new Float64Array(size), y=new Float64Array(size);
    for(let i=0;i<size;i++){
      const t=i/sr;
      x[i]=rand()*Math.exp(-t/(release ? .014 : .008))*(1-Math.exp(-t/(release ? .006 : .00128)));
    }
    band(y,x,377,296,2.45);
    band(y,x,940,658,.96);
    if(!release){
      band(y,x,2880,2080,.36+.17*vel);
      band(y,x,6430,4600,.174+.135*vel);
      band(y,x,10400,3900,.093+.086*vel);
    }
    const bed=Math.round(sr*(.008+.003*rand()));
    for(const [f,a,d] of [[102,1.1,33],[171,.62,36],[251,.28,37],[368,.14,47],[577,.09,58]]){
      mode(y,a*(1+.22*rand()),f,d,0,bed);
    }
    for(let i=0;i<size;i++)out[i+start]+=level*y[i]*ease((size-i)/450);
  }
  // Unstruck treble and duplex strings continue vibrating after damping.
  function sympathetic(out,f0,level,wood){
    const ring=new Float64Array(Math.min(out.length,Math.round(sr*1.95)));
    for(let i=0;i<22;i++){
      const n=1+Math.floor((i/22)**1.4*9);
      const f=f0*n*2**(wood()*.78/12);
      if(f>15700)continue;
      mode(ring,.099*level/n**.58,f,2.34+f/910+1.1*wood(),Math.PI*wood());
    }
    for(let i=0;i<23;i++){
      const f=2**((83+(i+1)*1.5-69)/12)*440;
      const coincidence=.2+.8*Math.cos(Math.PI*f/f0)**6;
      mode(ring,level*.045*coincidence,f,2.8+f/1190+wood(),Math.PI*wood());
    }
    for(let i=0;i<ring.length;i++)out[i]+=ring[i]*ease(i/(.016*sr))*ease((ring.length-i)/2304);
  }

  // Dispersive lid return, with a distinct path from each part of the keyboard.
  // Direct sound and the two paths are never separated by more than a few ms per tap.
  function lid(z,delays){
    const gain=[.46,-.51,.38,-.42];
    for(let j=0;j<delays.length;j++){
      const ring=new Float64Array(delays[j]),a=gain[j];
      let k=0;
      for(let i=0;i<z.length;i++){
        const x=z[i],v=ring[k]-a*x;
        ring[k]=x+a*v;z[i]=v;k++;if(k===ring.length)k=0;
      }
    }
  }

  // Finite coupled waves in the soundboard. Four short paths exchange
  // energy at the bridge before leaking a little into each microphone.
  function soundboard(l,r){
    const a=new Float64Array(97),b=new Float64Array(163),c=new Float64Array(263),d=new Float64Array(433);
    let i=0,j=0,k=0,m=0,A=0,B=0,C=0,D=0;
    for(let t=0;t<l.length;t++){
      A+=.65*(a[i]-A);B+=.72*(b[j]-B);C+=.64*(c[k]-C);D+=.81*(d[m]-D);
      const x=l[t],y=r[t],s=.5*(A+B+C+D);
      a[i]=x+.78*(s-A);
      b[j]=y+.74*(s-B);
      c[k]=-x+.79*(s-C);
      d[m]=y+.66*(s-D);
      i++;j++;k++;m++;
      if(i===a.length)i=0;if(j===b.length)j=0;
      if(k===c.length)k=0;if(m===d.length)m=0;
      l[t]=.38*x+.45*A+.41*B-.49*C+.38*D;
      r[t]=.38*y-.41*A+.49*B-.36*C-.42*D;
    }
  }

  // Broadband bridge impulse is followed by a wash of closely spaced
  // neighbouring modes. Their natural frequencies are fixed to the soundboard.
  function hammer(out,f0,level,vel,wood){
    const ring=new Float64Array(Math.min(out.length,sr));
    const board=stream(14526);
    for(let n=0;n<131;n++){
      const f=87*2**((n+.36*board())/17.85);
      const ratio=f/f0;
      const proximity=.32+.68*Math.cos(Math.PI*ratio)**8;
      const shape=(1-.5/(1+(f/160)**4))*(.65+.65*vel)/(1+(f/2200)**1.3);
      mode(ring,level*.119*shape*proximity*(1+.55*wood()),f,14+5*board()+f/170,Math.PI*wood());
    }
    for(let i=0;i<ring.length;i++)out[i]+=ring[i]*ease(i/(.004*sr))*ease((ring.length-i)/1200);
  }
  function stroke(out,at,key,hold,velocity,seed){
    const vel=clip(velocity),low=ease((58-key)/34),top=ease((key-78)/12);
    const length=Math.min(out[0].length-at,Math.round((hold+.84+.62*low+.76*top)*sr));
    if(length<=0||!vel)return;
    const x=new Float64Array(length), y=new Float64Array(length);
    const rand=stream(seed),wood=stream(Math.round(key)*92471);
    // Taper the loudest strikes for headroom, retaining the change in hammer tone.
    const level=Math.pow(vel,1.24)*.236*(1-.174*top)*(1-.26*ease((vel-.61)/.41));
    const stretch=Math.sign(key-69)*((Math.abs(key-69)/39)**2.15)*11;
    const f0=440*2**((key-69+stretch/100)/12);
    const stiff=(.000076+.000105*low+.000195*2**((key-62)/10.9))*(1+.083*wood());
    const strike=.147-.024*low+.016*top+.002*wood()+.00082*rand();
    const spread=1.22+.21*wood()+.061*rand();
    const strings=key<30?1:key<43?2:3;
    const hardness=1+.07*wood()+.024*rand();
    const modes=[];
    let power=0;
    for(let n=1;n<=143;n++){
      const f=f0*n*Math.sqrt((1+stiff*n*n)/(1+stiff));
      if(f>19400)break;
      const weight=(1-.45/(1+(f/77)**4))*(1+.11*Math.sin(f/68)+.094*Math.sin(f/35));
      const loss=(.32+.41*(f0/262)**.86+.253*(n-1)**.78+1.17*(f/1540)**1.36+top*2.15)*(1+.15*wood());
      modes.push({n,f,weight,loss});
    }
    // 192 kHz for the short hammer collision. Every radiating path runs at 48 kHz.
    hitString(modes,vel,key,strike,strings,hardness);
    for(const m of modes){
      const {n,f}=m;
      m.amp=m.a0*m.weight*(1+.265*wood())*n**(.54*vel-.57+.121*ease((key-45)/24)-.25*top);
      m.phase=m.p0+wood()*.68+1.12*Math.atan((f-360)/127);
      power+=m.amp*m.amp;
    }
    const initial=.635*level/Math.sqrt(power);
    for(const {n,f,amp,loss,phase} of modes){
      const a=initial*amp;
      if(n>14&&Math.abs(a)<.000027)continue;
      const cents=spread*(.96+.04*n)*(1+.09*wood());
      if(strings===1||n>11)mode(x,a,f,loss,phase);
      else {
        if(strings===3)mode(x,a*.43,f,loss,phase);
        mode(x,a*(strings===3 ? .31 : .54),f*2**(-cents/1200),loss*.95,phase-.08);
        mode(y,a*(strings===3 ? .26 : .46),f*2**(.93*cents/1200),loss*1.04,phase+.08);
      }
      // A slower orthogonal polarization and a splash of rapidly dispersing bridge energy.
      if(n<=14)mode(y,a*.452,f*2**((.59+wood()*.54)/1200),loss*.49,phase+1.06);
      if(n<=7)for(const sign of [-1,1]){
        mode(x,a*.48,f*2**((sign*6.2+wood()*3.01)/1200),loss+6.1+n*.12,phase+wood()*2.4);
        mode(y,a*.48,f*2**((sign*23.8+wood()*7.02)/1200),loss+17+n*.18,phase+wood()*3.04);
      }
      mode(y,a*(.11+.095*(f/1950)**.69),f*1.0021,loss+14+n*.41,phase-.4);
      mode(x,a*(.07+.116*(f/1240)**.75),f*1.001,loss+34+n*1.6,phase-.1);
    }
    board(x,key,f0,level,vel);
    const start=.0013+.0014*(1-vel)+.001*low;
    const bloom=.0052+.0072*(1-vel)+.003*low;
    // In the highest octave the strings ring freely after the fingers lift.
    const damper=(13.1-5*low)*(1-top);
    for(let i=0;i<length;i++){
      const t=i/sr,after=t-hold;
      const cut=after<=0?1:Math.exp(-damper*after*ease(after/.048));
      const gain=ease((t-start)/bloom)*cut*(1-.29*Math.exp(-t/.043));
      x[i]*=gain;y[i]*=gain;
    }
    hammer(y,f0,level,vel,stream(Math.round(key)*71863));
    sympathetic(y,f0,level,stream(Math.round(key)*23767));
    action(x,0,level*(.073+.008*(1-vel)),vel,rand);
    action(x,Math.round(sr*hold),level*.0037*(1-top),vel,rand,true);
    // Each microphone hears both polarization banks in different proportions.
    // The two perspectives share the same direct tone for a stable mono fold.
    const copy=new Float64Array(length);
    for(let i=0;i<length;i++)copy[i]=x[i]+y[i];
    const right=copy.slice();
    lid(copy,[31,53,71,113]);lid(right,[47,59,103,139]);
    soundboard(copy,right);
    const pan=clip((key-53)*.023,-.49,.52);
    const gl=.75*Math.sqrt(1-pan),gr=.75*Math.sqrt(1+pan);
    const L=out[0],R=out[1];
    for(let i=0;i<length;i++){
      const mid=x[i]+y[i],side=.11*(x[i]-1.45*y[i]);
      const fade=ease((length-1-i)/(sr*.049));
      L[at+i]+=gl*fade*(mid+side+.35*copy[i]);
      R[at+i]+=gr*fade*(mid-side+.35*right[i]);
    }
  }
  function play(notes,I,{duration,seed=1452}={}){
    if(duration==null)duration=notes.reduce((long,n)=>Math.max(long,n.t+n.len+1.5),0);
    if(!Number.isFinite(duration)||duration<0||!Number.isFinite(seed))throw new RangeError('Invalid duration or seed');
    if(I.SR!=null&&I.SR!==sr)throw new RangeError('Expected 48 kHz');
    const out=I.stereo(duration);
    for(const [i,{t,pitch,len,velocity,seed:strikeSeed}] of notes.entries()){
      if(![t,pitch,len,velocity].every(Number.isFinite)||t<0||pitch<21||pitch>108||len<0)throw new RangeError('Invalid piano note '+i);
      if(strikeSeed!==undefined&&(!Number.isInteger(strikeSeed)||strikeSeed<1))throw new RangeError('Invalid piano seed '+i);
      stroke(out,Math.round(sr*t),pitch,len,velocity,strikeSeed??(seed+i));
    }
    return out;
  }
  return {play,sr};
})();
if(typeof module!=='undefined'&&module.exports)module.exports=Grand;

return module.exports})();
bundle[76]=(()=>{const module={exports:{}};
// Felt. A deterministic struck-string instrument in plain JavaScript.
// Felt.note(MIDI key, seconds until damper returns, strike strength 0..1, integer seed)
// Mono output at 48 kHz. No waveform data, model weights or external code.
// Simulate contact at 96 kHz. The soundboard and resonant bank run at
// 16 kHz for a deliberately dark sound, then interpolate to the output rate.
const Felt = (()=>{
  'use strict';
  const sr=16000, tau=2*Math.PI;
  const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
  const smooth=x=>(x=clamp(x),x*x*(3-2*x));
  function stream(s) {
    let a=(s^0x4f62c729)|0;
    if(!a)a=6131;
    return ()=>{a^=a<<13;a^=a>>>17;a^=a<<5;return a/2147483648};
  }
  // Each mode is a pair of poles. Interference between strings is left intact.
  function mode(dst,amp,f,loss,phase,begin=0){
    const decay=Math.exp(-loss/sr), w=tau*f/sr;
    const A=2*decay*Math.cos(w),B=decay*decay;
    let u=amp*Math.sin(phase-2*w)/B,v=amp*Math.sin(phase-w)/decay;
    const until=Math.min(dst.length,begin+Math.ceil(sr*5.9/loss));
    const roll=until===dst.length?until:Math.max(begin,until-48);
    for(let i=begin;i<roll;i++){
      const x=A*v-B*u;u=v;v=x;dst[i]+=x;
    }
    for(let i=roll;i<until;i++){
      const x=A*v-B*u;u=v;v=x;dst[i]+=x*smooth((until-i)/48);
    }
  }
  function color(dst,src,f,bw,gain){
    const d=Math.exp(-Math.PI*bw/sr), a=2*d*Math.cos(tau*f/sr), b=d*d;
    const k=gain*Math.sqrt(1-b);
    let u=0,v=0,p=0,q=0;
    for(let i=0;i<src.length;i++){
      const x=a*v-b*u+k*(src[i]-q); u=v;v=x;dst[i]+=x;q=p;p=src[i];
    }
  }
  // Quiet mechanism. Soft hammer friction precedes the board impulse, followed
  // by a lower knock when the key bottoms, then a cushioned damper landing.
  function contact(out,start,energy,vel,rand,release=false){
    const size=Math.min(out.length-start,Math.ceil(.152*sr));
    const x=new Float64Array(size), y=new Float64Array(size);
    const b=release ? .008 : .0017+.0013*(1-vel);
    for(let i=0;i<size;i++){
      const t=i/sr;
      const fuzz=Math.exp(-t/(release ? .014 : .009))*(1-Math.exp(-t/b));
      x[i]=rand()*fuzz;
    }
    color(y,x,335,270,2.85);
    color(y,x,920,660,.92);
    if(!release)color(y,x,2600,2200,.24+.21*vel);
    if(!release)color(y,x,5800,4100,.082+.11*vel);
    const bed=Math.floor(sr*(.009+.004*rand()));
    for(const [pitch,strength,loss] of [[93,1.32,33],[166,.74,36],[268,.23,32],[376,.13,44],[476,.10,52],[710,.06,65]]){
      mode(y,strength*(1+.25*rand()),pitch,loss,0,bed);
    }
    for(let i=0;i<size;i++)out[i+start]+=energy*y[i]*smooth((size-i)/200);
  }
  // Finite soundboard and low-Q sympathetic modes radiating after the initial strike.
  // Different notes excite the same set of body poles with different strength.
  function body(out,key,strength,vel){
    const r=stream(8625),pan=stream(39577+Math.round(key));
    const f0=440*2**((key-69)/12);
    const modes=55;
    for(let i=0;i<modes;i++){
      const f=74*2**((i+.27*r())/9.1);
      const loss=23+f*.021+9*r();
      const hit=.42+.58*Math.cos(2*Math.PI*(f/f0));
      const broad=.5/(1+Math.pow(f/600,1.3))+.25*Math.exp(-Math.abs(Math.log2(f/f0))*.68);
      const k=.224*strength*hit*(.22+pan())*broad*(1+.3*vel);
      mode(out,k,f,loss,0);
    }
  }
  // Solve a hammer compression and string deflection model for the first 9 ms.
  // Energy handed to each string mode depends on speed, strike location and felt.
  // X and V hold displacement and velocity divided by angular frequency.
  function hitString(list,vel,key,strike,count,hardness){
    const dt=1/96000, f0=list[0].f, L=Math.min(1.52,.59*2**((60-key)/13.5));
    const m=715/(4*L*f0*f0),mh=.0084*2**((60-key)/57);
    const Q=.0052/L;
    const k=hardness*(.83e10+4.6e10*vel**2);
    for(const m0 of list){
      const w=tau*m0.f, b=Math.sin(Math.PI*strike*m0.n)*Math.exp(-.5*(Q*Math.PI*m0.n)**2);
      m0.C=Math.cos(w*dt);m0.S=Math.sin(w*dt);m0.b=b;m0.g=b*2/(m*w);m0.X=0;m0.V=0;
    }
    let v=.16+3.9*vel**1.43, y=0, kStep=0;
    for(;kStep<864;kStep++){
      let z=0;
      for(const m0 of list)z+=m0.X*m0.b;
      const dent=y-z;
      const impulse=dent<=0?0:Math.min(140,k*dent**2.47)*dt;
      v-=impulse/mh;y+=v*dt;
      for(const m0 of list){
        const u=m0.X,w=m0.V+impulse*m0.g/count;
        m0.X=m0.C*u+m0.S*w;
        m0.V=m0.C*w-m0.S*u;
      }
      if(v<0&&y<-.001)break;
    }
    for(const m0 of list){
      m0.a0=m0.n*Math.hypot(m0.V,m0.X);
      m0.p0=Math.atan2(m0.X,m0.V)-tau*m0.f*dt*kStep;
    }
  }
  // Additional energy stored in the frame and freely vibrating strings.
  // Unplayed neighbouring strings have much shorter sustain than the key itself.
  function bloomSound(out,f0,velocity,strength,rand,wood){
    const ring=new Float64Array(Math.min(out.length,sr*2));
    const low=clamp(380/f0,.26,1);
    for(let k=0;k<15;k++){
      const n=1+Math.floor((k/15)**1.44*6);
      const f=n*f0*2**((wood()*1.23)/12);
      if(f>6950)continue;
      const level=.057*strength/(n**.74)*(.62+.75*velocity);
      const damp=2.35+f/620+1.55*rand();
      mode(ring,level,f,damp,wood()*Math.PI);
    }
    for(let k=0;k<11;k++){
      const f=114*2**(.49*k+.06*wood());
      mode(ring,strength*.022,f,3.81+1.8*wood()+f/750,wood()*Math.PI);
    }
    for(let i=0;i<ring.length;i++)out[i]+=ring[i]*smooth(i/(.028*sr))*(.52+.48*low)*smooth((ring.length-i)/2048);
  }
  // Very short dispersive return from the case and raised lid.
  function lid(out){
    const n=Math.min(sr*4,out.length);
    const delays=[47,79,113,149,187], g=[.44,-.51,.43,-.55,.52];
    const z=Float64Array.from(out.subarray(0,n));
    for(let j=0;j<delays.length;j++){
      const ring=new Float64Array(delays[j]),a=g[j];
      let k=0;
      for(let i=0;i<n;i++){
        const input=z[i];
        const v=ring[k]-a*input;
        ring[k]=input+a*v;
        z[i]=v;k++;if(k===ring.length)k=0;
      }
    }
    let d=0;
    for(let i=0;i<n;i++){
      d+=.79*(z[i]-d);
      out[i]=.90*out[i]+.42*d*smooth((n-i)/1700);
    }
  }
  function note(midi,hold,velocity=.56,seed=1){
    if(![midi,hold,velocity,seed].every(Number.isFinite)||midi<21||midi>108||hold<0||hold>120)
      throw new RangeError('Expected key 21–108, hold 0–120 seconds and finite parameters');
    const vel=clamp(velocity),low=smooth((57-midi)/32),top=smooth((midi-78)/16);
    const ring=.85+.72*low+.48*top;
    const length=Math.round((hold+ring)*sr);
    const out=new Float64Array(length);
    const result=new Float64Array(Math.round((hold+ring)*48000));
    if(!vel)return result;
    const rand=stream(seed), wood=stream(Math.round(midi)*174299);
    const strength=Math.pow(vel,1.21)*.261*(1-.12*top);
    const stretch=Math.sign(midi-69)*((Math.abs(midi-69)/39)**2.03)*16;
    const f0=440*2**((midi-69+stretch/100)/12);
    // Inharmonicity from bending stiffness increases towards the ends of the keyboard.
    const stiff=(.00017+.00030*low+.00039*2**((midi-62)/11))*(1+.10*wood());
    const strike=.132-.018*low+.018*top+.003*wood()+.0018*rand();
    const spread=1.27+.23*wood()+.14*rand();
    const strings=midi<30?1:midi<43?2:3;
    const voicing=1+.086*wood()+.018*rand();
    const seconds=1/(.38+.38*(f0/262)**.94);
    const modes=[];
    let power=0;
    for(let n=1;n<=54;n++){
      const f=f0*n*Math.sqrt((1+stiff*n*n)/(1+stiff));
      if(f>7100)break;
      const weight=((1-.63/(1+(f/96)**4))*(1+.14*Math.sin(f/72)+.085*Math.sin(f/31)));
      const loss=(1/seconds+.35*(n-1)**.78+.63*(f/1630)**1.19)*(1+.12*wood());
      modes.push({n,f,weight,loss});
    }
    hitString(modes,vel,midi,strike,strings,voicing);
    for(const m of modes){
      m.amp=m.a0*m.weight*(1+.4*wood())*m.n**(.39*vel-.58);
      m.phase=m.p0+wood()*.75+Math.atan((m.f-400)/74);
      power+=m.amp*m.amp;
    }
    const unisons=strings===1?[[0,1]]:strings===2?[[-.53,.59],[.58,.41]]:[[0,.44],[-.76,.32],[.94,.24]];

    const initial=.62*strength/Math.sqrt(power);
    // The slow additional mode models a second plane of vibration.
    // The fast branches supply the broader initial attack.
    for(const {n,f,amp,loss,phase} of modes){
      const amount=initial*amp; if(Math.abs(amount)<.00019)continue;
      if(n>8)mode(out,amount,f,loss,phase);
      else for(const [side,level] of unisons){
        const offset=side*spread*(.92+.08*n)*(1+.1*wood());
        mode(out,amount*level,f*2**(offset/1200),loss,phase+side*.09);
      }
      if(n<=9)mode(out,amount*.32,f*2**((1.12+wood()*.61)/1200),loss*.42,phase+.96);
      if(n<=5)for(const side of [-1,1]){
        mode(out,amount*.32,f*2**((side*6.1+wood()*3.03)/1200),loss+6+n*.11,phase+wood()*1.8);
        mode(out,amount*.29,f*2**((side*23.1+wood()*7.28)/1200),loss+19+n*.2,phase+wood()*3.1);
      }
      if(n<=25)mode(out,amount*(.12+.08*(f/1750)),f*1.0025,loss+12+n*.7,phase-.23);
      if(n<=31)mode(out,amount*(.08+.075*(f/1470)),f*1.001,loss+32+n*2.15,phase-.1);
    }
    body(out,midi,strength,vel);
    const start=.004+.003*(1-vel)+.001*low;
    const bloom=.005+.008*(1-vel)+.006*low;
    const damper=(13-5*low-7*top);
    for(let i=0;i<out.length;i++){
      const t=i/sr,after=t-hold;
      const cut=after<=0?1:Math.exp(-damper*after*smooth(after/.051));
      out[i]*=smooth((t-start)/bloom)*cut;
    }
    bloomSound(out,f0,vel,strength,rand,wood);
    lid(out);
    contact(out,0,strength*(.075+.063*(1-vel)),vel,rand);
    contact(out,Math.round(sr*hold),strength*.004*(1-top),vel,rand,true);
    for(let i=0;i<out.length;i++){
      const x=out[i]*smooth((length-1-i)/(sr*.045));
      out[i]=x/(1+.28*x*x);
    }
    // Third-order interpolation for the two intermediate output samples.
    for(let i=1;i<length-2;i++){
      const a=out[i-1],b=out[i],c=out[i+1],d=out[i+2];
      result[i*3]=b;
      result[i*3+1]=(-5*a+60*b+30*c-4*d)/81;
      result[i*3+2]=(-4*a+30*b+60*c-5*d)/81;
    }
    return result;
  }
  return {note,sr:48000};
})();
if(typeof module!=='undefined'&&module.exports)module.exports=Felt;

return module.exports})();
bundle[77]=(()=>{const module={exports:{}};
// A small inverse sound-design experiment. No samples, training, libraries or random input.
// Excite damped modes, measure the resulting sound, then choose the strike and damping.
const Struck = (() => {
  'use strict';
  const sr = 48000, head = 4800, nfft = 8192, k = Math.log(1000)/2;
  const clamp=(x,a,b)=>Math.min(b,Math.max(a,x));
  const presets=Object.freeze({
    wood:Object.freeze({body:'wood',midi:60,brightness:.035,decay:.45}),
    bell:Object.freeze({body:'bell',midi:60,brightness:.32,decay:2.4})
  });
  // Mode frequency / nominal pitch, coupling, decay relative to fundamental.
  // Stylised bars and bells, with brief modes for the sound of contact.
  const modes={
    wood:[
      [1,1,1],[2.016,.109,.56],[3.987,.565,.49],[4.049,.116,.32],
      [9.08,.285,.23],[12.7,.106,.16],[16.48,.112,.093],[23.34,.08,.076],
      [.729,.46,.061],[1.43,.432,.076],[2.59,-.265,.051],[5.05,-.18,.061],
      [7.37,.23,.045],[13.73,-.154,.038],[20.1,-.11,.038]
    ],
    bell:[
      [1,.94,1],[2.008,.39,.79],[2.391,.174,.61],[2.409,.096,.53],
      [3.005,.127,.74],[4.012,.60,.61],[4.029,.329,.64],[5.374,.25,.49],
      [6.038,.231,.41],[8.172,.227,.30],[8.206,.143,.32],[10.16,.212,.27],
      [12.43,.21,.18],[15.783,-.187,.21],[19.59,.147,.14],[23.31,.114,.12],
      [27.741,-.118,.063],[32.31,.08,.063],[38.02,-.088,.039]
    ]
  };
  // Two response components allow an exact quadratic measurement of how the
  // first 100 ms change when a firmer mallet excites the upper modes.
  function modesAt({body,midi,damping},len){
    const f0=440*2**((midi-69)/12);
    const soft=new Float64Array(len),hard=new Float64Array(len);
    for(const [ratio,coupling,life] of modes[body]){
      const f=f0*ratio;
      if(f>19000)continue;
      const sensitivity=ratio===1 ? 0 : 1/(1+(763/f)**14);
      const w=2*Math.PI*f/sr;
      const r=Math.exp(-k/(sr*damping*life));
      const a=2*r*Math.cos(w),b=r*r;
      let v=0,old=-coupling*Math.sin(w)/r;
      const limit=Math.min(len,Math.ceil(4*sr*damping*life));
      for(let i=0;i<limit;i++){
        soft[i]+=v*(1-sensitivity);
        hard[i]+=v*sensitivity;
        const next=a*v-b*old;old=v;v=next;
      }
    }
    // Continuous attack with finite contact time.
    const contact=body==='wood'?103:65;
    for(let i=0;i<contact;i++){
      const a=i/contact,shape=a*a*(3-2*a);
      soft[i]*=shape;hard[i]*=shape;
    }
    return [soft,hard];
  }
  function spectrum(x){
    // In-place radix-2 FFT, Hann window, real input. Retain the complex
    // coefficients because different modes may interfere.
    const re=new Float64Array(nfft),im=new Float64Array(nfft);
    for(let i=0,j=0;i<nfft;i++){
      if(i<head)re[j]=x[i]*(.5-.5*Math.cos(2*Math.PI*i/(head-1)));
      let bit=nfft>>1;while(j&bit){j^=bit;bit>>=1}j|=bit;
    }
    for(let span=2;span<=nfft;span*=2){
      const cs=Math.cos(2*Math.PI/span),sn=-Math.sin(2*Math.PI/span);
      for(let b=0;b<nfft;b+=span){
        let wr=1,wi=0;
        for(let i=b;i<b+span/2;i++){
          const j=i+span/2,tr=wr*re[j]-wi*im[j],ti=wi*re[j]+wr*im[j];
          re[j]=re[i]-tr;im[j]=im[i]-ti;re[i]+=tr;im[i]+=ti;
          const nx=wr*cs-wi*sn;wi=wi*cs+wr*sn;wr=nx;
        }
      }
    }
    return [re,im];
  }
  function bandPower(x,y,high){
    let e=0;
    for(let i=high?Math.floor(1000*nfft/sr)+1:0;i<=nfft/2;i++)
      e+=((i===0||i===nfft/2) ? .5 : 1)*(x[0][i]*y[0][i]+x[1][i]*y[1][i]);
    return e;
  }
  function decay(audio){
    // Peak to final -30 dB crossing, 30 ms RMS windows every 2 ms.
    const width=1440,step=96;
    const env=new Float64Array(1+Math.floor((audio.length-width)/step));
    let energy=0,peak=0;
    for(let n=0;n<width;n++)energy+=audio[n]*audio[n];
    env[0]=energy;
    for(let i=1;i<env.length;i++){
      const left=(i-1)*step;
      for(let j=left;j<left+step;j++)energy+=audio[j+width]**2-audio[j]**2;
      env[i]=Math.max(0,energy);if(env[i]>env[peak])peak=i;
    }
    if(env[peak]<=1e-25)return 0;
    const floor=env[peak]*.001;
    let j=env.length-1;while(j>peak&&env[j]<floor)j--;
    if(j===env.length-1)return Infinity;
    return (j-peak+(env[j]-floor)/(env[j]-env[j+1]))*step/sr;
  }
  function measure(audio){
    if(audio.length<head)throw RangeError('Need at least 100 ms of mono audio at 48 kHz');
    const z=spectrum(audio);
    return {brightness:bandPower(z,z,true)/Math.max(bandPower(z,z,false),1e-30),decay:decay(audio)};
  }
  function strikeFor(settings,target){
    const [x,y]=modesAt(settings,head).map(spectrum);
    const polynomial=band=>{
      const a=bandPower(x,x,band),b=2*bandPower(x,y,band),c=bandPower(y,y,band);
      return h=>a+h*(b+h*c);
    };
    const upper=polynomial(true),total=polynomial(false);
    let lo=.012,hi=5;
    for(let i=0;i<25;i++){
      const h=(lo+hi)/2;
      if(upper(h)<target*total(h))lo=h;else hi=h;
    }
    return (lo+hi)/2;
  }
  function validate(body,midi){
    if(!Object.hasOwn(modes,body)||!Number.isFinite(midi)||midi<36||midi>96)
      throw RangeError('Choose wood or bell and MIDI pitch 36–96');
  }
  function render(recipe){
    const {body,midi,damping,strike}=recipe;
    validate(body,midi);
    if(!(Number.isFinite(damping)&&Number.isFinite(strike)&&damping>=.12&&damping<=5&&strike>=0&&strike<=5))throw RangeError('Recipe out of range');
    const len=Math.ceil(sr*(2.46*damping+.16));
    const [x,y]=modesAt(recipe,len);
    let peak=0,energy=0;
    for(let i=0;i<len;i++){
      x[i]+=strike*y[i];
      if(i>=len-1440)x[i]*=(len-1-i)/1440;
      if(i<head)energy+=x[i]**2;
      peak=Math.max(peak,Math.abs(x[i]));
    }
    const gain=Math.min(.81/peak,.14*Math.sqrt(head/energy));
    for(let i=0;i<len;i++)x[i]*=gain;
    return x;
  }
  function solve(input=presets.wood){
    const {body='wood',midi=60,brightness,decay:goal}=input;
    validate(body,midi);
    if(!Number.isFinite(brightness)||!Number.isFinite(goal))throw TypeError('Numeric brightness and decay required');
    const target={brightness,decay:goal};
    let damping=clamp(goal,.12,5),lo=.12,hi=5,best=null;
    const trials=[];
    for(let i=0;i<9;i++){
      const strike=strikeFor({midi,body,damping},brightness);
      const recipe={body,midi,damping,strike};
      const audio=render(recipe),measured=measure(audio);
      const error=Math.abs(goal-measured.decay),berr=Math.abs(brightness-measured.brightness);
      const loss=error+berr;
      trials.push({...recipe,...measured});
      if(!best||loss<best.loss)best={audio,recipe,measured,loss};
      if((error<.003&&berr<.0005)||(error<.00005&&berr>.003))break;
      if(goal<measured.decay)hi=damping;else lo=damping;
      const next=clamp(damping*goal/measured.decay,.12,5);
      if(lo>=hi||(next===damping&&(next===.12||next===5)))break;
      damping=(next<lo||next>hi)?(lo+hi)/2:next;
    }
    const {audio,recipe,measured}=best;
    const issues=[];
    if(brightness<0||brightness>1||Math.abs(measured.brightness-brightness)>.003)issues.push('brightness');
    if(goal<=0||Math.abs(measured.decay-goal)>.02)issues.push('decay');
    const feasible=!issues.length;
    const reason=feasible?'':'Missed '+issues.join(' and ')+' within the search limits.';
    return {audio,recipe,target,measured,feasible,reason,trials};
  }
  return {presets,render,measure,solve,sr};
})();
if(typeof module!=='undefined')module.exports=Struck;

return module.exports})();
bundle[78]=(()=>{const module={exports:{}};
// Optional stereo bus gain. Calculate the control curve once for the
// whole recording and print the same moves onto every exported stem.
'use strict';
const sr=48000,block=12,step=block/sr,db=v=>10*Math.log10(Math.max(1e-24,v));
const {min,max,abs,exp}=Math;
const ranges={
  threshold:[1.3,-14,20],ratio:[1.57,1,8],attack:[.018,.001,.2],release:[.123,.018,1],
  knee:[6,0,24],filter:[84,0,500],crest:[11.5,5,32],lookahead:[.0025,.001,.02],
  recovery:[.06,.012,.5],limit:[4,0,12],range:[3,0,12]
};
function settings(raw){
  if(raw===true)raw={};
  if(!raw||typeof raw!=='object'||Array.isArray(raw))throw Error('Use dynamics:true or an object');
  for(const name of Object.keys(raw))if(!Object.hasOwn(ranges,name))throw Error('Unknown dynamics control '+name);
  const c={};
  for(const [name,[d,lo,hi]] of Object.entries(ranges)){
    const v=raw[name]??d;
    if(!Number.isFinite(v)||v<lo||v>hi)throw RangeError('dynamics '+name+' should be in '+lo+'…'+hi);
    c[name]=v;
  }
  return c;
}
function reference(input,span){
  // The upper quartile of active, non-overlapping passages gives the
  // compressor a reference that is stable across overall volume changes.
  const powers=[];
  let peak=0;
  for(let base=0;base<input.length;base+=span){
    const end=min(input.length,base+span);
    if(base&&end-base<span/3)break;
    let sum=0;for(let j=base;j<end;j++)sum+=input[j];
    const e=sum/(end-base);
    powers.push(e);if(e>peak)peak=e;
  }
  const heard=powers.filter(x=>x>=peak*.004).sort((a,b)=>a-b);
  return db(heard[Math.floor(heard.length*.75)]??0);
}
function curve([L,R],c){
  const n=L.length,count=Math.ceil(n/block),raw=new Float64Array(count),control=raw.slice(),peaks=raw.slice();
  const hp=1-exp(-2*Math.PI*c.filter/sr);
  let u=0,v=0;
  for(let j=0;j<count;j++){
    const start=j*block,end=min(n,start+block);
    let dry=0,weighted=0,hi=0;
    for(let i=start;i<end;i++){
      const a=L[i],b=R[i];u+=hp*(a-u);v+=hp*(b-v);
      dry+=a*a+b*b;
      weighted+=(a-u)**2+(b-v)**2;
      hi=max(hi,abs(a),abs(b));
    }
    raw[j]=dry/(2*(end-start));control[j]=weighted/(2*(end-start));peaks[j]=db(hi*hi);
  }
  const span=Math.round(.28/step);
  const body=reference(raw,span),th=reference(control,span)+c.threshold;
  const sense=1-exp(-step/.0048),attack=1-exp(-step/c.attack),release=1-exp(-step/c.release);
  let detector=0,comp=0,glueMax=0;
  for(let j=0;j<count;j++){
    detector+=sense*(control[j]-detector);
    const k=c.knee,x=db(detector)-th;
    const over=x<=-k*.5?0:x>=k*.5?x:(x+k*.5)**2/(2*k);
    const goal=min(c.range,over*(1-1/c.ratio));
    comp+=(comp<goal?attack:release)*(goal-comp);
    control[j]=comp;glueMax=max(glueMax,comp);
    peaks[j]=min(c.limit,max(0,peaks[j]-comp-body-c.crest));
  }
  // Slope-limited anticipation and exponential recovery. The safety ceiling
  // is handled by a subsequent true-peak measurement and a constant gain.
  let prev=0,peakMax=0,maxDb=0,avg=0;
  const back=c.limit*step/c.lookahead,rel=exp(-step/c.recovery);
  for(let j=count-2;j>=0;j--)peaks[j]=max(peaks[j],peaks[j+1]-back);
  for(let j=0;j<count;j++){
    prev=max(peaks[j],prev*rel);peakMax=max(peakMax,prev);
    const reduction=prev+control[j];
    maxDb=max(maxDb,reduction);avg+=reduction;
    control[j]=10**(-reduction/20);
  }
  return {gain:control,stats:{referenceDb:body,thresholdDb:th,compressorDb:glueMax,peakControlDb:peakMax,
    maxReductionDb:maxDb,meanReductionDb:avg/count}};
}
function apply(mix,parts,raw){
  if(raw==null||raw===false)return;
  const opts=settings(raw),{gain,stats}=curve(mix,opts);
  if(stats.maxReductionDb>0){
    const vector=new Float64Array(mix[0].length);
    for(let i=0;i<vector.length;i++){
      const j=Math.floor(i/block),u=i%block/block;
      vector[i]=gain[j]+((gain[j+1]??gain[j])-gain[j])*u;
    }
    for(const bus of [mix,...Object.values(parts)])for(const ch of bus)
      for(let i=0;i<ch.length;i++)ch[i]*=vector[i];
  }
  return {settings:opts,...Object.fromEntries(Object.entries(stats).map(([k,v])=>[k,+v.toFixed(4)]))};
}
module.exports={apply,settings};

return module.exports})();
bundle[79]=(()=>{const module={exports:{}};
'use strict';
// 48 kHz program meter. The accompanying meter.md documents the conventions and checks.
const RATE=48000, HOP=4800, FLOOR=-120;
const db=x=>x>1e-12?10*Math.log10(x):FLOOR;
const amplitude=x=>10**(x/20);
const boundDb=x=>Math.max(FLOOR,Math.min(-FLOOR,x));
const isVector=x=>x instanceof Float64Array||x instanceof Float32Array||Array.isArray(x);

function channels(input){
  if(!isVector(input))throw new TypeError('Provide mono samples or one or two channel arrays');
  const bus=Array.isArray(input)&&input.length&&typeof input[0]!=='number'?input:[input];
  if(bus.length>2||!bus.every(isVector))throw new TypeError('Expected one or two float channels');
  if(!bus.every(row=>row.length===bus[0].length))throw new RangeError('Channel lengths differ');
  return bus;
}

// Annex 1, ITU-R BS.1770-5 tables 1 and 2. Square after the two K-weighting stages.
// A short cue gets one zero-padded window. Otherwise only complete blocks count.
function kPower(samples,steps){
  let x1=0,x2=0,y1=0,y2=0,z1=0,z2=0;
  for(let h=0,j=0;h<steps.length;h++){
    let sum=0;
    for(let i=0;i<HOP;i++,j++){
      const x=j<samples.length?samples[j]:0;
      const y=1.53512485958697*x-2.69169618940638*x1+1.19839281085285*x2
             +1.69065929318241*y1-.73248077421585*y2;
      const z=y-2*y1+y2+1.99004745483398*z1-.99007225036621*z2;
      x2=x1;x1=x;y2=y1;y1=y;z2=z1;z1=z;
      sum+=z*z;
    }
    steps[h]+=sum/HOP;
    if(Math.abs(y1)+Math.abs(y2)+Math.abs(z1)+Math.abs(z2)<1e-35)y1=y2=z1=z2=0;
  }
}

function gatedPowers(steps,width,relative){
  const absolute=10**((-70+.691)/10);
  const above=[];
  let sum=0;
  for(let j=width;j<=steps.length;j++){
    let p=0;
    for(let k=j-width;k<j;k++)p+=steps[k];
    p/=width;
    if(p>absolute){above.push(p);sum+=p;}
  }
  const cutoff=sum*relative/Math.max(1,above.length);
  return above.filter(p=>p>cutoff);
}
function loudness(bus){
  const steps=new Float64Array(Math.max(4,Math.floor(bus[0].length/HOP)));
  for(const channel of bus)kPower(channel,steps);
  const integrated=gatedPowers(steps,4,.1);
  const lufs=integrated.length?db(integrated.reduce((a,b)=>a+b,0)/integrated.length)-.691:FLOOR;
  const levels=gatedPowers(steps,30,.01).sort((a,b)=>a-b);
  const quantile=q=>db(levels[Math.round(q*(levels.length-1))]);
  const lra=levels.length>1?quantile(.95)-quantile(.10):0;
  return {lufs,lra,blocks:steps.length-3,keptBlocks:integrated.length,gated:!integrated.length};
}

// Four phases of a centered, Blackman-windowed sinc interpolator. Integer samples
// are already measured. The quarter and three-quarter phases are mirror images.
const HALF=24;
function kernel(offset){
  let sum=0;
  const h=Float64Array.from({length:2*HALF},(_,j)=>{
    const t=j-HALF+1-offset, angle=Math.PI*t/HALF;
    const tap=Math.sin(Math.PI*t)/(Math.PI*t)*(.42+.5*Math.cos(angle)+.08*Math.cos(2*angle));
    sum+=tap;
    return tap;
  });
  return h.map(c=>c/sum);
}
const quarter=kernel(.25), half=kernel(.5);
const even=quarter.map((v,j)=>(v+quarter[quarter.length-1-j])/2);
const odd=quarter.map((v,j)=>(v-quarter[quarter.length-1-j])/2);
function interPeak(x,peak,location){
  // Overlap chunks for bounded memory and no special cases at slice boundaries.
  const n=x.length,chunk=32768,buf=new Float64Array(chunk+2*HALF);
  for(let start=-HALF;start<n+HALF;start+=chunk){
    const end=Math.min(start+chunk,n+HALF), off=start-HALF+1;
    const lo=Math.max(0,off),hi=Math.min(n,end+HALF);
    buf.fill(0);
    for(let j=lo;j<hi;j++)buf[j-off]=x[j];
    for(let i=0;i<end-start;i++){
      let common=0,diff=0,mid=0;
      for(let k=0;k<HALF;k++){
        const a=buf[i+k], b=buf[i+2*HALF-1-k], sum=a+b;
        common+=even[k]*sum;
        diff+=odd[k]*(a-b);
        mid+=half[k]*sum;
      }
      // max(abs(common+diff),abs(common-diff))
      const q=Math.abs(common)+Math.abs(diff),m=Math.abs(mid),amp=Math.max(q,m);
      if(amp>peak){
        peak=amp;
        location.at=start+i+(m>=q?.5:common*diff>=0?.25:.75);
      }
    }
  }
  return peak;
}

// A sine window with 50% overlap conserves total squared energy. Packing the two
// real channels in one complex FFT works because conjugate bins are summed.
const N=4096, H=N/2;
const W=new Float64Array(N), C=new Float64Array(H), S=new Float64Array(H);
const rev=new Uint16Array(N), band=new Uint8Array(N);
const names=['sub','bass','body','presence','brilliance','air'];
for(let j=0;j<N;j++){
  rev[j]=(rev[j>>>1]>>>1)|((j&1)*H);
  W[j]=Math.sin(Math.PI*(j+.5)/N);
  const f=RATE*Math.min(j,N-j)/N;
  band[j]=f<80?0:f<250?1:f<2000?2:f<6000?3:f<12000?4:5;
  if(j<H){C[j]=Math.cos(2*Math.PI*j/N);S[j]=-Math.sin(2*Math.PI*j/N);}
}
function spectral(left,right){
  const n=left.length, total=Math.max(1,n)*N*(right?2:1);
  const re=new Float64Array(N),im=new Float64Array(N),energy=new Float64Array(names.length);
  for(let start=-H;start<n;start+=H){
    for(let j=0;j<N;j++){
      const i=start+j,k=rev[j];
      re[k]=i>=0&&i<n?left[i]*W[j]:0;
      im[k]=right&&i>=0&&i<n?right[i]*W[j]:0;
    }
    for(let stride=1;stride<N;stride*=2){
      const step=H/stride;
      for(let base=0;base<N;base+=stride*2){
        for(let a=base,t=0;a<base+stride;a++,t+=step){
          const b=a+stride;
          const u=C[t]*re[b]-S[t]*im[b],v=S[t]*re[b]+C[t]*im[b];
          re[b]=re[a]-u;im[b]=im[a]-v;
          re[a]+=u;im[a]+=v;
        }
      }
    }
    for(let j=0;j<N;j++)energy[band[j]]+=re[j]**2+im[j]**2;
  }
  return Object.fromEntries(names.map((name,j)=>[name,db(energy[j]/total)]));
}

function measure(input){
  const bus=channels(input),[left,right]=bus,n=left.length;
  let l=0,r=0,lr=0,mid=0,side=0,peak=0,peakFrame=0;
  for(let i=0;i<n;i++){
    const a=left[i], b=right?right[i]:a;
    if(!Number.isFinite(a)||!Number.isFinite(b))throw new RangeError('Non-finite audio at frame '+i);
    const height=Math.max(Math.abs(a),Math.abs(b));
    if(height>peak){peak=height;peakFrame=i}
    l+=a*a;r+=b*b;lr+=a*b;mid+=.25*(a+b)**2;side+=.25*(a-b)**2;
  }
  const raw=(l+r)/2, length=Math.max(1,n);
  if(!Number.isFinite(raw)||raw>1e270)throw new RangeError('Input too large to meter');
  const rmsDb=db(raw/length), peakDb=db(peak*peak);
  let tp=peak;const location={at:peakFrame};
  if(peak)for(const row of bus)tp=interPeak(row,tp,location);
  const corr=l&&r?Math.min(1,Math.max(-1,lr/(Math.sqrt(l)*Math.sqrt(r)))):0;
  const sideToMidDb=side===0?FLOOR:mid===0?120:boundDb(10*Math.log10(side/mid));
  return {channels:bus.length,seconds:n/RATE,short:n<4*HOP,silent:!peak,
    ...loudness(bus),peakDb,peakTime:peakFrame/RATE,truePeakDb:db(tp*tp),
    truePeakTime:Math.max(0,Math.min(n,location.at))/RATE,rmsDb,crestDb:peakDb-rmsDb,
    midDb:db(mid/length),sideDb:db(side/length),sideToMidDb,correlation:corr,
    monoLossDb:raw?Math.max(0,-db(mid/raw)):0,bandsDb:spectral(left,right)};
}

function match(stats,targetLufs=-16,ceilingDb=-1.5){
  if(!Array.isArray(stats)||![targetLufs,ceilingDb].every(Number.isFinite))
    throw new TypeError('Expected a stats array, finite target LUFS and peak ceiling');
  let lufs=targetLufs, count=0;
  const active=stats.map(s=>{
    if(!s||!Number.isFinite(s.lufs)||!Number.isFinite(s.truePeakDb))
      throw new TypeError('Each take needs finite lufs and truePeakDb');
    if(s.silent||s.gated||s.lufs<=FLOOR)return false;
    count++;
    lufs=Math.min(lufs,s.lufs+ceilingDb-s.truePeakDb);
    return true;
  });
  const gains=stats.map((s,i)=>amplitude(Math.min(active[i]?lufs-s.lufs:0,ceilingDb-s.truePeakDb)));
  return {lufs:count?lufs:FLOOR,gains};
}

module.exports={measure,match};

return module.exports})();
bundle[0]=(()=>{const module={exports:{}};
'use strict';
const {compile,seedFor}=bundle[1];
const I=bundle[2];
const Folds=bundle[4];
const Detail=bundle[70];
const Close=bundle[71];
const Flow=bundle[72];
const Aria=bundle[73];
const Grand=bundle[75];
const Felt=bundle[76];
const Bar=bundle[77];
const Band=bundle[5];
const Performer=bundle[6];
const Brushes=bundle[8];
const Upright=bundle[9];
const Duck=bundle[10];
const Guitar=bundle[13];
const Stage=bundle[17];
const Acoustics=bundle[18];
const Edits=bundle[47];
const Signal=bundle[52];
const Dynamics=bundle[78];
const Players=bundle[21];
const {strip,space}=bundle[11];
const {measure,match}=bundle[79];
const {SR,clip,sec,rise,stereo}=I;
const volume=d=>10**(d/20);
const dB=p=>10*Math.log10(Math.max(1e-12,p));
const round=x=>Math.round(1000*x)/1000;
function singLine(line){
  const {plan:p,settings:s}=line;
  const tone=s.tone??'studio',cues=I.performing(p);
  const tail=p.ts-p.notes[0].start;
  // Independent per-note controls. Small, smoothed changes also move the glottal
  // effort, so a swelling note changes color rather than only output level.
  let k=0,loud=1,effort=0,bend=0;
  const shape=s.shape||[],stress=s.stress||[];
  if(stress.length&&stress.length!==p.syll.length)throw Error('One stress value per syllable in '+s.words);
  if(shape.length&&shape.length!==p.notes.length)throw Error('One shape object per note in '+s.words);
  let j=0;
  for(const g of cues){
    while(k+1<p.notes.length&&g.t>=p.notes[k+1].start)k++;
    while(j+1<p.syll.length&&g.t>=p.syll[j+1].begin)j++;
    const n=p.notes[k],q=shape[k]||{},u=clip((g.t-n.start)/n.dur);
    const arch=Math.sin(Math.PI*u);
    const off=(stress[j]??0)+(q.db??0)+(q.swell??0)*arch;
    loud+=.041*(volume(off)-loud);effort+=.03*(off*.029-effort);
    bend+=.087*(((q.cents??0)+(q.entry??0)*(1-rise(u,0,.26))+(q.fall??0)*rise(u,.66,1))/100-bend);
    g.magnitude*=loud;g.turb*=Math.sqrt(loud);g.force=clip(g.force+effort);
    g.pitch+=bend;
    if(s.gesture)s.gesture(g,{index:k,u,wordIndex:j,seconds:g.t-p.notes[0].start,span:tail});
  }
  let signal;
  const authored=tone&&typeof tone==='object'&&typeof tone.sing==='function';
  if(tone==='studio'||tone==='close'||tone==='flow'||tone==='aria'||authored){
    const options={presence:.44,breath:.46,body:.57,ring:.35,variation:.44};
    for(const key of Object.keys(options))if(s[key]!=null)options[key]=s[key];
    const source=authored?tone:({studio:Detail,close:Close,flow:Flow,aria:Aria})[tone];
    signal=source.sing(p,cues,options,I);
    if(authored&&(!(signal instanceof Float64Array)||signal.length!==sec(p.duration)))
      throw Error('Custom voice must return one mono channel from I.samples(plan.duration)');
  }else if(tone==='light'||tone==='full')signal=Folds.sing(p,cues,tone==='light'?Folds.pure:Folds.clear);
  else throw Error('Use studio, flow, close, aria, light, full or a custom voice with sing()');
  return signal;
}
// Place a chord as a unit, avoid clipping an adjacent beat and leave explicit rolls alone.
function protect(events,cons){
  if(!cons.length)return {events,moved:0};
  const starts=[...new Set(events.map(x=>x.t))];
  const offsets=new Map();let moved=0;
  const safe=t=>!cons.some(c=>t>=c.start-.059&&t<c.end+.022);
  for(let i=0;i<starts.length;i++){
    const start=starts[i];
    if(safe(start))continue;
    const prev=starts[i-1]??-1, next=starts[i+1]??Infinity;
    for(let j=1;j<=45;j++){
      const candidates=[start+j*.004,start-j*.004];
      const win=candidates.find(t=>t>=0&&t>prev+(offsets.get(prev)||0)+.035&&t<next-.035&&safe(t));
      if(win!=null){offsets.set(start,win-start);break}
    }
  }
  const out=events.map(e=>{
    if(!offsets.has(e.t))return e;
    moved++;
    const delta=offsets.get(e.t),len=Math.max(e.len*.35,e.len-delta);
    return {...e,t:e.t+delta,len,dur:len};
  });
  return {events:out,moved};
}
function dry(track,plan,input){
  const {duration,seed}=plan,{tr,kind,id}=track;
  const {events,moved}=track.performed;
  let bus;
  if(kind==='signal')bus=Signal.run(track,plan,input,I,seedFor(seed,id));
  else if(kind==='phrase'||Object.hasOwn(Players,kind)){
    // Let authored instruments sustain oscillator, finger or breath state.
    // Give them the complete written part, including the next gesture for
    // anticipation. An excerpt may finish before the last written event.
    const player=kind==='phrase'?tr.instrument:Players[kind];
    bus=player.play(events.map(e=>({...e})),I,{duration,seed:seedFor(seed,id),
      params:tr.params??{},time:plan.time,beatAt:plan.beatAt});
    if(!Array.isArray(bus)||bus.length!==2||bus[0]===bus[1]||
        bus.some(row=>!(row instanceof Float64Array)||row.length!==sec(duration)))
      throw Error(id+' phrase instrument must return two independent channels from I.stereo(duration)');
  }else if(kind==='grand')bus=Grand.play(events,I,{duration,seed:seedFor(seed,id)});
  else if(kind===Performer.name)bus=Performer.play(events,I,{duration,seed:seedFor(seed,id),params:tr.params});
  else if(kind===Upright.name)bus=Upright.play(events,I,{duration,seed:seedFor(seed,id),params:tr.params});
  else if(kind===Guitar.name)bus=Guitar.play(events,I,{duration,seed:seedFor(seed,id),params:tr.params});
  else{
    bus=stereo(duration);
    for(const e of events){
      if(e.t>=duration)continue;
      let mono;
      if(kind==='custom')mono=tr.instrument(e,I);
      else if(kind==='felt')mono=Felt.note(e.pitch,e.dur,e.velocity,e.seed);
      else if(kind==='wood'||kind==='bell'){
        mono=Bar.render({body:kind,midi:e.pitch,strike:e.strike??(.15+1.24*e.velocity),damping:clip(e.damping??e.dur,.12,5)});
        for(let i=0;i<mono.length;i++)mono[i]*=e.velocity*.44;
      }else if(Brushes.names.includes(kind))mono=Brushes.play(kind,e,I);
      else mono=Band.play(kind,e,I);
      if(!(mono instanceof Float64Array))throw Error(id+' must return a mono Float64Array');
      if(e.pan!=null&&Math.abs(e.pan)>1)throw Error('Per-note pan out of range');
      I.pan(bus,mono,e.t,1,e.pan??0);
    }
    for(const line of track.lines){
      if(line.start>=duration)continue;
      const mono=singLine(line);
      I.pan(bus,mono,line.offset,volume(line.settings.gain??0),0);
    }
  }
  if(tr.edits!=null)Edits.splice(bus,tr.edits,plan.time,I);
  return bus;
}
function mixTrack(track,bus){
  const {tr,kind}=track;
  const preset=tr.preset??(kind==='voice'?'vocal':kind==='grand'?'piano':'dry');
  strip(bus,{preset,...tr.fx});
  const {autom,pan,gain}=track;
  let k=0,db=autom[0]?.[1]??0;
  const L=volume(gain)*Math.sqrt(1-pan),R=volume(gain)*Math.sqrt(1+pan);
  for(let i=0;i<bus[0].length;i++){
    if(autom.length>1){
      const t=i/SR;
      while(k+1<autom.length&&t>=autom[k+1][0])k++;
      const a=autom[k],b=autom[k+1];
      db=b?a[1]+(b[1]-a[1])*rise(t,a[0],b[0]):a[1];
    }
    const g=db===0?1:volume(db);
    bus[0][i]*=L*g;bus[1][i]*=R*g;
  }
  return bus;
}
// Keep the original clock, performance, note seeds and room history. Cut the
// completed signal, then master the excerpt independently of the whole song.
function passage(p,range){
  if(!range)return null;
  if(range.section!=null){
    if(range['from-beat']!=null||range['to-beat']!=null)throw Error('Choose a section or a beat range');
    const matches=p.sections.filter(s=>s.name.toLowerCase()===range.section.toLowerCase());
    if(matches.length!==1)throw Error('Choose a unique section name. Available sections: '+p.sections.map(s=>s.name).join(', '));
    const i=p.sections.indexOf(matches[0]);
    range={...range,'from-beat':matches[0].at,'to-beat':p.sections[i+1]?.at};
  }
  const from=range['from-beat']??0,to=range['to-beat']??p.beats,
    pre=range.preroll??.35,post=range.postroll??.75;
  if(![from,to,pre,post].every(Number.isFinite)||from<0||from>=to||to>p.beats+1e-6||pre<0||post<0)
    throw Error('Choose a beat range within 0…'+p.beats+' and nonnegative pre/postroll in seconds');
  const start=range['from-beat']==null?0:Math.max(0,p.time(from)-pre);
  const stop=range['to-beat']==null?p.duration:Math.min(p.duration,p.time(to)+post);
  const first=sec(start),last=sec(stop);
  if(last<=first)throw Error('Excerpt has no samples');
  return {section:range.section,fromBeat:from,toBeat:to,preroll:pre,postroll:post,start:first/SR,stop:last/SR,
    first,last,originalSeconds:p.duration};
}
function power(bus,start=0,end=bus[0].length/SR){
  let sum=0;
  const i0=Math.max(0,sec(start)),i1=Math.min(bus[0].length,sec(end));
  for(const row of bus)for(let i=i0;i<i1;i++)sum+=row[i]*row[i];
  return sum/Math.max(1,(i1-i0)*bus.length);
}
function lyricConflicts(voices,{includeWordless=false}={}){
  const words=voices.flatMap(v=>v.syll.map(s=>({...s,id:v.track}))).sort((a,b)=>a.begin-b.begin);
  const hits=[];
  for(let i=0;i<words.length;i++){
    const a=words[i];
    for(let j=i+1;j<words.length&&words[j].begin<a.end-.015;j++){
      const b=words[j];
      if(!includeWordless&&['ah','oo','ee','hmm'].some(x=>a.word===x||b.word===x))continue;
      if(a.word!==b.word)hits.push({at:round(b.begin),seconds:round(Math.min(a.end,b.end)-b.begin),words:[a.word,b.word],tracks:[a.id,b.id]});
    }
  }
  return hits;
}
// Relative levels are diagnostics. Spectral balance, masking and attention
// do not reduce to energy. Keep timestamps so an agent can listen to each claim.
function render(score,options={}){
  const plan=compile(score),{sections,consonants,voices}=plan;
  const excerpt=passage(plan,options.excerpt);
  const start=excerpt?.start??0,stop=excerpt?.stop??plan.duration,duration=stop-start;
  if(excerpt&&!plan.signals){
    plan.duration=Math.min(plan.duration,stop+.6+(score.fade??.08));
    for(const tr of plan.tracks)if(tr.kind==='grand')tr.events=tr.events.filter(e=>e.t<plan.duration);
  }
  const chosen=id=>(!options.solo||options.solo.includes(id))&&!(options.mute||[]).includes(id);
  // Resolve all performance onsets before mixing so the order of tracks
  // is irrelevant. A silent key still drives the same envelope in a solo.
  for(const tr of plan.tracks)tr.performed=protect(tr.events,tr.tr.protect?consonants:[]);
  // Materialise a source once when multiple tracks read it. Every consumer
  // owns its copy, so mixing, muting and declaration order cannot change it.
  const cache=new Map();
  function source(track){
    const {id}=track;
    if(cache.has(id))return cache.get(id).map(row=>row.slice());
    const bus=dry(track,plan,name=>source(plan.signals.byId.get(name)));
    options.observe?.('dry',id,bus);
    if(plan.signals?.used.has(id))cache.set(id,bus.map(row=>row.slice()));
    return bus;
  }
  for(const name of [...(options.solo||[]),...(options.mute||[])])if(!Object.hasOwn(score.tracks,name))throw Error('Unknown track '+name);
  const mix=stereo(duration),send=stereo(plan.duration),parts={},tracks=[],impacts=[],ducking=[];
  const early=plan.stage?stereo(plan.duration):null;
  const spans=sections.map((s,j)=>{
    const a=j?s.t:0,b=sections[j+1]?.t??stop;
    return {...s,t:Math.max(start,a),end:Math.min(stop,b),partial:a<start||b>stop||undefined,level:{}};
  }).filter(s=>s.end>s.t);
  const windows=consonants.filter(e=>chosen(e.track)&&e.end>start&&e.start<stop)
    .map(x=>({...x,start:Math.max(start,x.start),end:Math.min(stop,x.end),lead:0,others:0}));
  let wet=false;
  const fade=clip(score.fade??.08,0,plan.duration);
  const first=excerpt?.first??0,last=excerpt?.last??mix[0].length;
  const stopEarly=excerpt&&last<sec(excerpt.originalSeconds);
  function distribute(id,bus,roomGain=0){
    for(const s of spans)s.level[id]=power(bus,s.t,s.end);
    for(const w of windows)w[w.track===id?'lead':'others']+=power(bus,w.start,w.end);
    for(let c=0;c<2;c++){
      const x=bus[c];
      for(let j=0;j<x.length;j++){
        const v=x[j];
        if(!Number.isFinite(v))throw Error(id+' generated a nonfinite sample at '+j);
        if(roomGain)send[c][j]+=roomGain*v;
        if(j>=x.length-fade*SR)x[j]*=rise(x.length-1-j,0,Math.max(1,fade*SR));
        if(j<first||j>=last)continue;
        if(first&&j<first+480)x[j]*=rise(j-first,0,480);
        if(stopEarly&&j>=last-1440)x[j]*=rise(last-1-j,0,1440);
        mix[c][j-first]+=x[j];
      }
    }
    if(options.observe)options.observe('stem',id,excerpt?bus.map(a=>a.subarray(first,last)):bus);
    if(options.stems)parts[id]=excerpt?bus.map(a=>a.slice(first,last)):bus;
  }
  for(const track of plan.tracks){
    if(!chosen(track.id))continue;
    const {id,kind}=track;
    if(id==='roomFX')throw Error('Track name roomFX is reserved for the room return');
    options.progress?.(track.id,tracks.length,plan.tracks.length);
    const feed=Signal.insert(track,source(track),plan,name=>source(plan.signals.byId.get(name)),I,seedFor(plan.seed,id,'insert'));
    const bus=mixTrack(track,feed),{events,moved}=track.performed;
    const reduction=Duck.apply(bus,plan,track.duck,track.id);
    if(reduction)ducking.push(reduction);
    const room=track.send==null?0:volume(track.send);
    if(track.seat)Stage.place(bus,early,send,track.seat,room);
    wet||=room>0;
    if(kind!=='voice'&&!track.speech)for(const n of events)for(const w of windows)if(w.start<=n.t&&n.t<w.end){
      impacts.push({t:round(n.t-start),instrument:id,singer:w.track,word:w.word,phone:w.key,pitch:n.pitch});
    }
    const count=excerpt?events.filter(e=>e.t>=start&&e.t<stop).length+track.lines.filter(l=>l.stop>start&&l.start<stop).length:events.length+track.lines.length;
    tracks.push({id,kind,events:count,moved,levelDb:round(dB(power(bus,start,stop)))});
    if(kind==='signal')Object.assign(tracks.at(-1),{from:track.tr.from??[],marks:track.tr.marks??[]});
    if(track.tr.process)tracks.at(-1).sidechain=track.tr.sidechain??[];
    if(track.tr.edits?.length)tracks.at(-1).edits=track.tr.edits.length;
    if(track.seat)tracks.at(-1).seat=track.seat.point;
    distribute(id,bus,track.seat?0:room);
  }
  if(!tracks.length)throw Error('No tracks selected');
  if(wet){
    const acoustic=plan.stage?{room:1.95,predelay:.022,damping:.33,early:0}:{};
    const tail=plan.stage?.capture?Acoustics.tail(send,plan.stage.capture,score.room??{},plan.seed)
      :space(send,{seed:plan.seed,...acoustic,...score.room});
    if(early)for(const c of [0,1])for(let i=0;i<tail[c].length;i++)tail[c][i]+=early[c][i];
    const reduction=Duck.apply(tail,plan,plan.roomDuck,'roomFX');
    if(reduction)ducking.push(reduction);
    distribute('roomFX',tail);
  }
  const active=voices.filter(v=>chosen(v.track)).map(v=>!excerpt?v:{...v,syll:v.syll.filter(w=>w.end>start&&w.begin<stop)
    .map(w=>({...w,begin:Math.max(0,w.begin-start),end:Math.min(w.end,stop)-start}))});
  const competing=lyricConflicts(active);
  const sustained=lyricConflicts(active,{includeWordless:true}).length-competing.length;
  const dynamics=Dynamics.apply(mix,parts,score.dynamics);
  options.observe?.('mix',null,mix);
  const raw=measure(mix);
  if(raw.silent||raw.gated)throw Error('Silent take. Check events, levels and selected tracks.');
  const ceiling=score.ceiling??-1.5,target=score.target??-16;
  if(!(ceiling<=-.1&&ceiling>=-24))throw Error('Use a peak ceiling of −24 through −0.1 dB');
  if(!(target>=-65&&target<=0))throw Error('Target must be −65 to 0 LUFS');
  const {gains:[gain]}=match([raw],target,ceiling);
  for(const b of [mix,...Object.values(parts)])for(const a of b)for(let i=0;i<a.length;i++)a[i]*=gain;
  options.observe?.('master',null,mix);
  const metrics=measure(mix);
  if(metrics.silent||metrics.gated||metrics.peakDb< -120)throw Error('Silent output after mastering');
  const warnings=[];
  if(metrics.monoLossDb>3)warnings.push('Inspect mono fold-down, loss over 3 dB');
  if(competing.length)warnings.push('Listen for overlapping different words');
  if(impacts.length)warnings.push('Listen at scheduled attacks during consonants');
  if(plan.tracks.some(t=>t.tr.edits?.length&&(t.kind==='voice'||t.speech)))warnings.push('Lyric timing reflects the performance before audio edits');
  if(metrics.lufs<target-1)warnings.push('Peak headroom limited the requested loudness');
  for(const s of spans){
    s.t-=start;s.end-=start;
    const entries=Object.entries(s.level);
    const focus=s.focus?[].concat(s.focus).filter(chosen):[];
    if(focus.length){
      const other=entries.reduce((a,[id,r])=>a+(focus.includes(id)?0:r),0);
      const lead=focus.reduce((sum,id)=>sum+(s.level[id]??0),0);
      s.focusMarginDb=round(dB(lead)-dB(other));
      if(!lead&&!s.partial)warnings.push('Missing focus '+s.focus+' in '+s.name);
    }
    s.levelDb=Object.fromEntries(entries.map(([k,p])=>[k,round(dB(p))]));delete s.level;
  }
  const margins=windows.map(w=>({track:w.track,t:round(w.start-start),word:w.word,phone:w.key,marginDb:round(dB(w.lead)-dB(w.others))}));
  const report={title:score.title??'Untitled',brief:score.brief??'',variant:options.variant??'main',duration,beats:plan.beats,
    seed:plan.seed,tempo:plan.tempo,sections:spans,tracks,metrics,target,ceiling,masterGain:gain,excerpt:excerpt??undefined,
    diagnostics:{competing,wordlessOverlaps:sustained,impacts,consonants:margins},warnings};
  if(ducking.length)report.diagnostics.ducking=ducking;
  if(dynamics)report.dynamics=dynamics;
  return {mix,parts,report};
}
module.exports={render,power,singLine,lyricConflicts,protect};

return module.exports})();
const {render}=bundle[0],{helpers}=bundle[1];
// Node entry point
module.exports = {render, helpers};
