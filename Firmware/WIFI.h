#pragma once

#include <Arduino.h>
#include <WiFi.h> // thư viện tích hợp sẵn trong chip esp32
#include <math.h>

extern int rssi_value; // Received Signal Strenghth Indicator
extern int rssi_quality;
extern String ID;
extern float router_distance;

class WIFI {
private:
  const String SSID = "Khanh DECO"; //Thỏ ngọc ăn cỏ, KANA, Khanh DECO, heoconnainai, DoAnMTK, Synary Coffee 
  const String PasswordPhrase = "KhanhhieU#104!*";//10000000, 34thongnhat, KhanhhieU#104!*, thanhthao00, thinhpro123, 12345678

public:
  bool WiFi_Connect(uint32_t waiting_time);
  String WiFi_GetMAC();
  void WiFi_Signal_Detail();
  int WiFi_Quality_Score(int rssi);
};

float estimateDistance(int rssi, float *tx_power, float n, float *base_distance,float *base_PL, String router_type);