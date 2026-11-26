import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';

const header = readFileSync(new URL('../src/dashboard.h', import.meta.url), 'utf8');
const script = header.split('<script>')[1].split('</script>')[0];
new vm.Script(script); // syntax-check the entire embedded page
const flow = script.slice(script.indexOf('async function runSdFormat('), script.indexOf('let sdDialogOpen'));
const run = vm.runInNewContext(flow + '\nrunSdFormat;');

async function scenario(answers, failure) {
  const requests = [], prompts = [];
  const request = async (action, token) => {
    requests.push([action, token]);
    if (action === failure) throw new Error('Expected request failure');
    if (action === 'prepare') return {token:'first', bytes:64e9, cardId:'1234', filesystem:'FAT32'};
    if (action === 'confirm') return {token:'second'};
    return {started:true};
  };
  let result, error;
  try { result = await run(request, message => { prompts.push(message); return answers.shift(); }); }
  catch (caught) { error = caught; }
  return {requests, prompts, result, error};
}
let test = await scenario([false]);
assert.equal(test.result, false);
assert.equal(test.prompts.length, 1);
assert.deepEqual(test.requests, [['prepare', undefined]]);
test = await scenario([true, false]);
assert.equal(test.result, false);
assert.equal(test.prompts.length, 2);
assert.deepEqual(test.requests, [['prepare', undefined], ['confirm', 'first']]);
test = await scenario([true, true]);
assert.equal(test.result, true);
assert.equal(test.prompts.length, 2);
assert.deepEqual(test.requests, [['prepare', undefined], ['confirm', 'first'], ['format', 'second']]);
assert.match(test.prompts[0], /1 von 2/);
assert.match(test.prompts[1], /2 von 2/);
assert.match(test.prompts[1], /FAT32/);
for (const failure of ['prepare', 'confirm', 'format']) {
  test = await scenario([true, true], failure);
  assert.ok(test.error);
  assert.equal(test.requests.at(-1)[0], failure);
  assert.equal(test.prompts.length, failure === 'prepare' ? 0 : failure === 'confirm' ? 1 : 2);
}
console.log('Dashboard syntax and both SD confirmations passed');
