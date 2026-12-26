function measure(hz,ms,phase=0){
 if(!(Number.isFinite(hz)&&hz>=0&&hz<=500000&&[100,1000,2000].includes(ms)&&phase>=0&&phase<1))throw RangeError();
 const n=Math.floor(hz*ms/1000+phase);
 return {n,wraps:Math.floor(n/65536),hi:(n>>8)&255,lo:n&255,reading:n*1000/ms};
}
if(typeof module!=='undefined')module.exports=measure;
