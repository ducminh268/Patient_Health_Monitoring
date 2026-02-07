\# IoT Patient Health Monitoring with AI integration

> \*\*An end-to-end IoT solution for remote health monitoring and AI-driven diagnosis.\*\*



\## Giới thiệu (Introduction)

Dự án là một module tích hợp AI dùng để đo đạc và giám sát 5 thông số quan trọng:

\* \*\*Sinh lý bệnh nhân (Physiological):\*\* Nhịp tim (BPM), Nồng độ Oxy (SpO2), Nhiệt độ cơ thể (Body Temp).

\* \*\*Môi trường (Environmental):\*\* Nhiệt độ môi trường, Độ ẩm tương đối (%RH).



Dữ liệu được hiển thị trực tiếp qua màn hình OLED 1.3" và truyền qua WiFi đến Webserver. AI Server (Random Forest) sẽ phân tích và đưa ra chẩn đoán trạng thái sức khỏe.



\## 🛠 Phần cứng \& Công nghệ (Hardware \& Tech Stack)

\* \*\*Main Controller:\*\* ESP32 WROOM 32E.

\* \*\*Sensors:\*\* \* MAX30100 (BPM \& SpO2)

&nbsp; \* DS18B20 (Body Temperature)

&nbsp; \* DHT11 (Ambient Temp \& Humidity)

\* \*\*Display:\*\* OLED 1.3 inch (I2C).

\* \*\*Warning System:\*\* Active Buzzer \& LED Driver.

\* \*\*AI Server:\*\* Python, Jupyter Notebook, Scikit-learn (Random Forest).

\* \*\*Design Tools:\*\* KiCad (PCB \& Schematic), Arduino IDE, VS Code.



---



\## 🚀 Quy trình sử dụng (How to Use)



\### 1. Offline Mode

\* Bật công tắc ON/OFF và kiểm tra dung lượng Pin. Các thông số sẽ hiện trực tiếp trên màn hình OLED.



\### 2. Online Mode (Cloud \& AI Monitoring)

1\. \*\*Cấu hình WiFi:\*\* Mở code Arduino, vào file `WiFi.h`. Cập nhật `SSID` và `PASSWORD` của bạn.

2\. \*\*Khởi chạy AI Server:\*\* \* Mở thư mục `AI\_Server` trong VS Code.

&nbsp;  \* Chạy file Python để khởi động Local Host. Copy địa chỉ IP được cung cấp (ví dụ: `http://192.168.x.x:5000`).

3\. \*\*Kết nối Firmware với Server:\*\*

&nbsp;  \* Mở file `POSTGET.cpp` trong Arduino IDE.

&nbsp;  \* Cập nhật dòng: `const char\* AI\_IP\_Server = "http://YOUR\_IP\_HERE:5000/update";`

4\. \*\*Nạp Code:\*\* Biên dịch và nạp code (Compile \& Upload) vào Kit ESP32.

5\. \*\*Giám sát:\*\* Truy cập địa chỉ IP Webserver của ESP32 để theo dõi dữ liệu real-time.



---



\## 📂 Cấu trúc thư mục (Folder Structure)

\* `/Hardware`: Sơ đồ nguyên lý và thiết kế mạch in (PCB).

\* `/Firmware`: Mã nguồn cho ESP32.

\* `/AI\_Server`: Model AI và script xử lý server.



