#include "DHT11OOP.h"

#define DHT11_PIN 18
#define DHT_TYPE DHT11

MyDHT11Sensor::MyDHT11Sensor(): dht(DHT11_PIN,DHT_TYPE){
  temperature = 0.0;
  humidity = 0.0;
}

void MyDHT11Sensor::begin(){
  dht.begin();
  Serial.println("DHT11 Sensor intialized!");
}

void MyDHT11Sensor::updateData(){
  temperature = (float) dht.readTemperature();
  humidity = (float) dht.readHumidity();
}

float MyDHT11Sensor::getTemperature(){
  return temperature;
}

float MyDHT11Sensor::getHumidity(){
  return humidity;
}