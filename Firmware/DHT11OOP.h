#ifndef _DHT11OOP_H
#define _DHT11OOP_H

#include <DHT.h>
#include <Arduino.h>

//static float g_Temperature;
//static float g_Humidity;

class MyDHT11Sensor {
private:
  DHT dht;
  float temperature;
  float humidity;

public:
  MyDHT11Sensor();
  void begin();
  void updateData();
  float getTemperature();
  float getHumidity();
};
#endif