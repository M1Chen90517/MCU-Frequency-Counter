const assert=require('node:assert/strict'),measure=require('./compare.js');
for(const f of [1,125,3333,123456,655360,9999999,10000000])
 for(const g of [100,1000,2000])for(const n of [1,10,100])for(let p=0;p<1000;p++){
  const r=measure(f,g,n,p);
  assert.equal(r.count,Number((BigInt(f*g)+10n*BigInt(p))/10000n));
  assert.equal(r.ticks,Number((BigInt(n)*10000000000n+BigInt(p*f))/(1000n*BigInt(f))));
  assert(Math.abs(r.direct-f/10)<1000/g);
  assert(r.ticks>=1);
 }
assert.equal(measure(125,1000,1,0).reciprocal,12.5);
assert.equal(measure(125,1000,1,500).direct,13);
assert.equal(measure(125,1000,1,499).direct,12);
for(const x of [0,NaN,-1,10000001,1.2])assert.throws(()=>measure(x,100,1,0));
console.log('PASS 63000 phase cases, 12.5 Hz transition, input bounds');
