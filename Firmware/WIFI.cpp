#include "WIFI.h"

long WIFI_startTime = 0;
int rssi_value = 0;
int rssi_quality = 0;
float router_distance = 0;

float TX_POWER_dBm = 0.0; // 10-15: iphone | 15-20: router lan wifi 
float Path_Loss_Exponent = 3.5; // môi trường nhà, văn phòng
float reference_distance = 0.0;
float PL_o = 0.0; // do = 0.1, d0 = 1m1


float estimateDistance(int rssi, float *tx_power, float n, float *base_distance,float *base_PL ,String router_type){
  String normalized_router_type = router_type;
  normalized_router_type.toLowerCase();
  if(normalized_router_type == "phone"){
    *tx_power = 10.0;
    *base_distance = 0.1;
    *base_PL = 35;
  }
  else if(normalized_router_type == "modem"){
    *tx_power = 15.0;
    *base_distance = 1;
    *base_PL = 40;
  }

  if(rssi == 0) return -1.0;

  float PL = *tx_power - (float)rssi; 
  float d_do = (PL - *base_PL) / (10.0 * n);

  return pow(10.0,d_do) * (*base_distance);
}

String WIFI::WiFi_GetMAC(){
  String MAC = WiFi.macAddress();
  return MAC;
}

bool WIFI::WiFi_Connect(uint32_t waiting_time){
  Serial.print("Connecting to ");
  Serial.println(this->SSID);
  
  WiFi.mode(WIFI_STA); // station (STA), Access Point (AP)
  WiFi.begin(this->SSID, this->PasswordPhrase);

  Serial.print("Connecting:");

  long last_tick = -1;
  WIFI_startTime = millis();
  
  while(((WiFi.status()!=WL_CONNECTED) && (millis() - WIFI_startTime <= waiting_time))) {
    int current_tick = (millis()-WIFI_startTime) / 1000;
    
    if(current_tick != last_tick){
      Serial.printf("> %d",current_tick);
      last_tick = current_tick;
    }
  }
  if(WiFi.status() == WL_CONNECTED) {
    Serial.print("Successfully connected to WiFi: ");
    Serial.println(this->SSID);
    Serial.print("ESP IP address: ");
    Serial.println(WiFi.localIP());

    return true;
  }
  else{
    Serial.println("WiFi connection failed due to timeout!");
    return false;
  }
}
int WIFI::WiFi_Quality_Score(int rssi){
  if(rssi > -50){
    return 100;
  }
  else if (rssi < -100){
    return 0;
  }
  else  return 2 * (rssi + 100);
  }
void WIFI::WiFi_Signal_Detail(){
  if(WiFi.status() == WL_CONNECTED){
    Serial.print("ESP IP address: ");
    Serial.println(WiFi.localIP());

    rssi_value = WiFi.RSSI();
    rssi_quality = WiFi_Quality_Score(rssi_value);
    router_distance = estimateDistance(rssi_value,&TX_POWER_dBm,Path_Loss_Exponent,&reference_distance,&PL_o,"modem");
    // int rssi, float *tx_power, float n, float *base_distance,float *base_PL ,String router_type

    Serial.printf("Received Signal Strength Indicator (RSSI): %d dBm.\n",rssi_value);
    Serial.printf("WiFi Connection Quality: %d %% \n",rssi_quality);
    Serial.printf("WIFI distance: %.2f m \n",router_distance);
  }
  else{
    Serial.println("Chua ket noi Wi-Fi.");
    rssi_value = 0;
    router_distance = 0;
  }
}