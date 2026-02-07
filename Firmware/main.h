#ifndef _MAIN_H
#define _MAIN_H

#include <Arduino.h>

void Init();
void RunMainProgram();

void vTaskDS18B20_Report(void * pvParameters);
void vTaskGetDuLieuRTCVeBoard(void * pvParameters);
void vTaskOLED13_Display(void * pvParameters);
void vTaskPostDuLieuCamBienTuBoard(void *pvParameters);

void GETDuLieuVeBoardDeHienThiTrenPC();
void POSTDuLieuVeBoardDeHienThitrenPC();

void handle_Readings();
void Anti_Windup(String type, float *value);
float Low_Pass_Filter(float alpha,float new_input, float last_output);
#endif