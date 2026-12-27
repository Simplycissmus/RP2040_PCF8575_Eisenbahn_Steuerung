// Run with "node test/matrices.mjs" from the repository root. No controller needed.
import {readFileSync} from 'node:fs';
import assert from 'node:assert/strict';
import vm from 'node:vm';

const read = path => readFileSync(path,'utf8');
const switches = read('src/Weichensteuerung.cpp');
const stops = read('src/Haltepunktsteuerung.cpp');
const states = read('src/StateManager.cpp');
const mock = {querySelectorAll:()=>[], getElementById:()=>null, addEventListener:()=>{}};
const app = vm.createContext({document:mock});
vm.runInContext(read('webapp/main.js'), app);
const values = expression => JSON.parse(vm.runInContext('JSON.stringify('+expression+')', app));
const bools = line => line.match(/true|false/g).map(v=>v==='true');
const table = stops.match(/\{\s*(?:true|false)\s*,[^{]+?\}/g).map(bools);
assert.equal(table.length,2);
for (const [i,state] of ['C','D','D1','D2','D3','D4'].entries()) {
  const fn = (i<2?'setState':'setFahrstrasse') + state;
  const body = switches.split('::'+fn+'() {')[1].split('}')[0];
  const turns = [...body.matchAll(/setWeiche\((\d), (true|false)\)/g)];
  assert.deepEqual(turns.map(t=>Number(t[1])),[1,2,3,4,5,6,7]);
  assert.deepEqual(values('SWITCH_MATRIX.'+state),turns.map(t=>t[2]==='true'),state);
  const branch = states.split('case SystemState::STATE_'+state+':')[1].split('break;')[0];
  const relays = [...branch.matchAll(/digitalWrite\(([89]), (HIGH|LOW)\)/g)];
  assert.deepEqual(relays.map(r=>r[1]),['8','9']);
  assert.deepEqual(values('RELAY_MATRIX.'+state),relays.map(r=>r[2]==='HIGH'));
  assert.equal(branch.includes('haltepunktsteuerung.setHaltepunkte('),i<2);
  const before = Array.from({length:11},(_,k)=>k%2===1);
  vm.runInContext('stoppointStates='+JSON.stringify(before)+';updateStoppoints("'+state+'")',app);
  assert.deepEqual(values('stoppointStates'), i<2?table[i]:before);
}
console.log('6 modes: 42 turnout positions, 12 main relay states and 66 stop indicators OK');
