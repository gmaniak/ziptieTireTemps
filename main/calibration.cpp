#include <Configuration.h>
#include <web/webpage.h>
#include <web/calibration.h>
#include <stdint.h>

#include <WiFi.h>
#include <ESPAsyncWebServer.h>

const char* ssid=CALIBRATION_SSID;
const char* password=CALIBRATION_PASSWORD;

static AsyncWebServer server(80);
static AsyncWebSocket ws("/ws");
static uint8_t frameBytes[32 * 24];

static void onEvent(AsyncWebSocket*,AsyncWebSocketClient*,AwsEventType t,void*,uint8_t*,size_t){}

void init_calibration(void) {
  Serial.println("Calibration init");

  //WiFi.begin(ssid,password);
  //while(WiFi.status()!=WL_CONNECTED) delay(500);
  WiFi.mode(WIFI_MODE_AP);
  WiFi.softAP(ssid, password);

  ws.onEvent(onEvent);
  server.addHandler(&ws);
  server.on("/",HTTP_GET,[](AsyncWebServerRequest *r) {
    r->send_P(200,"text/html", calibrate_html);
  });
  server.begin();


  Serial.println("Calibration ready");
}

void update_webpage(float *raw_data, uint16_t size) {
  float maxTemp = -50;
  float minTemp = 999;
  uint16_t i;
  float normalized;

  // Calculate min - max
  for (i = 0; i < size; i++) {
    if (raw_data[i] < minTemp) {
      minTemp = raw_data[i];
    }

    if (raw_data[i] > maxTemp) {
      maxTemp = raw_data[i];
    }
  }

  // Normalize values
  for (i = 0; i < size; i++) {
    normalized = (raw_data[i] - minTemp) / (maxTemp - minTemp);

    if (normalized < 0) {
      normalized = 0;
    } else if (normalized > 1) {
      normalized = 1;
    }

    frameBytes[i] = uint8_t(normalized * 255);
  }

  // Send data to web socket
  if (ws.count() > 0) {
    ws.binaryAll(frameBytes, 768);
  }
}
