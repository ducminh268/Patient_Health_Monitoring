#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_GFX.h>
#include <WiFi.h>

void SH110X_begin();
void SH110X_display(float heartRate, float spo2, float roomTemp, float humidity, float bodyTemp,int RSSI_quality,float ROUTER_distance,String Date_Time);
