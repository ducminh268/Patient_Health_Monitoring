#include "POSTGET.h"

#include <WiFi.h>

#include <ArduinoJson.h>
uint32_t time_out = 5000;

HTTPClient g_sharedHttp;
SemaphoreHandle_t _MutexPostGet = NULL;
const char* URL_GetRTCTuServer = "https://app.iotvision.vn/api/ThoiGian";

const char* AI_IP_Server = "http://172.21.251.252:5000/update"; // KANA: http://192.168.1.242:5000, DoAnMTK: http://172.21.251.252:5000

String POST_response ="";

String POSTGET::GetDuLieuVeBoard(const String &URL){
  String GET_data = "";
  if(xSemaphoreTake(_MutexPostGet, 1000) == pdTRUE){
    if(WiFi.status() == WL_CONNECTED){
      g_sharedHttp.setTimeout(5000);
      g_sharedHttp.begin(URL);
      g_sharedHttp.addHeader("Content-Type","application/json");

      int httpcode_respond = g_sharedHttp.GET();
      Serial.printf("[GET] Code: %d, URL: %s\n", httpcode_respond, URL.c_str());
      // c.str(): giúp trích xuất con trỏ này, 
      //cho phép các hàm C truy cập vào dữ liệu chuỗi mà không cần quan tâm
      // đến cấu trúc bên trong phức tạp của đối tượng String
      if(httpcode_respond == HTTP_CODE_OK){
        int size = g_sharedHttp.getSize();
        if(size < 512){
          GET_data = g_sharedHttp.getString();
        }
        else{
          Serial.printf("[GET] cảnh báo: Payload quá lớn (%d bytes)!\n", size);
        }
      }
      else {
        Serial.printf("[GET] Thất bại, Lỗi: %s\n", g_sharedHttp.errorToString(httpcode_respond).c_str());
      }
      g_sharedHttp.end();
    }
    else {
      Serial.println("[GET] lỗi Wi-Fi không kết nối!");
    }
    xSemaphoreGive(_MutexPostGet);
  }
  else{
    Serial.println("Lỗi Mutex: Task GET không thể chiếm Mutex!");
  }
  return GET_data;
}

String POSTGET::POSTDuLieuTuBoard(const String& URL, float hr, float spo2, float body_temp, float room_temp,float humidity){
    if(WiFi.status() == WL_CONNECTED){
      HTTPClient http;

      // Bắt đầu kết nối tới Server
      http.begin(AI_IP_Server);
      http.addHeader("Content-Type","application/json");

      StaticJsonDocument<200> doc;
      doc["hr"] = hr;
      doc["spo2"] = spo2;
      doc["body_temp"] = body_temp;
      doc["room_temp"] = room_temp;
      doc["humidity"] = humidity;

      String jsonOutput;
      serializeJson(doc, jsonOutput);

      // Gửi dữ liệu đi bằng phương thức POST
      Serial.println("\n--- Đang gửi dữ liệu tới Server ---");
      int httpRespondCode = http.POST(jsonOutput);

      if (httpRespondCode > 0){

        POST_response = http.getString();

        Serial.print("Mã phản hồi từ Server: ");
        Serial.println(httpRespondCode);
      }
      else {
        Serial.print("Lỗi khi gửi POST: ");
        Serial.print(httpRespondCode);
        Serial.println("Vui lòng kiểm tra Server hoặc dây mạng.");
      }
      http.end();
    }
    else {
      Serial.println("Mất kết nối WiFi!");
    }
  return POST_response;
}
