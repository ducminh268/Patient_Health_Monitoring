#pragma once
#include <Arduino.h>
#include <WebServer.h>

extern WebServer server;
void handle_OnConnect(float temperature, float humidity, float bodytemperature,float bpm, float spo2,String time, String health, String diag, String env);
void handle_NotFound();
String SendHTML(float temperature, float humidity, float bodytemperature, float bpm, float spo2, String time, String health, String diag, String env);