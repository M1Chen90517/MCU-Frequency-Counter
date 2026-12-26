const fs=require('fs'),assert=require('node:assert/strict'),measure=require('./model');
const c=fs.readFileSync('main.c','utf8');
const add=Function('w,h,l',c.split('byte l){')[1].split('}')[0].replaceAll('UL',''));
const format=Function('n','let screen=[];function convert(n){'+c.split('void format(unsigned long n){')[1].split('void main')[0].replace('byte i;','let i;').replace('999999UL','999999').replace('n=n/10','n=Math.floor(n/10)')+'convert(n);return screen');
for(let i=0;i<=1000000;i++){
 const n=add(i>>>16,(i>>>8)&255,i&255);
 assert.equal(n,i);
 const s=format(n).map(x=>x===10?' ':x===11?'-':String(x)).join('');
 assert.equal(s,i===1000000?'------':String(i).padStart(6));
}
for(const f of [0,0.5,1,255,256,1000,65535,65536,65537,131072,499999,500000]){
 for(const ms of [100,1000,2000])for(const phase of [0,0.5,0.99]){
  const r=measure(f,ms,phase);
  assert.equal(add(r.wraps,r.hi,r.lo),r.n);
  assert.ok(Math.abs(r.reading-f)<=1000/ms);
 }
}
console.log('PASS 1000001 count/display cases, 108 gate cases');
