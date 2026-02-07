#pragma once
#include <Arduino.h>
#include <HTTPClient.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

extern HTTPClient g_sharedHttp;
extern SemaphoreHandle_t _MutexPostGet;
extern const char *URL_GetRTCTuServer;
extern const char *AI_IP_Server;
class POSTGET {
public:
  String GetDuLieuVeBoard(const String& URL);
  String POSTDuLieuTuBoard(const String& URL, float hr, float spo2, float body_temp, float room_temp,float humidity);
};
