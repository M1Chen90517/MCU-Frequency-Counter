'use strict';
// Frequency in tenths of Hz. Integer arithmetic avoids edge rounding.
function compare(f10,gateMs,cycles,phase){
  for(const [x,max] of [[f10,10000000],[gateMs,10000],[cycles,1000],[phase,999]])
    if(!Number.isInteger(x)||x<0||x>max)throw RangeError('参数超出范围');
  if(!f10||!gateMs||!cycles)throw RangeError('频率、闸门和周期数必须为正');
  const count=Math.floor((f10*gateMs+10*phase)/10000);
  const ticks=Math.floor((cycles*1e10+phase*f10)/(1000*f10));
  return {count,ticks,direct:count*1000/gateMs,reciprocal:cycles*1e6/ticks,elapsed:cycles*10000/f10};
}
if(typeof module!=='undefined')module.exports=compare;
