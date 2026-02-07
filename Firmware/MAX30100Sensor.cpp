#include "MAX30100Sensor.h"

PulseOximeter pox;

static float g_BPM = 0.0;
static float g_SPO2 = 0.0;

static void onBeatDetected(){
  Serial.println("Beat!");
}

void MAX30100_begin() {
  Serial.println("Initializing pulse oximeter...");
  pox.begin();
  pox.setIRLedCurrent(MAX30100_LED_CURR_50MA); //  MAX30100_LED_CURR_50MA MAX30100_LED_CURR_7_6MA

  pox.setOnBeatDetectedCallback(onBeatDetected);
  Serial.println("MAX30100 ready. Place finger on sensor.");
}

void MAX30100_run(){
  pox.update();

  g_BPM = pox.getHeartRate();
  g_SPO2 = pox.getSpO2();
}

float MAX30100_getBPM(){
  return g_BPM;
}

float MAX30100_getSpO2(){
  return g_SPO2;
}