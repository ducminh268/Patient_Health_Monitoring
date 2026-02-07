#include "Website.h"

void handle_OnConnect(float temperature, float humidity, float bodytemperature, float bpm, float spo2, String time, String health, String diag, String env) {
  server.send(200, "text/html", SendHTML(temperature, humidity, bodytemperature, bpm, spo2, time, health, diag, env));
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

String SendHTML(float temperature, float humidity, float bodytemperature, float bpm, float spo2, String time, String health, String diag, String env) {
  String ptr = "<!DOCTYPE html><html>";
  ptr += "<head><meta charset='UTF-8'><meta name='viewport' content='width=device-width,initial-scale=1.0'>";
  ptr += "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.5.1/css/all.min.css'>";
  ptr += "<link href='https://fonts.googleapis.com/css?family=Open+Sans:300,400,600' rel='stylesheet'>";
  
  ptr += "<style>";
  ptr += "html {font-family: 'Open Sans', sans-serif; background-color: #f4f7f6; color:#444;}";
  ptr += ".container {display: flex; flex-wrap: wrap; justify-content: center; max-width: 1000px; margin: 0 auto;}";
  
  // Card chung
  ptr += ".card {background: white; border-radius: 15px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); margin: 10px; padding: 20px; width: 280px; transition: 0.3s; text-align: center;}";
  ptr += ".card:hover {transform: translateY(-5px); box-shadow: 0 8px 16px rgba(0,0,0,0.2);}";
  ptr += ".card i {font-size: 40px; margin-bottom: 10px;}";
  ptr += ".label {font-weight: 600; font-size: 18px; display: block; margin-bottom: 5px;}";
  ptr += ".value {font-size: 32px; font-weight: 300;}";
  ptr += ".unit {font-size: 16px; vertical-align: super; font-weight: 600;}";
  
  // Màu sắc icon/chữ
  ptr += ".temp {color: #f29c1f;} .humi {color: #3b97d3;} .body {color: #e67e22;} .heart {color: #e74c3c;} .oxy {color: #27ae60;} .clock {color: #2c3e50;}";
  
  // AI Card rộng hơn
  ptr += ".ai-card {width: 90%; max-width: 940px; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white;}";
  ptr += ".ai-value {font-size: 18px; font-weight: 600; background: rgba(255,255,255,0.2); padding: 5px 15px; border-radius: 10px; display: inline-block; margin-top: 5px;}";
  ptr += "</style></head><body>";

  ptr += "<h2 style='text-align: center; color: #2c3e50; font-weight: 600; margin-top: 20px;'>";
  ptr += "<i class='fa-solid fa-microchip-ai'></i> Patient AI Health Monitor</h2>";

  ptr += "<div class='container'>";
  
  // --- HÀNG 1: AI DIAGNOSIS ---
  ptr += "<div class='card ai-card'>";
  ptr += "  <i class='fa-solid fa-brain'></i>";
  ptr += "  <div style='display: flex; justify-content: space-around; flex-wrap: wrap;'>";
  ptr += "    <div><span class='label'>AI Health</span><div class='ai-value' id='ai_health'>" + health + "</div></div>";
  ptr += "    <div><span class='label'>AI Diagnosis</span><div class='ai-value' id='ai_diag'>" + diag + "</div></div>";
  ptr += "    <div><span class='label'>AI Environment</span><div class='ai-value' id='ai_env'>" + env + "</div></div>";
  ptr += "  </div>";
  ptr += "</div>";

  // --- HÀNG 2 & 3: CÁC CHỈ SỐ (Sẽ tự dàn đều 2 hoặc 3 cột tùy màn hình) ---
  ptr += "<div class='card heart'><i class='fa-solid fa-heart-pulse'></i><span class='label'>Heart Rate</span>";
  ptr += "<span class='value' id='bpm'>" + String(bpm, 0) + "</span><span class='unit'>bpm</span></div>";
  
  ptr += "<div class='card oxy'><i class='fa-solid fa-droplet'></i><span class='label'>SpO2</span>";
  ptr += "<span class='value' id='spo2'>" + String(spo2, 1) + "</span><span class='unit'>%</span></div>";

  ptr += "<div class='card body'><i class='fa-solid fa-thermometer'></i><span class='label'>Body Temp</span>";
  ptr += "<span class='value' id='body_t'>" + String(bodytemperature, 1) + "</span><span class='unit'>&deg;C</span></div>";

  ptr += "<div class='card temp'><i class='fa-solid fa-sun'></i><span class='label'>Ambient</span>";
  ptr += "<span class='value' id='amb_t'>" + String(temperature, 1) + "</span><span class='unit'>&deg;C</span></div>";

  // THÊM CARD ĐỘ ẨM (HUMIDITY)
  ptr += "<div class='card humi'><i class='fa-solid fa-water'></i><span class='label'>Humidity</span>";
  ptr += "<span class='value' id='humi'>" + String(humidity, 1) + "</span><span class='unit'>%</span></div>";

  // CARD ĐỒNG HỒ
  ptr += "<div class='card clock'><i class='fa-solid fa-clock'></i><span class='label'>System Clock</span>";
  ptr += "<div class='value' id='time' style='font-size:24px;'>" + time + "</div></div>";

  ptr += "</div>"; // End Container

  // Cập nhật AJAX (đảm bảo id khớp với các thẻ trên)
  ptr += "<script>setInterval(function(){";
  ptr += "  fetch('/readings').then(response => response.text()).then(data => {";
  ptr += "    var res = data.split(',');";
  ptr += "    document.getElementById('amb_t').innerHTML = res[0];";
  ptr += "    document.getElementById('humi').innerHTML = res[1];"; // Thêm dòng này
  ptr += "    document.getElementById('body_t').innerHTML = res[2];"; // Thêm dòng này
  ptr += "    document.getElementById('bpm').innerHTML = res[3];";
  ptr += "    document.getElementById('spo2').innerHTML = res[4];";
  ptr += "    document.getElementById('time').innerHTML = res[5];";
  ptr += "    document.getElementById('ai_health').innerHTML = res[6];";
  ptr += "    document.getElementById('ai_diag').innerHTML = res[7];";
  ptr += "    document.getElementById('ai_env').innerHTML = res[8];";
  ptr += "  });";
  ptr += "}, 2000);</script>";

  ptr += "</body></html>";
  return ptr;
}
