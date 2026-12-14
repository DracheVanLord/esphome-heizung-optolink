// Read-only chart pipeline, no DOM or canvas. Host, UTC date, reference CSV and key.
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const [host,date,path,key]=process.argv.slice(2);
const day=Date.parse(date+'T00:00:00Z')/1000;
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const code=html.slice(html.indexOf('function readView('),html.indexOf('let oilHistoryController='));
const rows=readFileSync(path,'utf8').split('\n').map(l=>l.split(',')).filter(r=>r[2]===key).map(r=>[Date.parse(r[0])/1000,Math.fround(Number(r[3]))]);
for(const seconds of [3600,86400]){
  const end=day+86399,start=end+1-seconds;
  const samples=rows.filter(([t])=>t>=start&&t<=end);
  assert(samples.length);
  const times=[];
  for(let i=0;i<5;i++){
    let calls=0;
    async function deviceFetch(url,opts){
      ++calls;
      const r=await fetch('http://'+host+url,{...opts,headers:{Connection:'close'}});
      await r.clone().arrayBuffer();
      return r;
    }
    const archive=new Map();
    const load=vm.runInNewContext(code+'(async()=>{const c=new AbortController(),days=await archiveDaysList(c);await periodSummary(days,start,end,c);const staged=await loadViewDay(day,start,end,c);if(staged)archive.set(day,staged);})',
      {start,end,day,daySeconds:86400,utcDay:t=>Math.floor(t/86400)*86400,series:[{input:{checked:true},archiveKey:key}],deviceFetch,sdReadTail:Promise.resolve(),inventoryLoadedAt:0,inventoryDays:[],inventoryVersions:new Map(),metaCache:new Map(),summaryCache:new Map(),archive,AbortController,setTimeout,clearTimeout,DOMException});
    const t=performance.now();await load();const cold=performance.now()-t;
    const count=calls;
    const u=performance.now();await load();const warm=performance.now()-u;
    assert.equal(calls,count);
    const got=archive.get(day).series.get(key);
    for(const [stamp,v] of samples)assert.equal(got.get(stamp),v);
    times.push({cold,warm,calls});
  }
  console.log(seconds,samples.length,times);
}
