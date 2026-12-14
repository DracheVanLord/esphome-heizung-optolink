import assert from 'node:assert/strict';
import vm from 'node:vm';
import {readFileSync} from 'node:fs';
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const slice=(a,b)=>html.slice(html.indexOf(a),html.indexOf(b,html.indexOf(a)));
const day=1796169600, body=new TextEncoder().encode('2026-12-02T00:00:00Z,optolink,0x0802,39.50,C\n2026-12-02T00:00:02Z,govee,room_temperature,20.00,C\n'.repeat(1600));
async function exportRead(url){
  assert.notEqual(url,'/api/system');
  if(url==='/api/hardware')return {fields:[]};
  if(url.includes('inventory'))return {version:'test',files:[['2026-12-02.csv',body.length],['2026-11-02.csv',33]],next:null};
  if(url.includes('room-backup'))return null;
  const q=new URL(url,'http://fixture').searchParams;
  assert.equal(q.get('date'),'2026-12-02');
  const i=+q.get('offset');
  return body.slice(i,i+Number(q.get('bytes'))).buffer;
}
const run=vm.runInNewContext(slice('const utcIso=','async function exportRead(')+slice('async function fileInventory(','const exportPeriod=')+'exportAnalysis;',
 {exportRead,requestPackedDay:async()=>{throw Error('cache miss');},daySeconds:86400,catalog:[],TextDecoder});
for(const csv of [false,true])for(const src of ['','govee','optolink']){
  let text='';
  const r=await run(day,day+86400,new AbortController().signal,x=>{text+=x;},()=>{},csv,src);
  const count=src?1600:3200;
  assert.equal(r.dated,count);
  if(!csv)assert.equal(JSON.parse(text).exporting_firmware,'test');
  assert.equal(csv?text.trim().split('\n').length-1:JSON.parse(text).measurement_files[0].rows.length,count);
  if(src==='optolink')assert(!text.includes('20.00,C'));
}
console.log('Archive export: JSON and CSV across blocks, UTC filter and sources OK');

// Exercise the real transport separately from the format fixtures above.
const delays=[];
let calls=0;
const makeRead=response=>vm.runInNewContext(
  slice('async function exportRead(','async function fileInventory(')+'exportRead;',
  {AbortController,deviceFetch:async()=>response(++calls),clearTimeout,
    setTimeout(fn,ms){if(ms<20000){delays.push(ms);queueMicrotask(fn);}}});
const url='/api/sd/document?name=codes-123.json';
const busy=()=>new Response('Download aktiv',{status:503,headers:{'Retry-After':'2'}});
const recovered=makeRead(i=>i<=4?busy():new Response('{"ok":true}'));
assert.equal((await recovered(url,new AbortController().signal)).ok,true);
assert.deepEqual(delays,[2000,2000,2000,4000]);
calls=0;
await assert.rejects(makeRead(busy)(url,new AbortController().signal),/codes-123.json .*HTTP 503 .*Download aktiv/);
assert.equal(calls,8);
calls=0;
const missing=makeRead(()=>new Response('Datei fehlt',{status:404}));
assert.equal(await missing(url,new AbortController().signal,'json',true),null);
await assert.rejects(missing(url,new AbortController().signal),/HTTP 404/);
assert.equal(calls,2);
const controller=new AbortController();
controller.abort();
await assert.rejects(missing(url,controller.signal),{name:'AbortError'});
assert.equal(calls,2);
console.log('Export transport: Retry-After, bounded busy retries, failure detail and abort OK');
calls=0;
const updates=[];
const interrupted=makeRead(i=>{
  if(i<6)throw new TypeError('Failed to fetch');
  return new Response(new Uint8Array([3,5,7]));
});
const part=await interrupted('/api/export?boot=27&offset=512&bytes=3',
  new AbortController().signal,'arrayBuffer',false,msg=>updates.push(msg));
assert.deepEqual([...new Uint8Array(part)],[3,5,7]);
assert.equal(updates.length,5);
assert.match(updates[0],/boot-27.csv .*Verbindung unterbrochen/);
calls=0;
const offline=makeRead(()=>{throw new TypeError('Failed to fetch');});
await assert.rejects(offline(url,new AbortController().signal,'json',false,()=>{}),/ESP im Netzwerk nicht erreichbar/);
assert.equal(calls,21);
console.log('Export recovery: interrupted download resumes and prolonged outage stops');
