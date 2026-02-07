from flask import Flask, request, jsonify # công cụ để làm web (nhận/gửi dữ liệu)
import joblib # import công cụ mở khóa tệp pkl
import pandas as pd # công cụ xử lý bảng dữ liệu (vd: excel)
import numpy as np # công cụ xử lý tính toán
from datetime import datetime # công cụ xem real-time hệ thống

import os

app = Flask(__name__) # app-application: ứng dungh web - tòa nhà văn phòng

# BƯỚC A:
# Lấy đường dẫn của chính file app.py hiện tại

base_dir = os.path.dirname(os.path.abspath(__file__))

try:
   # Kết hợp đường dẫn thư mục với tên file mô hình
    model_health = joblib.load(os.path.join(base_dir, 'models', 'model_health.pkl'))
    le_health = joblib.load(os.path.join(base_dir, 'models', 'le_health.pkl'))

    # Làm tương tự cho model_diag và model_env ...
    model_diag = joblib.load(os.path.join(base_dir, 'models', 'model_diag.pkl'))
    le_diag = joblib.load(os.path.join(base_dir, 'models', 'le_diag.pkl'))
    
    model_env = joblib.load(os.path.join(base_dir, 'models', 'model_env.pkl'))
    le_env = joblib.load(os.path.join(base_dir, 'models', 'le_env.pkl'))

    print("--- SUCCESS: AI Models loaded successfully! ---")

except Exception as e:
    print(f"Error loading models: {e}")
    exit()


# BƯỚC B: TẠO CỔNG TIẾP NHẬN DỮ LIỆU (END-POINT)
@app.route('/update', methods=['POST'])
# /update: Đây là địa chỉ URL. Khi ESP32 gửi dữ liệu, nó sẽ gửi tới: http://địa_chỉ_IP_máy_tính:5000/update.
# methods=['POST']: Nghĩa là cổng này chỉ nhận "thư" gửi đến (có dữ liệu bên trong), chứ không phải để người ta vào xem như trang web bình thường (GET).
def update_data():
    try:
        # 1. Nhận gói tin JSON từ ESP32
        data = request.get_json()

        # bóc tách các thôn số thô
        hr = float(data.get('hr'))
        spo2 = float(data.get('spo2'))
        body_temp = float(data.get('body_temp'))
        amb_temp = float(data.get('room_temp'))
        humidity = float(data.get('humidity'))
        # 2. Tiền xử lý (Feature Engineering) - Phải giống hệt lúc huấn luyện
        bpm_temp_ratio = round(hr / body_temp, 1)
        # Tính Heat Index đơn giản
        e = (6.112 * 10**(7.5 * amb_temp / (237.7 + amb_temp)) * (humidity / 100))
        heat_index = (amb_temp + 0.5555 * (e - 10.0))
        
        spo2_warning = 1 if spo2 < 94 else 0

        # 3. Tạo DataFrame cho mô hình
        input_df = pd.DataFrame([[amb_temp, humidity, body_temp, hr, spo2, 
                                 bpm_temp_ratio, heat_index, spo2_warning]], 
                                columns=['Ambient_Temp','Humidity','Body_Temp','Heart_Rate','SPO2',
                                         'BPM_Temp_Ratio','Heat_Index','SPO2_Warning'])
        # 4.  AI thực hiện dự đoán
        pred_code_health = model_health.predict(input_df)[0]
        health_status = le_health.inverse_transform([pred_code_health])[0]

        pred_code_diag = model_diag.predict(input_df)[0]
        diag_status = le_diag.inverse_transform([pred_code_diag])[0]

        pred_code_env = model_env.predict(input_df)[0]
        env_status = le_env.inverse_transform([pred_code_env])[0]


        # 5. Log ra màn hình để theo dõi
        print(f"[{datetime.now().strftime('%H:%M:%S')}]")
        print(f"Received: HR:{hr} | SpO2:{spo2} | | Body_Temp: {body_temp} | Ambient_Temp: {amb_temp} | humidity: {humidity}")
        print(f"Health Result: {health_status}")
        print(f"Diagnosis Result: {diag_status}")
        print(f"Environment Result: {env_status}")

        # 6. Trả kết quả về cho ESP32 hoặc Web Frontend

        return jsonify({
            "status": "success",
            "health_prediction": health_status,
            "diagnosis_prediction": diag_status,
            "environment_prediction": env_status,
            "received": data
        })
    
    except Exception as e:
        return jsonify({"status": "error", "message": str(e)}), 400


# BƯỚC C: CHẠY SERVER

if __name__ == '__main__':
    # host='0.0.0.0' để cho phép ESP32 truy cập qua địa chỉ IP máy tính
    app.run(host='0.0.0.0', port=5000, debug=True, use_reloader = False)
#app.run(), Python sẽ rơi vào một vòng lặp vô tận. Nó không làm gì cả, nó chỉ "đứng ở cửa" (Cổng 5000) và lắng nghe.
# Chiếc chuông cửa (@app.route): Dòng @app.route('/update', methods=['POST']) 
# giống như việc dán một cái nhãn lên chuông cửa. Nó bảo với Flask rằng: "Nếu có ai gõ cửa địa chỉ /update và gửi kèm một bức thư (POST), thì hãy ngay lập tức gọi ông update_data() ra tiếp khách".

#2. Luồng chạy thực tế sẽ diễn ra như thế này:
#Bước 1 (Máy tính): Chạy python app.py. Các model AI được nạp vào RAM. Server bắt đầu đứng đợi.

#Bước 2 (ESP32): ESP32 đo được nhịp tim là 80. Nó gói con số 80 đó vào một gói tin JSON.

#Bước 3 (Mạng Wi-Fi): ESP32 gửi gói tin đó tới địa chỉ http://192.168.1.234:5000/update.

#Bước 4 (Kích hoạt): Flask nhận thấy có gói tin gửi vào đúng chỗ /update. Lúc này, Flask mới tự động gọi hàm update_data().

#Bước 5 (Xử lý): Hàm update_data() chạy, lấy số 80 ra, đưa vào AI, lấy kết quả "Normal" rồi gửi ngược lại cho ESP32.