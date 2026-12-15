import assert from 'node:assert/strict';
import {readFileSync,mkdtempSync,writeFileSync,rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {execFileSync} from 'node:child_process';
import {createHash,createPublicKey,verify} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import vm from 'node:vm';
const dir=mkdtempSync(join(tmpdir(),'hm-sign-'));
const sign=(...args)=>execFileSync(process.execPath,[fileURLToPath(new URL('../tools/ota_sign.mjs',import.meta.url)),...args],{env:{...process.env,LOCALAPPDATA:dir},stdio:'pipe'});
try{
 const image=Buffer.alloc(100000,0xab);image[0]=0xe9;image.write('HM-ESP32-KW2-APP-V1',100);
 const input=join(dir,'firmware.bin'),out=join(dir,'test.hmota'),pub=join(dir,'pub.h');
 const hash=createHash('sha256').update(image).digest('hex');
 writeFileSync(input,image);writeFileSync(join(dir,'SHA256SUMS.txt'),hash+'  firmware.bin\n');
 sign('provision',pub);sign('sign',input,out);
 const der=Buffer.from(readFileSync(pub,'utf8').match(/\{([\d,]+)\}/)[1].split(',').map(Number));
 const key=createPublicKey({type:'spki',format:'der',key:der});
 const packet=readFileSync(out),sig=Buffer.from(packet.subarray(72,584).toString(),'hex');
 assert(verify('sha256',packet.subarray(584),key,sig));
 image[15]^=1;assert(!verify('sha256',image,key,sig));
 writeFileSync(input,image);assert.throws(()=>sign('sign',input,out+'2'));
 const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
 const nodes={},el=id=>nodes[id]??={addEventListener(){},close(){},focus(){},showModal(){}};
 let slot='app0',n=0,broken=true,polls=0;
 const deviceFetch=async(url,o)=>{
   const reply=(obj,status=200)=>Response.json(obj,{status});
   if(url.endsWith('/auth/login'))return reply({attempt:'test'},202);
   if(url.endsWith('/auth/finish')){
     if(!polls++)throw new TypeError('network');
     return reply({authenticated:true,csrf:'session'});
   }
   if(url.endsWith('/auth/status'))return reply({authenticated:false});
   if(url.endsWith('/ota/status'))return reply({ready:true,slot});
   assert.equal(o.headers['X-CSRF-Token'],'session');
   if(url.endsWith('/start'))return reply({offset:n});
   if(url.endsWith('/data')){
     assert.equal(+o.headers['X-OTA-Offset'],n);
     const data=Buffer.from(await o.body.arrayBuffer());
     assert.deepEqual(data,packet.subarray(584+n,584+n+data.length));
     if(broken){n+=1436;broken=false;throw new TypeError('network');}
     n+=data.length;return reply({offset:n});
   }
   assert(url.endsWith('/finish'));assert.equal(n,100000);slot='app1';return reply({});
 };
 const context={el,deviceFetch,AbortSignal,URLSearchParams,confirm:()=>true,setTimeout:fn=>queueMicrotask(fn),location:{reload(){}}};
 vm.runInNewContext(html.slice(html.indexOf('let authState='),html.indexOf('function restoreDisclosure')).replace('refreshAuth();setInterval(refreshAuth,60000);',''),context);
 await el('auth-form').onsubmit({preventDefault(){}});
 assert.equal(polls,2);
 el('ota-file').files=[new Blob([packet])];
 await el('ota-install').onclick();
 assert.equal(slot,'app1');assert.equal(el('ota-progress').value,100);
 console.log('Login retry, signature, corruption, chunk resume and startup confirmation OK');
}finally{rmSync(dir,{recursive:true,force:true});}
