import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const src=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const slice=(a,b)=>src.slice(src.indexOf(a),src.indexOf(b,src.indexOf(a)));
const nodes={};
const el=id=>nodes[id]??={append(){},replaceChildren(){}};
const ctx={el,document:{createElement:()=>({append(){}})},Date:class extends Date{static now(){return 1797698516000;}}};
vm.runInNewContext(slice('function decodeRoomBackup(','const daySeconds')+'let lastDiagnosis=0;'+slice('function renderDiagnostics(','async function refreshDiagnostics('),ctx);
const buffer=new ArrayBuffer(32),v=new DataView(buffer);
[1797532070,2108126352,1797698515,1797698516].forEach((t,i)=>{
  v.setUint32(i*8,t,true);v.setInt16(i*8+4,i===3?9000:2010,true);v.setUint16(i*8+6,5680,true);
});
assert.deepEqual(Array.from(ctx.decodeRoomBackup(buffer),r=>r[0]),[1797532070,1797698515]);
const status=state=>ctx.renderDiagnostics({checks:[{name:'SD-Aufzeichnung',state,message:'Govee Temperatur'}]});
status('error');
assert.equal(el('logging-alert').hidden,false);
assert.match(el('logging-alert').textContent,/Govee Temperatur/);
status('ok');
assert.equal(el('logging-alert').hidden,true);
console.log('Recording UI: future and invalid data skipped, warning shown and cleared');

let expire;
const chip=vm.runInNewContext(slice('let chipExpiry;','async function showSystem(')+'renderChip;',
 {el,clearTimeout(){},setTimeout(fn,ms){assert.equal(ms,22000);expire=fn;}});
chip([37.5,0,45]);
assert.match(el('chip-now').textContent,/37,5.*°C/);
assert.match(el('chip-range').textContent,/0,0.*45,0/);
expire();assert.equal(el('chip-now').textContent,'—');
for(const v of [undefined,[null,22,44],[NaN,null,null]]){
 chip(v);assert.equal(el('chip-now').textContent,'—');
}
chip([41,30,44]);assert.match(el('chip-now').textContent,/41,0/);
console.log('Chip display, missing readings, expiry and recovery passed');
