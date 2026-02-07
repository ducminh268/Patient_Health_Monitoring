#pragma once
#include <Arduino.h>
#include <MyDS18B20.h>

void DS18B20_begin();
void DS18B20_updateData();
float DS18B20_getBodyTemp();