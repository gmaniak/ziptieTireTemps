#pragma once
const char index_html[] PROGMEM=R"rawliteral(
<!doctype html><html><body style="margin:0;background:#111;color:white;font-family:sans-serif">
<h2>ESP32 Thermal Camera</h2>
<canvas id=c width=640 height=480></canvas>
<div id=info></div>
<script>
const cols=32,rows=24,cv=c,ctx=cv.getContext('2d');
const cw=cv.width/cols,ch=cv.height/rows;
const ws=new WebSocket(`ws://${location.host}/ws`);
ws.binaryType='arraybuffer';
function col(v,min,max){
 let p=(v-min)/(max-min);p=Math.max(0,Math.min(1,p));
 let r=Math.floor(255*p),b=Math.floor(255*(1-p));
 return `rgb(${r},0,${b})`;
}
ws.onmessage=e=>{
 let d=new Float32Array(e.data);
 let mn=1e9,mx=-1e9;
 for(let t of d){if(t<mn)mn=t;if(t>mx)mx=t;}
 for(let y=0;y<rows;y++)for(let x=0;x<cols;x++){
   let t=d[y*cols+x];
   ctx.fillStyle=col(t,mn,mx);
   ctx.fillRect(x*cw,y*ch,cw,ch);
 }
 info.textContent=`Min ${mn.toFixed(1)}  Max ${mx.toFixed(1)}  Center ${d[12*32+16].toFixed(1)} C`;
};
</script></body></html>)rawliteral";
