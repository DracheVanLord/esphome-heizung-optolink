import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const source=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8').split('<script>')[1].split('</script>')[0];
const slice=(a,b)=>source.slice(source.indexOf(a),source.indexOf(b));
const calendar=vm.runInNewContext(slice('function berlinWall(','try{if(preferences.custom)')+
  slice('function berlinDayWindow(','function isStateKey(')+'({berlinDayWindow});',{daySeconds:86400});
const winter=calendar.berlinDayWindow('2026-12-02');
assert.equal(winter.start,Date.parse('2026-12-01T23:00:00Z')/1000);
assert.equal(winter.end,Date.parse('2026-12-02T23:00:00Z')/1000-1);
for(const [date,hours] of [['2026-03-29',23],['2026-10-25',25],['2026-07-12',24]]){
  const window=calendar.berlinDayWindow(date);assert.equal(window.end-window.start+1,hours*3600);
}
const counters=vm.runInNewContext(slice('function mergeCounter(','async function daySummary(')+'({mergeCounter,combineCounterSummaries});');
const cards={},dailyContext={
  el:id=>cards[id]??={classList:{toggle(){}}},setValue:(node,value)=>node.value=value,stamp:String,
  archiveDate:{value:''},totalsLoading:false,totalsError:'',selectionToken:()=>1,
  rangeTotals:{token:1,start:0,end:7*86400,values:{'0x088A':{value:77},'0x08A7':{value:28},'0x7574':{value:17.5}}}
};
const render=vm.runInNewContext(slice('function dailyCounter(','function displayResolution(')+'renderPeriodTotals;',dailyContext);
render();
assert.equal(cards['period-starts'].value,77);
assert.match(cards['period-starts-daily'].textContent,/Ø 11\sStarts pro Tag/);
assert.match(cards['period-hours-daily'].textContent,/Ø 4\sh pro Tag/);
assert.match(cards['period-oil-daily'].textContent,/Ø 2,5\sl pro Tag/);
const mean=cards['period-starts-daily'],range=dailyContext.rangeTotals;
range.end=86400;render();assert(mean.hidden);
range.end=25*3600;dailyContext.archiveDate.value='2026-10-25';render();assert(mean.hidden);
dailyContext.archiveDate.value='';range.end=36*3600;render();assert.match(mean.textContent,/51,33/);
range.end=7*86400;
const point=range.values['0x088A'];
Object.assign(point,{first:3600,last:3600+2*86400,incomplete:true});render();
assert.match(mean.textContent,/38,5.*Teilzeitraum/);
point.last=7200;render();assert(mean.hidden);
Object.assign(point,{incomplete:false,value:0});render();assert.match(mean.textContent,/Ø 0/);
point.resets=1;render();assert(mean.hidden);
point.resets=0;point.flags=2;render();assert(mean.hidden);
point.flags=0;range.token=2;render();assert(mean.hidden);
console.log('Daily counter cards, partial coverage, DST, zero, resets and selection changes passed');
let totals=counters.combineCounterSummaries([
  [['0x088A',[99,101],[2,120,105,180,109,4,0,0]],['0x7574',[99,0],[2,120,0,180,2,2,0,0]]]
],100,200);
assert.equal(totals['0x088A'].value,8);assert.equal(totals['0x7574'].value,2);
totals=counters.combineCounterSummaries([
  [['0x088A',[0,0],[2,100,100,200,110,10,0,0]]],
  [['0x088A',[0,0],[2,300,2,400,5,3,0,0]]]
],100,400);
assert.equal(totals['0x088A'].value,13);assert.equal(totals['0x088A'].resets,1);
const runtime=counters.mergeCounter({count:2,first:100,firstValue:100,last:3700,lastValue:101,value:1,resets:0,flags:0},
  {count:1,first:3760,firstValue:110,last:3760,lastValue:110,value:0,resets:0,flags:0},true);
assert.equal(runtime.value,1);assert.equal(runtime.flags&2,2);

const oilNodes=new Map();let shown;
const oilContext=vm.createContext({
  oilHistory:{value:4,last:1000,lastValue:100,first:100,resets:0,flags:0},liveRuntimeSample:{value:100.5,at:2800},
  liveBurnerRuntime:null,rate:2.5,fmt:String,fullStamp:String,
  el(id){if(!oilNodes.has(id))oilNodes.set(id,{});return oilNodes.get(id);},setValue(node,value){shown=value;}
});
vm.runInContext(slice('function showOil()','let rateEdited=')+'showOil();',oilContext);assert.equal(shown,11.25);
oilContext.hardwareRows=[];vm.runInContext('showOil();',oilContext);assert.equal(shown,11.25);
oilContext.rate=null;vm.runInContext('showOil();',oilContext);assert.equal(shown,null);

// A response that ignores cancellation must still never replace the newer selection.
let selected='old',window={start:1,end:99},oldSummaryResolve,curveResolve;
const oldSummary=new Promise(resolve=>oldSummaryResolve=resolve),curve=new Promise(resolve=>curveResolve=resolve);
const nodes=new Map();
const context=vm.createContext({
  archiveRequest:null,archiveTimer:null,archive:new Map(),archivedRoomRows:[],allTimeStart:0,daySeconds:86400,
  rangeTotals:null,totalsLoading:true,totalsError:'',oilStarted:true,lastWindow:'',AbortController,Math,Date,
  roomArchiveController:null,oilHistoryController:null,
  selectionToken:()=>selected,chartWindow:()=>window,archiveDaysList:async()=>[0],
  periodSummary:async()=>selected==='old'?oldSummary:{marker:'new'},
  loadViewDay:async()=>curve,draw(){},renderPeriodTotals(){},setTimeout(){return 1;},
  loadRoomArchive(){},
  el(id){if(!nodes.has(id))nodes.set(id,{});return nodes.get(id);}
});
vm.runInContext(slice('async function loadArchive(){','function scheduleArchive(){'),context);
const old=context.loadArchive();await new Promise(setImmediate);
selected='new';window={start:100,end:199};const latest=context.loadArchive();await new Promise(setImmediate);
assert.equal(context.rangeTotals.token,'new');assert.equal(context.rangeTotals.values.marker,'new');
assert.equal(context.archive.size,0,'totals are displayed before the curves finish');
curveResolve({marker:'new curves'});await latest;
oldSummaryResolve({marker:'old'});await old;
assert.equal(context.rangeTotals.token,'new');assert.equal(context.archive.get(0).marker,'new curves');
context.archiveRequest=null;context.rangeTotals=null;context.archive=new Map();
context.periodSummary=async()=>{throw Error('Counter request interrupted');};
context.loadViewDay=async()=>({marker:'historical heating'});
await context.loadArchive();
assert.equal(context.archive.get(0).marker,'historical heating');
assert.equal(context.totalsError,'Counter request interrupted');
let delay=0;
context.setTimeout=(_,ms)=>{delay=ms;return 1;};
context.periodSummary=async()=>({marker:'complete'});
context.loadViewDay=async()=>{throw new TypeError('Failed to fetch');};
await context.loadArchive();
assert.equal(context.totalsError,'');
assert.equal(context.rangeTotals.values.marker,'complete');
assert.equal(delay,5000);
context.archiveDaysList=async()=>{throw new TypeError('Failed to fetch');};
await context.loadArchive();
assert.equal(context.totalsError,'ESP nicht erreichbar');
assert.equal(context.rangeTotals.values.marker,'complete');
assert.equal(delay,5000);
context.archiveDaysList=async()=>[0];
context.loadViewDay=async()=>({marker:'online'});
await context.loadArchive();
assert.equal(context.totalsError,'');
assert.equal(delay,60000);
assert.equal(context.archive.get(0).marker,'online');

// Aborting a raw append cannot mutate the currently displayed Map in place.
const existing={series:new Map([['room_temperature',new Map([[10,1]])]]),hourly:false,lo:0,hi:1,rows:1,version:1,bootHash:1};
const archive=new Map([[0,existing]]),controller=new AbortController();let release;
const raw=new ArrayBuffer(12),view=new DataView(raw);view.setUint32(0,20,true);view.setFloat32(4,2,true);view.setUint16(8,0,true);
const rawContext={archive,daySeconds:86400,series:[],Map,DataView,Math,Error,
  readyDay:async()=>({rows:2,bytes:2,bootHash:1,keys:['room_temperature']}),neededRows:()=>[0,2],
  readView:()=>new Promise(resolve=>release=()=>resolve({data:raw,status:200,headers:{get:()=> '2'}}))};
const loadRaw=vm.runInNewContext(slice('async function loadViewDay(','async function loadOilHistory(')+'loadViewDay;',rawContext);
const loading=loadRaw(0,0,100,controller,()=>{});await new Promise(setImmediate);controller.abort();release();
await assert.rejects(loading);assert.equal(existing.series.get('room_temperature').size,1);
// Transient read failures are retried, a changed selection cancels immediately,
// and a real SD error is surfaced without turning it into an endless retry.
let reads=0;
const readContext={sdReadTail:Promise.resolve(),AbortController,DOMException,TypeError,Error,setTimeout,clearTimeout,
  deviceFetch:async()=>{if(++reads===1)throw new TypeError('Temporary network loss');return {ok:true,status:200,headers:{},json:async()=>[42]};}};
const readView=vm.runInNewContext(slice('function readView(','async function archiveDaysList(')+'readView;',readContext);
assert.deepEqual(await readView('/sample',new AbortController()).then(r=>r.data),[42]);assert.equal(reads,2);
readContext.deviceFetch=async()=>{reads++;return {ok:false,status:503,text:async()=> 'SD nicht bereit'};};
await assert.rejects(readView('/sample',new AbortController()),e=>e.status===503);assert.equal(reads,3);
const cancelled=new AbortController();let started;
readContext.deviceFetch=async(_url,{signal})=>new Promise((resolve,reject)=>{
  started=true;signal.addEventListener('abort',()=>reject(signal.reason),{once:true});
});
const pending=readView('/sample',cancelled);await new Promise(setImmediate);assert.ok(started);cancelled.abort();
await assert.rejects(pending,e=>e.name==='AbortError');

// Completed days reuse the same summary when the live window's end advances.
let summaryReads=0;const day=1796083200;
const summaryContext={Math,Map,summaryCache:new Map(),daySeconds:86400,
  readyDay:async()=>({bytes:100,bootHash:1,rows:30}),
  readView:async()=>{summaryReads++;return {status:200,data:['same closed day']};}};
const daySummary=vm.runInNewContext(slice('async function daySummary(','async function periodSummary(')+'daySummary;',summaryContext);
await daySummary(day,day-86400,day+2*86400,new AbortController());
await daySummary(day,day-86400,day+2*86400+60,new AbortController());
assert.equal(summaryReads,1);

let metaReads=0;const meta={bytes:100,bootHash:1,rows:30};
const metaContext={daySeconds:86400,Date:{now:()=> (day+3*86400)*1000},Map,metaCache:new Map([[day,meta]]),inventoryVersions:new Map([[day,{bytes:100,boot:1}]]),
  readView:async()=>{metaReads++;return {status:200,data:{...meta,bytes:101}};}};
const readyDay=vm.runInNewContext(slice('async function readyDay(','function mergeCounter(')+'readyDay;',metaContext);
assert.equal(await readyDay(day,new AbortController()),meta);assert.equal(metaReads,0);
metaContext.inventoryVersions.set(day,{bytes:101,boot:1});
assert.equal((await readyDay(day,new AbortController())).bytes,101);assert.equal(metaReads,1);
const currentDay=day+3*86400, selection=new AbortController();
const snapshot=await readyDay(currentDay,selection);
assert.equal(await readyDay(currentDay,selection),snapshot);
assert.equal(metaReads,2);
await readyDay(currentDay,new AbortController());
assert.equal(metaReads,3);
let attempts=0;
const transientMeta=vm.runInNewContext(slice('async function readyDay(','function mergeCounter(')+'readyDay;',{
  daySeconds:86400,Date,Map,metaCache:new Map(),inventoryVersions:new Map(),DOMException,
  setTimeout:fn=>queueMicrotask(fn),clearTimeout,
  readView:async()=>{
    if(++attempts<3)throw Object.assign(Error('Tagesdaten konnten noch nicht aufbereitet werden'),{status:503});
    return {status:200,data:meta};
  }
});
assert.equal(await transientMeta(day,new AbortController()),meta);
assert.equal(attempts,3);

const historical=new Map([[0,{hourly:true,series:new Map([['0x3906',new Map([
  ['hour',{t:120,v:0,from:60,count:20,min:0,max:1,raw:false,edges:[[60,0],[120,0]]}],
  ['edge',{t:90,v:1,from:90,count:1,min:1,max:1,raw:true,edges:[[90,1],[90,1]]}]
])]])}]]);
const historicContext={Map,archive:historical,archivedRoomRows:null,bootArchives:new Map(),daySeconds:86400,
  utcDay:t=>Math.floor(t/86400)*86400,isStateKey:()=>true};
const chartPoints=vm.runInNewContext(slice('function chartPoints(','async function archiveFetch(')+'chartPoints;',historicContext);
const observed=chartPoints({archiveKey:'0x3906',kind:'binary',getPoints:()=>[[100,1]]},0,3600);
assert.deepEqual(Array.from(observed,p=>p[0]),[60,90,120]);

// A failing optional room backup cannot cancel or remove the heating archive.
let roomAttempts=0;
const roomContext={roomArchiveBusy:false,roomArchiveAttempt:0,roomArchiveController:null,archivedRoomRows:null,Date,AbortController,
  readView:async()=>{roomAttempts++;throw Error('Room backup connection interrupted');},draw(){}};
const loadRoomArchive=vm.runInNewContext(slice('async function loadRoomArchive(','async function loadArchive(){')+'loadRoomArchive;',roomContext);
await loadRoomArchive();assert.equal(roomAttempts,1);assert.equal(roomContext.roomArchiveBusy,false);
await loadRoomArchive();assert.equal(roomAttempts,1,'failed optional reads are throttled');

const registered=[],catalogContext={series:registered,hardwareRows:[],
  addSeries(name,unit,kind,archiveKey,getPoints,selected,interval){registered.push({name,kind,archiveKey,getPoints,selected,interval});}};
const register=vm.runInNewContext(slice('function registerHardwareSeries(','function startLiveData()')+'registerHardwareSeries;',catalogContext);
register([{id:3,name:'Kesseltemperatur',unit:'°C',address:'0x0802',interval:60}]);
assert.equal(registered.length,1);register([]);assert.equal(registered.length,1);
catalogContext.hardwareRows=[[10,7,44]];register([{id:7,name:'Kesseltemperatur',unit:'°C',address:'0x0802',interval:60}]);
assert.equal(registered.length,1);assert.equal(registered[0].getPoints()[0][1],44);
console.log('Archive: Berlin/DST days, cumulative deltas, oil persistence, totals-first rendering, cancellation and bounded read retries passed.');
