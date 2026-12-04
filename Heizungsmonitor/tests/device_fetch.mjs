import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const app=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8').split('<script>')[1].split('</script>')[0];
const start=app.indexOf('let deviceHttpTail='),end=app.indexOf('const el =');
let calls=[],finishBody;
const firstBody=new Promise(resolve=>finishBody=resolve);
const context={Promise,fetch:async(url)=>{
  calls.push(url);
  if(url==='/first')return {clone:()=>({arrayBuffer:()=>firstBody})};
  if(url==='/fail')throw TypeError('network failure');
  return new Response('complete');
}};
const request=vm.runInNewContext(app.slice(start,end)+'deviceFetch;',context);
const first=request('/first'),second=request('/second');await new Promise(setImmediate);
assert.deepEqual(calls,['/first'],'headers alone must not release the next connection');
finishBody(new ArrayBuffer(0));await first;const response=await second;
assert.deepEqual(calls,['/first','/second']);assert.equal(await response.text(),'complete');
await assert.rejects(request('/fail'),/network failure/);
assert.equal(await (await request('/after-failure')).text(),'complete');
const aborted=new AbortController();aborted.abort();
await assert.rejects(request('/cancelled',{signal:aborted.signal}),e=>e.name==='AbortError');
assert.ok(!calls.includes('/cancelled'));
assert.equal(await (await request('/after-cancel')).text(),'complete');
// Every app request uses the queue. The asset loader finishes before app start.
assert.equal((app.match(/\bfetch\(/g)||[]).length,1);
console.log('Device requests: serialized through response body, cancellation and recovery passed.');
