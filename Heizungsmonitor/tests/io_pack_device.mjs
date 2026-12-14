// Read-only HTTP requests. A missing compressed copy will be built by the ESP.
import {readFileSync} from 'node:fs';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import vm from 'node:vm';
const [host,date,path,repeats='7']=process.argv.slice(2);
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const code=html.slice(html.indexOf('function unpackDay('),html.indexOf('const exportDate ='));
const sha=b=>createHash('sha256').update(b).digest('hex');
// '-' compares a prebuilt packet with an uncached original on the same host.
const original=path==='-'?await (async()=>{
  const r=await fetch('http://'+host+'/api/export?date='+date,{signal:AbortSignal.timeout(60000)});
  assert.equal(r.status,200);
  const bytes=Buffer.from(await r.arrayBuffer());
  assert.equal(bytes.length,Number(r.headers.get('Content-Length')));
  return bytes;
})():readFileSync(path),hash=sha(original);
let count,wire,receive,prep,started;
async function deviceFetch(url,opts){
  if(path==='-'||process.argv[6]==='--cached-only')url+='&cached=1';
  ++count;
  const r=await fetch('http://'+host+url,{...opts,headers:{Connection:'close'}});
  const data=await r.clone().arrayBuffer();
  if(r.status===200){receive=performance.now()-started;wire=data.byteLength;}
  else if(r.status!==202)console.log("response",r.status);
  return r;
}
const download=vm.runInNewContext(code+'requestPackedDay',{deviceFetch,TextEncoder,setTimeout});
const samples=[];
for(let i=0;i<=Number(repeats);i++){
  count=0;prep=false;
  started=performance.now();
  const data=await download(date,AbortSignal.timeout(90000),()=>{prep=true;});
  const ms=performance.now()-started;
  assert.equal(sha(data),hash);
  assert.deepEqual(Buffer.from(data),original);
  if(i&& !prep)samples.push(ms);
  console.log(JSON.stringify({i,ms,receive,decode:ms-receive,wire,count,prep,original:data.length}));
}
samples.sort((a,b)=>a-b);
assert.equal(samples.length,Number(repeats));
console.log('median',samples[Math.floor(samples.length/2)],'p95',samples[Math.ceil(.95*samples.length)-1]);
