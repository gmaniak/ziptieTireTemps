#pragma once

#include <pgmspace.h>

// const char calibrate_html[] = "";

const char calibrate_html[] PROGMEM = R"rawliteral(
<!doctype html><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Tire Temp Test</title><style>body{margin:0;background:#000;overflow:hidden;display:flex;justify-content:center;align-items:center;height:100vh}#thermal{width:95vw;max-width:800px;height:auto;image-rendering:pixelated;border:2px solid #fff}</style><canvas id=thermal width=32 height=24></canvas><script>
const x=thermal.getContext("2d"),i=x.createImageData(32,24),d=i.data;
x.imageSmoothingEnabled=0;
const s=new WebSocket("ws://"+location.host+"/ws");
s.binaryType="arraybuffer";
s.onmessage=e=>{
 let b=new Uint8Array(e.data),r,g,l,v,j=0;
 for(let n=0;n<768;n++,j+=4){
  v=b[n];
  if(v<64)r=0,g=v*4,l=255;
  else if(v<128)r=0,g=255,l=255-(v-64)*4;
  else if(v<192)r=(v-128)*4,g=255,l=0;
  else r=255,g=255-(v-192)*4,l=0;
  d[j]=r;
  d[j+1]=g;
  d[j+2]=l;
  d[j+3]=255;
 }
 x.putImageData(i,0,0);
};
</script>
)rawliteral";