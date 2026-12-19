import {readFileSync,writeFileSync,mkdtempSync,rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import vm from 'node:vm';
import {execFileSync} from 'node:child_process';
import assert from 'node:assert/strict';
const [exe,file]=process.argv.slice(2);
const html=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const unpack=vm.runInNewContext(html.slice(html.indexOf('function unpackDay('),html.indexOf('async function requestPackedDay'))+'unpackDay',{TextEncoder});
const date=process.argv[4]||'2026-12-02',folder=mkdtempSync(join(tmpdir(),'io-'));
try{
  const fixtures=[Buffer.from('header\n'+Array.from({length:500},(_,i)=>date+'T00:02:'+String(i%60).padStart(2,'0')+'Z,src,k'+(i%42)+','+(i%5?123:-1)+',°C\r\n').join('')+'!'.repeat(903)),Buffer.from([0,255,1,10,9])];
  fixtures.push(Buffer.from(Array.from({length:360},(_,i)=>date+'T23:59:59Z,optolink,plan_'+(2000+i%115)+'_p1,'+(i<230?'001':'2')+'.0000,raw_pair\n').join('')));
  if(file)fixtures.push(readFileSync(file));
  for(const src of fixtures){
    const input=join(folder,'original'),output=join(folder,'packet');
    writeFileSync(input,src);execFileSync(exe,[date,input,output]);
    const b=Uint8Array.from(readFileSync(output));
    assert.deepEqual(Buffer.from(unpack(b.buffer,date)),src);
    console.log(src.length,'->',b.length);
    b[b.length-1]^=1;assert.throws(()=>unpack(b.buffer,date));
    assert.throws(()=>unpack(b.slice(0,-5).buffer,date));
  }
}finally{rmSync(folder,{recursive:true});}
