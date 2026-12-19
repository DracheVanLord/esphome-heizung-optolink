import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const src=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const slice=(from,to)=>src.slice(src.indexOf(from),src.indexOf(to,src.indexOf(from)));
const ctx={AbortController,console,Intl,Date,Map,Math};
vm.createContext(ctx);
vm.runInContext(slice('function mergeCounter(','async function daySummary(')+slice('// Analysis engine.','function resetAnalysis()'),ctx);
const calc=ctx.heatingAnalysis;
const keys=['0x0842','0x080C','GPIO27','room_temperature'];
const at=(t,v)=>[0,t,1,t,t,v,v,v,v,v,0,0,0,0,1];
const bucket=(id,n,first,last,v,gap=30)=>[id,0,n,first,last,v,v,v,v,v,0,0,0,gap,0];
const check=(rows,totals={})=>calc(0,3600,[{keys,rows}],totals);
const full=[bucket(0,120,0,3570,0),at(30,1),at(180,0),at(600,1),at(960,0)];
const a=check(full);
assert.equal(a.avgOn,255);
assert.equal(a.avgOff,420);
assert.equal(a.changes,2);
assert.equal(a.stats[0].count,120);
assert.equal(a.stats[0].coverage,1);
assert.equal(a.stats[1].coverage,0);
assert.equal(a.stats[1].mean,null);
assert.equal(a.avgOn,check(full.reverse()).avgOn);
const gap=check([at(0,0),at(30,1),at(360,1),at(390,0),at(420,1)]);
assert.equal(gap.avgOn,null);
assert.equal(gap.avgOff,30);
assert.equal(gap.phases.length,1);
assert.equal(check([at(0,1),at(30,0)]).avgOn,null);
const temps=calc(0,7200,[{keys,rows:[bucket(1,30,0,3480,50),bucket(2,60,0,3540,40),bucket(1,10,3600,4680,30)]}],{});
assert.equal(temps.spread,10);
assert.equal(temps.stats[4].mean,45);
assert.equal(temps.stats[4].largest,2519);
assert.equal(check([]).spread,null);
for(const problem of [{incomplete:true},{resets:1},{flags:2}])assert.equal(check([],{'0x088A':{value:3,...problem}}).starts,null);
assert.equal(check([],{'0x088A':{value:0}}).starts,0);
if(process.argv[2]){
 const ref=JSON.parse(readFileSync(process.argv[2])),samples=JSON.parse(readFileSync(process.argv[3]));
 const {day,summary,keys,bins}=ref;
 const b=calc(day,day+86400,[{keys,rows:bins}],ctx.combineCounterSummaries([summary],day,day+86399));
 const complete=[];
 let start=null;
 for(let i=1;i<samples.length;i++){
   const [t,v]=samples[i],[prev,last]=samples[i-1];
   if(t-prev>120){start=null;continue;}
   if(v!==last){if(start!==null)complete.push([last,start,t]);start=t;}
 }
 assert.equal(b.stats[0].count,samples.length);
 assert.deepEqual(Array.from(b.phases,p=>[p.on,p.from,p.to]),complete);
 console.log('SD reference',b.changes,b.starts,b.avgOn,b.avgOff,b.oil,b.stats.map(x=>x.count));
}
console.log('Analysis: complete cycles, missing boundaries, gaps, resets, weighted means and coverage passed');

const nodes=new Map();
const el=id=>{
 if(!nodes.has(id))nodes.set(id,{children:[],append(child){this.children.push(child);}});
 return nodes.get(id);
};
Object.assign(ctx,{el,document:{createElement:()=>({})},stamp:String,fullStamp:String,
  selectionToken:()=>'day',chartWindow:()=>({start:0,end:3599}),periodSelect:{value:'custom'},archiveDate:{value:''},
  archiveDaysList:async()=>[0],readyDay:async()=>({keys,bytes:15,bootHash:0}),
  rangeTotals:{start:0,end:3599,token:'day',values:{'0x088A':{value:2}}},totalsError:'',
  readView:async url=>{assert.match(url,/coarse=0/);return {status:200,data:full};}
});
vm.runInContext('let analysisRequest=null;'+slice('function resetAnalysis(){','window.dashboardReady=true;'),ctx);
await ctx.runAnalysis();
assert.equal(el('analyse-result').hidden,false);
assert.match(el('analyse-cycles').textContent,/2 beobachtete/);
assert.match(el('analyse-cards').innerHTML,/Laufzeit je Start/);
assert.equal(el('analyse-list').children.length,3);
assert.match(el('analyse-quality').innerHTML,/100 %/);
ctx.readView=async()=>{throw Error('offline');};
await ctx.runAnalysis();
assert.equal(el('analyse-result').hidden,true);
assert.match(el('analyse-note').textContent,/offline/);
let release;
ctx.readView=()=>new Promise(r=>release=r);
const loading=ctx.runAnalysis();await new Promise(setImmediate);ctx.resetAnalysis();
release({status:200,data:full});await loading;
assert.equal(el('analyse-result').hidden,true);
assert.equal(el('analyse-run').textContent,'Zeitraum analysieren');
console.log('Analysis rendering, failed reads and cancellation passed');
