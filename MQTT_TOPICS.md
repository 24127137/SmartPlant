# MQTT topics: ESP32 ↔ Node-RED
Broker Node-RED dùng `localhost`; ESP32 cần địa chỉ LAN của máy chạy broker.

| Topic | Bên gửi → bên nhận | Payload | Chu kỳ / retain |
|---|---|---|---|
| `plant/telemetry` | ESP32 → Node-RED | JSON `{"water":0..100,"soil":0..100,"relay":bool,"led":bool,"water_alarm":bool,"relay_fault":bool}` | Khoảng 2 giây, retained; Node-RED dùng `water` cho gauge/tank_log, `soil` cho đồng hồ Moist level. |
| `soil/history` | ESP32 → Node-RED | JSON chỉ có `{"soil":0..100}` | Khoảng 10 giây, không retained; mỗi bản tin hợp lệ được gửi thẳng đến `moisture_log`. SQL kiểm tra trùng `user_id` và mốc 10 giây trước khi ghi. |
| `event` | ESP32 → Node-RED | JSON gồm `event`, `message`, `water`, `soil` | Khi có sự kiện; không retained. Flow xử lý `soil_dry` và `watering_success` để gọi Pushsafer. |
| `led/set` | Node-RED → ESP32 | Chuỗi `ON`/`OFF` | Lệnh từ dashboard; retained. ESP32 sẽ nhận lại lệnh cuối khi kết nối lại. |
| `led/state` | ESP32 → Node-RED | Chuỗi `ON`/`OFF` | Khi trạng thái đổi và khi kết nối MQTT; retained. |
