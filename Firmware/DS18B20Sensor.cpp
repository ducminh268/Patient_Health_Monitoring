#include "DS18B20Sensor.h"

#define DS18B20_OneWire_Bus 5

MyDS18B20 ds18b20(DS18B20_OneWire_Bus);

static float g_BodyTemperature = 0.0;
static uint32_t tsRequestSent = 0;

static const uint32_t CONVERSION_TIME_MS = 750;

void DS18B20_begin(){
  ds18b20.begin();
}

void DS18B20_updateData(){
  if(tsRequestSent == 0){
    ds18b20.requestTemperatures(); // 750 ms
    tsRequestSent = millis(); 
  }
  
  if(tsRequestSent !=0 && (millis() - tsRequestSent >= CONVERSION_TIME_MS)) {
    g_BodyTemperature = ds18b20.getTempC();
    tsRequestSent = 0;
  }
}

float DS18B20_getBodyTemp(){
  return g_BodyTemperature;
}