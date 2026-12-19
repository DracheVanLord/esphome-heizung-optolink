// Read-only test of the dashboard's actual streaming exporter. Keep reference CSV private.
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const [host,date,path,format='json',source='']=process.argv.slice(2);
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const slice=(a,b)=>html.slice(html.indexOf(a),html.indexOf(b,html.indexOf(a)));
const expected=readFileSync(path,'utf8').trim().split('\n').filter(l=>l.startsWith(date+'T')&&(!source||l.split(',')[1]===source));
const start=Date.parse(date+'T00:00:00Z')/1000;
let bytes=0,calls=0;
const deviceFetch=async(url,options)=>{
  const response=await fetch('http://'+host+url,{...options,headers:{Connection:'close'}});
  bytes+=(await response.clone().arrayBuffer()).byteLength;
  ++calls;
  return response;
};
const run=vm.runInNewContext(slice('function unpackDay(','const exportDate =')+slice('function decodeRoomBackup','const daySeconds')+
  slice('const utcIso=','const exportPeriod=')+'exportAnalysis;',
  {deviceFetch,TextEncoder,daySeconds:86400,catalog:JSON.parse(html.match(/const catalog=(\[.*?\]);/)[1]),TextDecoder,AbortController,setTimeout,clearTimeout});
const chunks=[];
const clock=performance.now();
const result=await run(start,start+86400,new AbortController().signal,x=>chunks.push(x),()=>{},format==='csv',source);
const elapsed=performance.now()-clock;
const text=chunks.join('');
const rows=format==='csv'?text.split('\r\n').filter(l=>l.endsWith('"'+date+'.csv"')).map(l=>l.slice(1,-1).split('","')):
  JSON.parse(text).measurement_files.find(x=>x.file===date+'.csv').rows;
assert(rows.length>0&&rows.length===expected.length);
for(let i=0;i<rows.length;i++){
  const [stamp,src,key,value,unit]=expected[i].trimEnd().split(',');
  const r=rows[i];
  assert(r[0]===stamp&&r[1]===src&&r[2]===key&&+r[3]===+value&&r[4]===unit);
}
console.log({format,source,calls,bytes,elapsed,matched:rows.length,result});
