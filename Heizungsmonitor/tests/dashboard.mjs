import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';

const header = readFileSync(new URL('../src/dashboard.h', import.meta.url), 'utf8');
const script = header.split('<script>')[1].split('</script>')[0];
new vm.Script(script); // syntax-check the entire embedded page
const flow = script.slice(script.indexOf('async function runSdFormat('), script.indexOf('let sdDialogOpen'));
const run = vm.runInNewContext(flow + '\nrunSdFormat;');

async function scenario(answers, failure) {
  const requests = [], prompts = [];
  const request = async (action, token) => {
    requests.push([action, token]);
    if (action === failure) throw new Error('Expected request failure');
    if (action === 'prepare') return {token:'first', bytes:64e9, cardId:'1234', filesystem:'FAT32'};
    if (action === 'confirm') return {token:'second'};
    return {started:true};
  };
  let result, error;
  try { result = await run(request, message => { prompts.push(message); return answers.shift(); }); }
  catch (caught) { error = caught; }
  return {requests, prompts, result, error};
}
let test = await scenario([false]);
assert.equal(test.result, false);
assert.equal(test.prompts.length, 1);
assert.deepEqual(test.requests, [['prepare', undefined]]);
test = await scenario([true, false]);
assert.equal(test.result, false);
assert.equal(test.prompts.length, 2);
assert.deepEqual(test.requests, [['prepare', undefined], ['confirm', 'first']]);
test = await scenario([true, true]);
assert.equal(test.result, true);
assert.equal(test.prompts.length, 2);
assert.deepEqual(test.requests, [['prepare', undefined], ['confirm', 'first'], ['format', 'second']]);
assert.match(test.prompts[0], /1 von 2/);
assert.match(test.prompts[1], /2 von 2/);
assert.match(test.prompts[1], /FAT32/);
for (const failure of ['prepare', 'confirm', 'format']) {
  test = await scenario([true, true], failure);
  assert.ok(test.error);
  assert.equal(test.requests.at(-1)[0], failure);
  assert.equal(test.prompts.length, failure === 'prepare' ? 0 : failure === 'confirm' ? 1 : 2);
}
console.log('Dashboard syntax and both SD confirmations passed');

const history = vm.runInNewContext(
  script.slice(script.indexOf('function archiveLine('),script.indexOf('async function archiveFetch('))+
  script.slice(script.indexOf('const utcIso='),script.indexOf('async function exportRead('))+
  '({archiveLine,settingsTimeline,exportRange});');
const t=Date.UTC(2026,10,28)/1000;
const fixture=(suffix, saved, values)=>({name:'codes-'+suffix+'.json',saved,
  doc:{profile:'V200KW2_6',revision:262,addresses:[0x27a3,0x27a5],values}});
const timeline=history.settingsTimeline([
  fixture('old',t-40,[[2,t-50],[5,t-45]]),
  fixture('partial',t-10,[[null,null],[5,t-11]]),
  fixture('later',t+50,[[1,t+42],[5,t+44]]),
  fixture('unchanged',t+80,[[1,t+72],[null,null]])
],t,t+100);
assert.equal(timeline.last_observations_before_range.length,2);
assert.equal(timeline.observed_changes.length,1);
assert.equal(timeline.observed_changes[0].old_value,2);
assert.equal(timeline.observed_changes[0].new_value,1);
assert.equal(timeline.observed_changes[0].address,'0x27A3');
assert.equal(timeline.snapshots.length,2);
assert.deepEqual(Array.from(history.exportRange('custom',t,'2026-11-27','2026-11-28')),[t-86400,t+86400]);
const day={series:new Map(),hourly:false};
for(const [src,key,value] of [['optolink','0x0802','48.3'],['ds18b20','probe_gpio27','31.1'],['govee','room_humidity','0'],['calibration','probe_gpio27_offset','2']]){
  history.archiveLine(day,'2026-11-28T00:00:00Z,'+[src,key,value,'unit'].join(','));
}
assert.equal(day.series.get('0x0802').get(t),48.3);
assert.equal(day.series.get('GPIO27').get(t),31.1);
assert.equal(day.series.get('room_humidity').get(t),0);
assert.equal(day.series.size,3);
console.log('SD series, UTC boundaries and partial coding snapshots passed');

const status = vm.runInNewContext(script.slice(script.indexOf('function codeStatus('),script.indexOf('async function showCodes('))+'codeStatus;');
assert.match(status({state:'idle',values:[]}),/noch nicht gestartet/);
assert.match(status({state:'complete',device:0x2098,revision:2,profile:'V200KW2',values:[[4,123]]}),/V200KW2.*0002.*1 Werte/);
assert.match(status({state:'identity_timeout',values:[]}),/keine vollständige Antwort/);
// An oil counter sampled every 30 minutes must have one continuous staircase.
const drawCode=script.slice(script.indexOf('function draw() {'),script.indexOf('function nearestIndex('));
const view=vm.runInNewContext(script.slice(script.indexOf('function displayResolution('),script.indexOf('function draw() {'))+
  '({displayResolution,resolutionLabel,displayBucket,displayTrace});');
const nodes=new Map(), moves=[];
const ctx=new Proxy({strokeStyle:'',moveTo(){if(this.strokeStyle==='#oil')moves.push('start');},lineTo(){if(this.strokeStyle==='#oil')moves.push('line');},
  measureText(){return {width:12};}}, {get(obj,key){return key in obj?obj[key]:()=>{};}});
const oil={input:{checked:true},name:'Ölverbrauch',kind:'counter',unit:'l',color:'#oil',maxGap:5430,step:true};
vm.runInNewContext(drawCode+'draw();',{
  ...view,
  periodSelect:{value:'7200'},series:[oil],chartWindow:()=>({start:0,end:7200}),chartPoints:()=>[[1,100],[1801,101],[3601,102]],
  el(id){
    if(!nodes.has(id))nodes.set(id,{style:{},replaceChildren(){},append(){},clientWidth:800,clientHeight:300,getContext:()=>ctx});
    return nodes.get(id);
  },
  document:{createElement:()=>({style:{}})},window:{devicePixelRatio:1},Date,Math,
  stamp:String,fmt:String,hideInspection(){},inspectedTime:undefined
  ,renderPeriodTotals(){}
});
assert.deepEqual(moves,['start','line','line','line','line']);
console.log('Coding status and oil counter staircase passed');
const counter=vm.runInNewContext(script.slice(script.indexOf('function counterPeriod('),script.indexOf('function renderPeriodTotals('))+'counterPeriod;');
const daily=counter([[95,200],[120,202],[180,205],[260,210]],100,200,60);
assert.equal(daily.value,5);
assert.equal(daily.first,95);
assert.equal(daily.last,180);
assert.equal(daily.incomplete,false);
assert.equal(counter([[120,2]],100,200,60),null);
const reset=counter([[95,100],[120,102],[180,1],[190,3]],100,200,60);
assert.equal(reset.value,4);
assert.equal(reset.resets,1);
console.log('Period counter totals, missing edges and reset detection passed');
assert.deepEqual([900,3600,86400,604800,2592000,31536000].map(view.displayResolution),[60,60,300,1800,10800,86400]);
const oilView=view.displayTrace({...oil,archiveKey:'0x7574'},[[0,84215.0469],[1800,325.636],[3600,326.1]],300);
assert.equal(oilView.omitted,1);
assert.ok(oilView.points.every(p=>p[1]<400));
const temps={kind:'numeric',maxGap:180};
const minuteRows=Array.from({length:60},(_,i)=>[i*60,i]);
const dayView=view.displayTrace(temps,minuteRows,300);
assert.equal(dayView.points.length,12);
assert.equal(dayView.points[0][1],2);
assert.equal(dayView.points[0][2],5);
const gapped=view.displayTrace(temps,[[0,10],[60,12],[1200,30]],3600);
assert.equal(gapped.points.length,1);
assert.equal(gapped.points[0][4].hasGap,true);
const missingWindow=view.displayTrace(temps,[[0,10],[60,12],[7200,30]],300);
assert.notEqual(missingWindow.points[0][4].segment,missingWindow.points[1][4].segment);
const hoverNodes=new Map();
const element=()=>({style:{},children:[],textContent:'',offsetWidth:100,append(x){this.children.push(x);},replaceChildren(...x){this.children=x;}});
vm.runInNewContext(script.slice(script.indexOf('function nearestIndex('),script.indexOf('function inspectPointer('))+'inspect(600);',{
  chartState:{visible:[
    {...view.displayTrace(temps,[[600,21]],60),name:'Raum',color:'red',unit:'°C'},
    {...view.displayTrace(temps,[[0,5],[1200,6]],60),name:'Außen gedämpft',color:'blue',unit:'°C'}
  ],times:[600],x:()=>100,w:800},stamp:String,display:String,resolutionLabel:view.resolutionLabel,
  el(id){if(!hoverNodes.has(id))hoverNodes.set(id,element());return hoverNodes.get(id);},
  document:{createElement:element}
});
assert.equal(hoverNodes.get('chart-tip').children.length,3);
assert.match(hoverNodes.get('chart-tip').children[2].textContent,/Außen gedämpft/);
assert.match(hoverNodes.get('chart-tip').children[2].children[0].textContent,/Messung/);
const date=Date.UTC(2026,10,28)/1000;
const yearMean=view.displayTrace(temps,[[date+60,10,2,true],[date+3600,20,1,true]],86400);
assert.equal(yearMean.points.length,1);
assert.ok(Math.abs(yearMean.points[0][1]-40/3)<1e-10);
assert.equal(yearMean.points[0][2],3);
const dates=view.displayTrace(temps,[[date-5400,10],[date-1800,20]],86400);
assert.equal(dates.points.length,2); // 23:30 and 00:30 Berlin, same UTC date
assert.equal(view.displayBucket(Date.parse('2026-03-29T12:00:00Z')/1000,86400),Date.parse('2026-03-28T23:00:00Z')/1000);
console.log('Adaptive resolution, oil scale segment and nearest hover for all series passed');

const dateFns=vm.runInNewContext(script.slice(script.indexOf('function berlinWall('),script.indexOf('try{if(preferences.custom)'))+'({berlinWall,berlinEpoch,parseChartRange});');
assert.equal(dateFns.berlinEpoch('2026-11-28T12:00'),Date.parse('2026-11-28T11:00:00Z')/1000);
assert.equal(dateFns.berlinEpoch('2026-07-01T12:00'),Date.parse('2026-07-01T10:00:00Z')/1000);
assert.throws(()=>dateFns.berlinEpoch('2026-03-29T02:30'),/existiert nicht/);
assert.throws(()=>dateFns.berlinEpoch('2026-02-30T12:00'),/existiert nicht/);
assert.equal(dateFns.berlinEpoch('2026-10-25T02:30','later')-dateFns.berlinEpoch('2026-10-25T02:30'),3600);
assert.throws(()=>dateFns.parseChartRange('2026-11-28T12:00','2026-11-28T11:00'),/Ende/);
const spike=view.displayTrace(temps,[[0,20],[60,90],[120,20]],300);
assert.equal(spike.points[0][4].max,90);
assert.equal(spike.points[0][4].min,20);
assert.equal(spike.points[0][1],130/3);
const pulse=view.displayTrace({kind:'binary',maxGap:180},[[0,0],[30,1],[60,0]],3600);
assert.deepEqual(Array.from(pulse.points,p=>p[1]),[0,1,0]);
const hourlyFns=vm.runInNewContext(script.slice(script.indexOf('function isStateKey('),script.indexOf('async function archiveFetch('))+'({archiveLine,chartPoints});',{
  archivedRoomRows:null,archive:new Map(),bootArchives:new Map(),utcDay:x=>Math.floor(x/86400)*86400,daySeconds:86400
});
const older={series:new Map(),hourly:true};
for(const [at,v] of [[0,0],[30,1],[60,0]])hourlyFns.archiveLine(older,new Date((t+at)*1000).toISOString()+',optolink,0x0842,'+v+',Status');
assert.deepEqual(Array.from(Array.from(older.series.get('0x0842').values())[0].edges,p=>p[1]),[0,1,0]);
console.log('Berlin custom range, DST ambiguity, temperature spikes and short state transitions passed');

const docs=JSON.parse(readFileSync(new URL('../data/coding_docs.json',import.meta.url),'utf8'));
const catalog=vm.runInNewContext(script.slice(script.indexOf('const catalog='),script.indexOf('const serviceTime='))+'catalog;');
const coding=vm.runInNewContext(script.slice(script.indexOf('function codeInfo('),script.indexOf('function renderCodes('))+'({codeInfo,factoryValue,codingRows,codingCategory});',{catalog,codingDocs:docs});
const rows={profile:'V200KW2',values:catalog.map(()=>[1,123]),supported:catalog.map((_,i)=>i%2===0)};
assert.ok(coding.codingRows(rows).every(x=>x.i%2===0 && !x.row[1].startsWith('0x27')));
assert.equal(coding.factoryValue(catalog.find(r=>r[1]==='0x37C6')),75);
assert.equal(coding.factoryValue(catalog.find(r=>r[1]==='0x7790')),128);
assert.equal(coding.factoryValue(catalog.find(r=>r[1]==='0x7700')),null);
assert.equal(coding.factoryValue(catalog.find(r=>r[1]==='0x5713')),null);
assert.equal(coding.factoryValue(catalog.find(r=>r[1]==='0x27A7')),null);
assert.ok(coding.codingRows(rows,'Frostschutz').length>0);
assert.ok(coding.codingRows(rows,'','Zirkulation').every(x=>x.row[1].startsWith('0x67')));
assert.ok(coding.codingRows(rows,'','',true).every(x=>x.factory!==null && x.value!==Number(x.factory)));
for(const d of Object.values(docs.codes)){
 assert.ok(d.page>=94 && d.page<=111);assert.equal(d.write_enabled,false);
 assert.ok(d.meaning && d.title && d.evidence==='manual');
 if(d.range)assert.ok(d.range[0]<=d.range[1]);
}
console.log('Coding documentation, source pages, scoped defaults and search/filter passed');

const previewSource=script.slice(script.indexOf('async function previewControl('),script.indexOf('function renderControl('));
async function previewScenario(expert,answers,key='fixture-owner-key'){
 const nodes=new Map(),requests=[],prompts=[];
 const el=id=>{if(!nodes.has(id))nodes.set(id,{value:key,checked:true,textContent:''});return nodes.get(id);};
 const preview=vm.runInNewContext(previewSource+'previewControl;',{el,URLSearchParams,AbortSignal,authState:{authenticated:!!key},authHeaders:()=>({'X-CSRF-Token':'fixture-csrf'}),openAuth(){},confirm(text){prompts.push(text);return answers.shift();},deviceFetch:async(url,options)=>{requests.push({url,options});return {ok:true,json:async()=>({simulated:true,transmitted:false})};}});
 await preview({expert,key:expert?'circ_interval':'normal_m2',name:'Fixture',value:19,unit:'°C'},{value:'20',checkValidity:()=>true});
 return {nodes,requests,prompts};
}
let simulated=await previewScenario(false,[false]);assert.equal(simulated.requests.length,0);
simulated=await previewScenario(true,[true,false]);assert.equal(simulated.requests.length,0);assert.equal(simulated.prompts.length,2);
simulated=await previewScenario(true,[true,true]);assert.equal(simulated.requests.length,1);assert.equal(simulated.requests[0].url,'/api/control/preview');
assert.equal(simulated.requests[0].options.body.get('expert_confirmation'),'EXPERTE');
simulated=await previewScenario(false,[true],'');assert.equal(simulated.requests.length,0);
console.log('Normal/expert simulation confirmations and no real apply request passed');

const plans=vm.runInNewContext(script.slice(script.indexOf('function decodePlan('),script.indexOf('const clockPlan='))+'({decodePlan,encodePlan});');
assert.equal(plans.encodePlan([[330,480],[900,1290]]),'2b4078abffffffff');
assert.equal(plans.encodePlan([[0,1440]]),'00c0ffffffffffff');
assert.equal(plans.encodePlan([]),'ffffffffffffffff');
assert.equal(plans.decodePlan('ff00ffffffffffff'),null);
assert.equal(plans.decodePlan('c1c2ffffffffffff'),null);
assert.equal(JSON.stringify(plans.decodePlan(plans.encodePlan([[0,1440]]))),JSON.stringify([[0,1440]]));
assert.throws(()=>plans.encodePlan([[330,600],[590,700]]));
assert.throws(()=>plans.encodePlan([[331,600]]));
assert.throws(()=>plans.encodePlan([[1300,10]]));
assert.equal(plans.decodePlan(null),null);
console.log('Weekly plans: 10 minute codec, midnight, unknown, overlap and invalid minutes passed');
