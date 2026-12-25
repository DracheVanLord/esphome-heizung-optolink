import fs from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const src=fs.readFileSync('src/dashboard.h','utf8');
const slice=(a,b)=>src.slice(src.indexOf(a),src.indexOf(b,src.indexOf(a)));
const ctx=vm.createContext({});
const core=slice('// Optimisation, read-only','function resetAnalysis()');
assert.doesNotMatch(core,/fetch\(|serviceRequest|POST|localStorage|innerHTML/);
vm.runInContext(core+slice('function tankOil(','function tankBalance(')+slice('function fuelAmount(','function fuelModel('),ctx);
const start=Date.UTC(2026,0,1)/1000,D=86400;
const keys=['0x0800','room_temperature','0x080C','0x3906','0x3306','0x0845','0x0804'];
function sample(id,t,v){return [id,t,30,t,t+3480,v,v,v,v,v,0,0,0,120,0];}
const days=new Map(),rows=[];
for(let i=0;i<12;i++){
 const t=start+i*D;
 days.set(t,{'0x7574':{count:45,value:i<6?10:12},'0x08A7':{count:500,value:4}});
 for(let h=0;h<24;h++){
   const time=t+h*3600;
   [h<13?2:8,h===21?22:20,h<13?48:38,1,20,0,55].forEach((value,k)=>rows.push(sample(k,time,value)));
 }
}
const analysis={phases:Array.from({length:20},()=>({on:1,seconds:180})),stats:[{coverage:1}],avgOn:180};
const run=(r=rows,d=days,m=0,p=1.5)=>ctx.recommendations(analysis,[{keys,rows:r}],start,start+12*D,d,m,p);
const cards=run();
assert.equal(cards.length,6);
assert.equal(cards[0].level,3);assert.equal(cards[1].level,1);
assert.match(cards[2].fact,/11 Nächte/);assert.match(cards[2].fact,/2 K/);
assert.equal(cards[3].level,1);
assert.match(cards[4].fact,/6 Paare/);
assert.match(cards[5].fact,/12 l.*18 €/);
assert.equal(run(rows,days,2.2)[5].level,0);
assert.doesNotMatch(run(rows,days,0,null)[5].fact,/€/);
assert.equal(run([],new Map())[2].level,0);
assert.equal(run(rows.filter(r=>r[0]!==5))[3].level,0);
assert.equal(run(rows.filter(r=>r[0]!==3))[1].level,0);
assert.equal(run(rows.filter(r=>r[0]!==0))[4].level,0);
assert.equal(run(rows.filter(r=>r[0]!==1||new Date(r[3]*1000).getUTCHours()!==3))[2].level,0);
assert.equal(ctx.optPairs([{t:1,demand:5,oil:10},{t:2,demand:11,oil:13}],2).length,0);
const dropped=new Map([...days].map(([t])=>[t,{'0x7574':{value:12,count:40,resets:1}}]));
assert.equal(run(rows,dropped)[4].level,0);
const mixed=rows.map(r=>r.slice());
const record=mixed.find(r=>r[0]===5);
record[7]=1;record[5]=.5;
for(const [offset,v] of [[120,1],[480,0],[1200,1],[1800,0]]){
 const t=start+offset;mixed.push([5,t,1,t,t,v,v,v,v,v,0,0,0,0,1]);
}
assert.match(run(mixed)[3].fact,/2 beobachtete Ladestarts, davon 1/);
console.log('Optimisation: cycles, paired temperatures, night gaps, pump edges, weather matches, resets, price and runtime passed');
