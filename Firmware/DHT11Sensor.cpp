#include "DHT11Sensor.h"

#define DHT11_PIN 18 
// Single-Wire protocol: encode and read PWM to distinguish the bit-number 
MyDHT11 dht11(DHT11_PIN); 

static float g_Humidity = 0.0;
static float g_Temperature = 0.0; 

void DHT11_begin(){
 
}

void DHT11_updateData(){
  dht11.read(g_Humidity, g_Temperature);
}

float DHT11_getHumidity(){
  return g_Humidity;
}
float DHT11_getTemperature(){
  return g_Temperature;
}