import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import vm from 'node:vm';
import assert from 'node:assert/strict';

const fixture=JSON.parse(execFileSync(process.env.PYTHON||'python',[fileURLToPath(new URL('./dashboard_assets.py',import.meta.url)),'--fixture'],{encoding:'utf8'}));
const app=Buffer.from(fixture.app,'base64');
const document=Buffer.from(fixture.document,'base64');
new vm.Script(app.toString('utf8'));
async function scenario(compressed,problem){
  const body=compressed?Buffer.from(fixture.packed,'base64'):document;
  const window={},nodes={'status':{append(node){this.button=node;}},'connection-badge':{}};
  const requests=[];let code,failed=false;
  const context={window,Uint8Array,TextDecoder,Response,Blob,AbortController,setTimeout,clearTimeout,
    DecompressionStream:compressed?DecompressionStream:undefined,
    location:{reload(){window.reloaded=true;}},
    document:{getElementById:id=>nodes[id],createElement:()=>({}),open(){},write(markup){code=markup;},close(){window.dashboardReady=true;}},
    fetch:async(url,options)=>{
      const request=new URL(url,'http://esp.test');
      assert.equal(request.pathname,'/assets/dashboard');assert.equal(request.searchParams.get('v'),fixture.version);
      assert.equal(request.searchParams.get('format'),compressed?'gzip':'raw');
      const part=Number(request.searchParams.get('part'));requests.push({part,cache:options.cache});
      if(problem==='network'&&!failed){failed=true;throw new TypeError('Connection interrupted');}
      if(problem==='missing')return new Response('',{status:404});
      const bytes=body.subarray(part*fixture.partBytes,(part+1)*fixture.partBytes);
      return new Response(problem==='truncated'?bytes.subarray(0,bytes.length-1):bytes);
    }};
  await vm.runInNewContext(fixture.loader,context);
  assert.equal(window.dashboardLoading,false);
  return {window,nodes,requests,code};
}
for(const compressed of [true,false]){
  const result=await scenario(compressed);
  assert.equal(result.code,document.toString('utf8'),'UTF-8 document must be reconstructed byte-for-byte');
  assert.equal(result.window.dashboardReady,true);
  assert.equal(result.nodes.status.button,undefined);
}
const retry=await scenario(true,'network');assert.equal(retry.code,document.toString('utf8'));
assert.equal(retry.requests[1].cache,'reload');
const truncated=await scenario(true,'truncated');assert.equal(truncated.requests.length,3);assert.equal(truncated.code,undefined);
assert.equal(truncated.nodes['connection-badge'].textContent,'LADEFEHLER');
assert.equal(truncated.window.reloaded,undefined);truncated.nodes.status.button.onclick();assert.equal(truncated.window.reloaded,true);
const missing=await scenario(true,'missing');assert.equal(missing.requests.length,1);assert.equal(missing.code,undefined);
console.log('Dashboard loader: exact UTF-8, gzip/raw fallback, transient retry, truncated responses and manual recovery passed.');
