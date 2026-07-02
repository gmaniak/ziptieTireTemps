// ThermalCam.ino
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <Wire.h>
#include <Adafruit_MLX90640.h>
#include "webpage.h"

const char* ssid="YOUR_SSID";
const char* password="YOUR_PASSWORD";
Adafruit_MLX90640 mlx;
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
float frame[32*24];

void onEvent(AsyncWebSocket*,AsyncWebSocketClient*,AwsEventType t,void*,uint8_t*,size_t){}
void setup(){
 Serial.begin(115200);
 WiFi.begin(ssid,password);
 while(WiFi.status()!=WL_CONNECTED) delay(500);
 Wire.begin();
 if(!mlx.begin()){Serial.println("MLX failed"); while(1);}
 mlx.setMode(MLX90640_CHESS);
 mlx.setResolution(MLX90640_ADC_18BIT);
 mlx.setRefreshRate(MLX90640_8_HZ);
 ws.onEvent(onEvent);
 server.addHandler(&ws);
 server.on("/",HTTP_GET,[](AsyncWebServerRequest *r){r->send_P(200,"text/html",index_html);});
 server.begin();
}
void loop(){
 if(mlx.getFrame(frame)==0){
   ws.binaryAll((uint8_t*)frame,sizeof(frame));
 }
 delay(5);
}
