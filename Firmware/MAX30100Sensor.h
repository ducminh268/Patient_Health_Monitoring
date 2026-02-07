#pragma once
#include <Arduino.h>
#include "MAX30100_PulseOximeter.h"


void MAX30100_begin();
void MAX30100_run();

float MAX30100_getBPM();
float MAX30100_getSpO2();