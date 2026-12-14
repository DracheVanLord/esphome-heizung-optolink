import assert from 'node:assert/strict';
import vm from 'node:vm';
import {readFileSync} from 'node:fs';
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const slice=(a,b)=>html.slice(html.indexOf(a),html.indexOf(b,html.indexOf(a)));
const day=1796169600, body=new TextEncoder().encode('2026-12-02T00:00:00Z,optolink,0x0802,39.50,C\n2026-12-02T00:00:02Z,govee,room_temperature,20.00,C\n'.repeat(1600));
async function exportRead(url){
  if(url==='/api/system')return {sd:true};
  if(url==='/api/hardware')return {fields:[]};
  if(url.includes('inventory'))return {files:[['2026-12-02.csv',body.length],['2026-11-02.csv',33]],next:null};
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
  assert.equal(csv?text.trim().split('\n').length-1:JSON.parse(text).measurement_files[0].rows.length,count);
  if(src==='optolink')assert(!text.includes('20.00,C'));
}
console.log('Archive export: JSON and CSV across blocks, UTC filter and sources OK');
