#include "OLED13.h"


#define SH110X_SCK_PIN 26
#define SH110X_SDA_PIN 27

// Khởi tạo display
Adafruit_SH1106G display(128, 64, &Wire1, -1);

const unsigned char PROGMEM wifi_icon8_strong[] = {
  // mảng byte tĩnh
  0b00000000,  // Hàng 0 (trên cùng)
  0b00000000,  // Hàng 1
  0b01111110,  // Hàng 2
  0b10000001,  // Hàng 3
  0b00111100,  // Hàng 4
  0b01000010,  // Hàng 5
  0b00011000,  // Hàng 6
  0b00001000   // Hàng 7 (dưới cùng)
};
const unsigned char PROGMEM wifi_icon8_medium[] = {
  0b00000000,  // Hàng 0 (trên cùng)
  0b00000000,  // Hàng 1
  0b00000000,  // Hàng 2
  0b0000000,   // Hàng 3
  0b00111100,  // Hàng 4
  0b01000010,  // Hàng 5
  0b00011000,  // Hàng 6
  0b00001000   // Hàng 7 (dưới cùng)
};
const unsigned char PROGMEM wifi_icon8_weak[] = {
  0b00000000,  // Hàng 0 (trên cùng)
  0b00000000,  // Hàng 1
  0b00000000,  // Hàng 2
  0b00000000,  // Hàng 3
  0b00000000,  // Hàng 4
  0b00000000,  // Hàng 5
  0b00011000,  // Hàng 6
  0b00001000   // Hàng 7 (dưới cùng)
};
void SH110X_begin() {
  // Khởi tạo I2C với chân tùy chỉnh (SDA trước, SCL sau)
  Wire1.begin(SH110X_SDA_PIN, SH110X_SCK_PIN);
  if (!display.begin(0x3C, true)) {
    while (1)
      ;
  } else {
    Serial.println("OLED is on the line");
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 20);  // Đặt con trỏ về đầu dòng (0,0)
  display.println("OLED Init Done!");
  Serial.println("OLED Init Done!");
  display.display();
}

void SH110X_display(float heartRate, float spo2, float roomTemp, float humidity, float bodyTemp, int RSSI_quality, float ROUTER_distance, String Date_Time) {
  display.clearDisplay();
  display.setTextSize(1);  // Kích thước font nhỏ

  // Chiều cao của một dòng chữ với setTextSize(1) là 8 pixel.
  // Dòng 1: HeartRate (Y=0)
  display.setCursor(0, 0);
  display.print("HeartRate: ");
  display.print(heartRate, 1);
  display.println(" bpm");  // println tự động xuống dòng trong bộ đệm nhưng chúng ta sẽ ghi đè vị trí con trỏ

  // Dòng 2: SPO2 (Y=10)
  display.setCursor(0, 10);
  display.print("SPO2: ");
  display.print(spo2, 1);
  display.println("%");

  // Dòng 3: Room Temp (Y=20)
  display.setCursor(0, 20);
  display.print("Room Temp: ");
  display.print(roomTemp, 1);
  display.println("C");

  // Dòng 4: Humidity (Y=30)
  display.setCursor(0, 30);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println("%");

  // Dòng 5: Body Temp (Y=40)
  display.setCursor(0, 40);
  display.print("Body Temp: ");
  display.print(bodyTemp, 1);
  display.println("C");

  //Dòng 6: Display WiFi:
  int y_pos = 50;
  display.setCursor(0, y_pos);
  display.setTextSize(1);


  if (WiFi.status() == WL_CONNECTED) {
    if (RSSI_quality >= 80) {
      display.drawBitmap(0, y_pos, wifi_icon8_strong, 8, 8, 1);
    } else if (RSSI_quality < 80 && RSSI_quality > 70) {
      display.drawBitmap(0, y_pos, wifi_icon8_medium, 8, 8, 1);
    } else {
      display.drawBitmap(0, y_pos, wifi_icon8_weak, 8, 8, 1);
    }
    int data_x_start =  8 + 1;
    display.setCursor(data_x_start, y_pos);

    display.print(":");
    display.print(RSSI_quality);
    display.print("% ");
    display.print("d:");
    display.print(ROUTER_distance, 1);
    display.println("m");
  } else {
    display.drawBitmap(0, y_pos, wifi_icon8_strong, 8, 8, 1);
    int data_x_start =  8 + 3;
    display.setCursor(data_x_start, y_pos);
    display.println(": not connected!");
  }

  // hiển thị giờ
  display.setCursor(80, 56);
  display.print(Date_Time);


  display.display();  // Cập nhật màn hình
}
