#pragma once

#include <Arduino.h>
#include <MyDHT11.h>


void DHT11_begin(); 
void DHT11_updateData(); 

float DHT11_getHumidity(); 
float DHT11_getTemperature();