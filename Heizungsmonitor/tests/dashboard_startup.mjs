import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';

const header=readFileSync(new URL('../src/dashboard.h',import.meta.url),'utf8');
const bootstrap=header.split('<script id="load-watchdog">')[1].split('</script>')[0];
const app=header.split('<script>')[1].split('</script>')[0];
new vm.Script(app);
assert.match(app.trimEnd(), /window\.dashboardReady=true;$/);
for(const complete of [false,true]){
  let deadline,reloaded=false;
  const badge={textContent:'VERBINDE …'},status={textContent:'Verbinde mit dem ESP32 …',append(button){this.button=button;}};
  const window={};
  vm.runInNewContext(bootstrap,{
    window,location:{reload(){reloaded=true;}},
    document:{getElementById:id=>id==='status'?status:badge,createElement:()=>({})},
    setTimeout(callback,ms){assert.equal(ms,20000);deadline=callback;}
  });
  window.dashboardReady=complete;
  deadline();
  assert.equal(Boolean(status.button),!complete);
  assert.equal(reloaded,false); // Never create a reload loop on a weak link.
  if(!complete){
    assert.equal(badge.textContent,'LADEFEHLER');
    status.button.onclick();assert.equal(reloaded,true);
  }else assert.equal(badge.textContent,'VERBINDE …');
}
console.log('Dashboard startup: incomplete and complete page states passed.');
