# Hệ thống tưới cây ESP32

Dự án dùng ESP32 để đọc cảm biến độ ẩm đất và mực nước, tự động điều khiển máy bơm, và gửi dữ liệu/sự kiện qua MQTT.

## Các tệp chương trình

Các tệp trong [`esp32_mqtt/`](esp32_mqtt/):

- `esp32_mqtt.ino`: cấu hình chân, ngưỡng, biến trạng thái; khởi tạo hệ thống trong `setup()` và điều phối hoạt động trong `loop()`.
- `irrigation_sensors.ino`: đọc cảm biến, kiểm tra mực nước và điều khiển logic tưới tự động.
- `irrigation_control.ino`: điều khiển LED RGB, relay máy bơm và tạo sự kiện.
- `mqtt_communication.ino`: kết nối Wi-Fi/MQTT, gửi telemetry/lịch sử và xử lý lệnh MQTT.

## Chức năng các hàm

### Khởi tạo và vòng lặp

- `setup()`: khởi tạo Serial ở 115200 baud, cấu hình chân GPIO và độ phân giải ADC, tắt LED ban đầu, bắt đầu kết nối Wi-Fi và cấu hình MQTT. Sau đó đọc cảm biến và kiểm tra mực nước lần đầu.
- `loop()`: chạy liên tục các tác vụ:
  - Giới hạn thời gian chạy máy bơm.
  - Mỗi 200 ms đọc cảm biến, kiểm tra mực nước và cập nhật tưới tự động.
  - Mỗi 2 giây gửi telemetry; mỗi 10 giây gửi lịch sử độ ẩm đất.
  - Duy trì kết nối Wi-Fi/MQTT.

### Cảm biến và tưới tự động

- `readADC(pin)`: lấy trung bình 8 lần đọc ADC để giảm nhiễu.
- `mapSensorPercent(raw, rawAtZeroPercent, rawAtHundredPercent)`: chuyển giá trị ADC sang phần trăm và giới hạn kết quả trong khoảng 0–100%.
- `readSensors()`: đọc cảm biến đất và nước, cập nhật `soilMoisture` và `waterLevel`.
- `checkWaterLevel()`: ngắt máy bơm khi mực nước dưới ngưỡng tối thiểu; gửi sự kiện khi nước thấp và khi nước được bổ sung đủ.
- `enforceRelayTimeout()`: ngắt máy bơm nếu chạy quá thời gian tối đa, rồi đánh dấu relayFault.
- `automaticWatering()`: bắt đầu tưới khi đất khô, kết thúc khi đất đủ ẩm, và gửi các sự kiện tương ứng. Sau lỗi chạy quá thời gian, chỉ cho phép tưới lại khi đất đã đủ ẩm.

### Điều khiển thiết bị và sự kiện

- `setLED(enabled)`: bật hoặc tắt các chân LED RGB và gửi trạng thái LED lên topic `led/state`.
- `setRELAY(enabled)`: bật/tắt relay máy bơm; khi bật, ghi lại thời điểm bắt đầu để kiểm soát thời gian chạy.
- `sendEvent(event, message)`: tạo payload JSON gồm tên sự kiện, nội dung, mực nước và độ ẩm đất; gửi lên topic `event`.

### MQTT và ghi log

- `publishMessage(topic, payload, retained)`: in topic và payload lên Serial, sau đó gửi MQTT nếu đang kết nối; trả về kết quả gửi.
- `publishTelemetry()`: gửi mực nước, độ ẩm đất, trạng thái máy bơm, LED và cảnh báo lên `plant/telemetry` dưới dạng retained message.
- `publishHistory()`: gửi độ ẩm đất lên `soil/history`.
- `mqttCallback(topic, payload, length)`: xử lý lệnh MQTT nhận được; topic `led/set` nhận `ON`/`1` để bật LED và `OFF`/`0` để tắt.
- `maintainConnection()`: duy trì kết nối Wi-Fi và MQTT, thử kết nối lại khi cần, đăng ký topic `led/set` sau khi kết nối MQTT thành công.

Serial hiện dùng để hiển thị log; chương trình hiện tại không nhận lệnh bật/tắt LED từ Serial. Mở Serial Monitor ở **115200 baud** để xem log.

## Cài đặt và chạy

1. Mở [`esp32_mqtt/esp32_mqtt.ino`](esp32_mqtt/esp32_mqtt.ino) trong Arduino IDE.
2. Cài ESP32 board package và thư viện **PubSubClient**.
3. Cấu hình Wi-Fi và địa chỉ IP LAN của MQTT broker trong `esp32_mqtt.ino`. Có thể dùng `hostname -I` trên máy chạy broker để xem địa chỉ IP.
4. Nạp chương trình lên ESP32.

Xem [MQTT topics](MQTT_TOPICS.md) để biết các topic được dùng trong firmware và Node-RED. Trong cấu hình flow, broker host là `localhost`; ESP32 cần dùng IP LAN của máy chạy broker thay cho `localhost`.

Flow Node-RED cung cấp điều khiển LED, lưu lịch sử độ ẩm đất mỗi 10 giây và hiển thị 10 phút dữ liệu gần nhất trên biểu đồ Moist history. Cấu hình `GROUP3_USER_ID` và thông tin cơ sở dữ liệu trước khi triển khai flow.
