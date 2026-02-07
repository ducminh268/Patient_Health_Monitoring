#include "main.h"
#include <Arduino.h> 
#include <Wire.h>
#include "MAX30100Sensor.h"
#include "DS18B20Sensor.h"
#include "DHT11Sensor.h"
#include "OLED13.h"

#include "DHT11OOP.h"

#include <ArduinoJson.h>
#include <freertos/semphr.h>

#include "WIFI.h"
#include "POSTGET.h"

#include "Website.h"

#include "esp32-hal-cpu.h"

#define Core_0 0
#define Core_1 1

#define MAX30100_SDA_PIN 21
#define MAX30100_SCL_PIN 19
#define BUZZER_PIN 13
#define PIN_12_GND 12
#define LED_PIN 14

TaskHandle_t _GET,_RUNDS18B20, _OLED, _POST;

// OOP
POSTGET _POSTGET;
WIFI _WiFi;
MyDHT11Sensor _DHT11;


uint32_t waiting_time_WIFI = 20;

String _ID = "";
String received_GET_Data = "";
String received_POST_Data ="";

String current_time = "";
String OLED_DateTime = "";

String ai_health_status = "Waiting...";
String ai_diag_status = "Waiting...";
String ai_env_status = "Waiting...";

float current_temperature = 0.0;
float current_humidity = 0.0;
float current_BodyTemp = 0.0;
float current_bpm = 0.0;
float current_spo2 = 0.0;

const float alpha_bpm = 0.239;
float last_filtered_bpm = 0.0;

const float alpha_spo2 = 0.239;
float last_filtered_spo2 = 0.0;

WebServer server(80);

uint32_t REPORTING_PERIOD_MS = 2000;
uint32_t tsLastReport = 0;
uint8_t OLED13_run_once_key = 0;

float Low_Pass_Filter(float alpha,float new_input, float last_output) {
  if(last_output == 0.0){
    return new_input;
  }
  // Công thức EWMA: Y(n) = alpha * X(n) + (1 - alpha) * Y(n-1)
  return (alpha*new_input) + ((1.0-alpha) * last_output);
}
void Anti_Windup(String type, float *value){
  float HIHIGH;
  float HILOW;
  if(type == "SPO2"){
    HIHIGH = 100.0;
    HILOW = 90.0;
  }
  else if (type == "BPM"){
    HIHIGH = 170.0;
    HILOW = 40.0;
  }
  else if(type == "BodyTemperature"){
    HIHIGH = 45.0;
    HILOW = 25.0;
  }
  if(*value >= HIHIGH){
    *value = HIHIGH;
  }
  else if(*value <= HILOW){
    *value = HILOW;
  }
  else{
    *value = *value;
  }
}
void handle_Readings(){
  // Gửi 3 giá trị float, phân cách bằng dấu phẩy và giới hạn 1 chữ số thập phân
  String data = String(current_temperature, 1) + "," + String(current_humidity, 1) + "," + String(current_BodyTemp, 1) + "," + String(current_bpm, 1) + ","+ String(current_spo2, 1) + "," +current_time + "," +
  ai_health_status + "," +
  ai_diag_status + "," +
  ai_env_status;

  // Trả về dữ liệu thô (plain text)
  server.send(200, "text/plain", data);
}

void vTaskOLED13_Display(void * pvParameters){
  const TickType_t RUN_TASKOLED_TICKS = pdMS_TO_TICKS(1000);
  for(;;){
    if(OLED13_run_once_key == 0){
    SH110X_begin();
    OLED13_run_once_key = 1;
    }
    SH110X_display(current_bpm,current_spo2,current_temperature,current_humidity,current_BodyTemp,rssi_quality,router_distance, OLED_DateTime);

    vTaskDelay(RUN_TASKOLED_TICKS);
  }
}
void vTaskDS18B20_Report(void * pvParameters) {
    //const uint32_t REPORT_PERIOD_MS = 2000; 
    const TickType_t RUN_PERIOD_TICKS = pdMS_TO_TICKS(2000);
    for(;;) { // while(1)
        DS18B20_updateData(); 
        current_BodyTemp = DS18B20_getBodyTemp();
        Anti_Windup("BodyTemperature", &current_BodyTemp);
        Serial.printf("Core 0: Body Temperature: %.2f °C\n",current_BodyTemp);
        vTaskDelay(RUN_PERIOD_TICKS); 
    }
}
void vTaskGetDuLieuRTCVeBoard(void * pvParameters){
  const TickType_t GET_PERIOD_TICKS = pdMS_TO_TICKS(1000);
  for(;;){
    GETDuLieuVeBoardDeHienThiTrenPC();

    vTaskDelay(GET_PERIOD_TICKS);
  }
}
void vTaskPostDuLieuCamBienTuBoard(void *pvParameters){
  const TickType_t POST_PERIOD_TICKS = pdMS_TO_TICKS(2000);
  for(;;){
    POSTDuLieuVeBoardDeHienThitrenPC();

    vTaskDelay(POST_PERIOD_TICKS);
  }
}
void Init() {
  Serial.begin(115200);
  Wire.begin(MAX30100_SDA_PIN, MAX30100_SCL_PIN);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIN_12_GND, OUTPUT);
  pinMode(LED_PIN,OUTPUT);

  _WiFi.WiFi_Connect(waiting_time_WIFI);
  _ID = _WiFi.WiFi_GetMAC();
  Serial.print("ESP MAC: ");
  Serial.println(_ID);

  MAX30100_begin();
  DS18B20_begin();
  DHT11_begin();

  
  server.on("/", []() {
    // Khi client kết nối, hàm này được gọi, và các giá trị global hiện tại
    // sẽ được truyền vào handle_OnConnect
    handle_OnConnect(current_temperature, current_humidity, current_BodyTemp,current_bpm,current_spo2,current_time,ai_health_status, ai_diag_status, ai_env_status);
  });
  server.on("/readings", handle_Readings);
  server.onNotFound(handle_NotFound);
  server.begin();
  Serial.println("HTTP Server started.");

  _MutexPostGet = xSemaphoreCreateMutex();
  if(_MutexPostGet == NULL){
    Serial.println("Lỗi: Không thể tạo Mutex!");
    return;
  }

  xTaskCreatePinnedToCore(vTaskDS18B20_Report,"DS18B20_Report",10000,NULL,3,&_RUNDS18B20,Core_0);
  xTaskCreatePinnedToCore(vTaskGetDuLieuRTCVeBoard,"RTC_Report",10000,NULL,2,&_GET,Core_0);
  xTaskCreatePinnedToCore(vTaskOLED13_Display,"OLED13_Report",10000,NULL,1,&_OLED,Core_0);
  xTaskCreatePinnedToCore(vTaskPostDuLieuCamBienTuBoard,"AI_Report",10000,NULL,0,&_POST,Core_0);

  Serial.println("Task GET đã khởi động an toàn.");
  Serial.println("Task DS18B20 đã khởi động an toàn.");
  Serial.println("Task OLED13 đã khởi động an toàn.");
  Serial.println("Task ML_AI đã khởi động an toàn.");
}
void RunMainProgram() {
  
  server.handleClient();
  MAX30100_run();
  digitalWrite(BUZZER_PIN,LOW);
  digitalWrite(PIN_12_GND, LOW);
  digitalWrite(LED_PIN, LOW);


  if (millis() - tsLastReport >= REPORTING_PERIOD_MS) {
    _WiFi.WiFi_Signal_Detail();
    DHT11_updateData();
    current_humidity = DHT11_getHumidity();
    current_temperature = DHT11_getTemperature();

    float raw_bpm = MAX30100_getBPM();
    last_filtered_bpm = Low_Pass_Filter(alpha_bpm,raw_bpm,last_filtered_bpm);
    if (raw_bpm == 0.0 && last_filtered_bpm != 0.0);
    else {
        current_bpm = last_filtered_bpm; 
    }

    float raw_spo2 = MAX30100_getSpO2();
    last_filtered_spo2 = Low_Pass_Filter(alpha_spo2,raw_spo2,last_filtered_spo2);
    current_spo2 = last_filtered_spo2;
    if(raw_spo2 == 0.0 && last_filtered_spo2 != 0.0);
    else {
      current_spo2 = last_filtered_spo2;
    }

    if(((current_bpm <= 40 || current_spo2 <= 80) || (current_BodyTemp < 35 || current_BodyTemp >= 39))){
      digitalWrite(BUZZER_PIN,HIGH);
      digitalWrite(PIN_12_GND, LOW);
      digitalWrite(LED_PIN, HIGH);
      //current_bpm = 0.0;
      //current_spo2 = 0.0;
    }
    
    if(current_bpm >=40 && current_spo2 >=80){
      Anti_Windup("BPM", &current_bpm);
      Anti_Windup("SPO2", &current_spo2);
    }
    
    Serial.print("Loop Core: ");
    Serial.print(xPortGetCoreID()); // Sẽ in ra 1 (hoặc Core 1)
    Serial.print(", Heart rate:");
    Serial.print(current_bpm, 2);
    Serial.print("bpm / SPO2:");
    Serial.print(current_spo2, 2);
    Serial.println("%");
    
    Serial.printf("Humidity: %.2f%%, Temperature: %.2f°C\n",current_humidity, current_temperature);

    tsLastReport = millis();
  }
}
void GETDuLieuVeBoardDeHienThiTrenPC(){
  received_GET_Data = _POSTGET.GetDuLieuVeBoard(URL_GetRTCTuServer);

  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, received_GET_Data);
  if(!error) {
    int Gio = doc["Gio"];
    int Phut = doc["Phut"];
    int Giay = doc["Giay"];
    int Ngay = doc["Ngay"];
    int Thang = doc["Thang"];
    int Nam = doc["Nam"];

    String S_Gio;
    String S_Phut;
    String S_Giay;
    String S_Ngay = String(Ngay);
    String S_Thang = String(Thang);
    String S_Nam = String(Nam);

    if(Gio < 10) {
      S_Gio = "0" + String(Gio);
    } else {
      S_Gio = String(Gio);
    }
    if(Phut < 10) {
      S_Phut = "0" + String(Phut);
    } else{
      S_Phut = String(Phut);
    }
    if(Giay < 10) {
      S_Giay = "0" + String(Giay);
    } else{
      S_Giay = String(Giay);
    }

    current_time = S_Gio + ":" + S_Phut + ":" + S_Giay;
    OLED_DateTime = S_Gio + ":" + S_Phut + ":" + S_Giay; //+ " " + S_Ngay + "/" + S_Thang + "/" + S_Nam; 

  } 
  else {
    Serial.print("Lỗi Json RTC: ");
    Serial.println(error.f_str());
  }

  Serial.print("RTC GET from IoTServer: ");
  Serial.println(received_GET_Data);
  Serial.println();
}

void POSTDuLieuVeBoardDeHienThitrenPC(){
  received_POST_Data = _POSTGET.POSTDuLieuTuBoard(AI_IP_Server, current_bpm, current_spo2, current_BodyTemp, current_temperature, current_humidity);

  StaticJsonDocument<512> doc;
  DeserializationError error = deserializeJson(doc,received_POST_Data);

  // deserializeJson: Lệnh này sẽ đọc chuỗi received_POST_Data và phân tích cấu trúc của nó. Nó sẽ tìm xem đâu là "Key" (tên nhãn) và đâu là "Value" (giá trị).
  // error: Nếu chuỗi JSON bị thiếu dấu ngoặc hoặc sai định dạng (do rớt mạng chẳng hạn), biến error sẽ chứa thông tin lỗi để chúng ta không xử lý tiếp, tránh làm sập chương trình.
  if (!error) {
    // Cập nhật các biến toàn cục để Website hiển thị
    ai_health_status = doc["health_prediction"].as<String>();
    ai_diag_status = doc["diagnosis_prediction"].as<String>();
    ai_env_status = doc["environment_prediction"].as<String>();
    
    Serial.println("AI Update: " + ai_health_status + " | " + ai_diag_status + "|" + ai_env_status);
  } else {
    Serial.print("Lỗi giải mã JSON từ AI: ");
    Serial.println(error.f_str());
  }
  Serial.println("Kết quả từ AI:");
  Serial.println(received_POST_Data);
}