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

## Luồng hoạt động chi tiết

Các luồng dưới đây mô tả thứ tự gọi hàm và dữ liệu đi qua từng component.

### Luồng khởi động

```text
setup()
  -> setup Serial và GPIO
  -> setLED(false)
  -> WiFi.begin()
  -> mqtt.setServer() -> mqtt.setCallback(mqttCallback)
  -> readSensors()
  -> checkWaterLevel()
```

- `setup()` không gọi kết nối MQTT trực tiếp. Việc kết nối được thực hiện bởi `maintainConnection()` trong `loop()`.
- Sau khi đọc và kiểm tra cảm biến lần đầu, hệ thống vào vòng lặp điều phối.

### Luồng xử lý vòng lặp chính

```text
loop()
  -> enforceRelayTimeout()
  -> [mỗi 200 ms] readSensors()
                    -> checkWaterLevel()
                    -> automaticWatering()
  -> [mỗi 2 giây] publishTelemetry()
  -> [mỗi 10 giây] publishHistory()
  -> maintainConnection()
  -> delay(10 ms)
```

Luồng này luôn gọi `maintainConnection()` nên MQTT tiếp tục reconnect ngay cả khi relay máy bơm đang bật.

### Luồng đọc cảm biến và tưới tự động

```text
readSensors()
  -> readADC(WATER_PIN) -> mapSensorPercent(...) -> waterLevel
  -> readADC(SOIL_PIN)  -> mapSensorPercent(...) -> soilMoisture

checkWaterLevel()
  -> waterLevel < WATER_MIN:
       -> setRELAY(false)
       -> sendEvent("water_low", ...)
       -> sendEvent("watering_aborted", ...) nếu máy bơm đang chạy
     waterLevel >= WATER_RECOVER và waterAlarm đang bật:
       -> waterAlarm = false
       -> sendEvent("water_refilled", ...)

automaticWatering()
  -> cập nhật trạng thái relayFault/dryAlarm
  -> setRELAY(true/false)
  -> sendEvent("soil_dry", ...)
  -> sendEvent("watering_started", ...)
  -> sendEvent("watering_success", ...)
```

- `readADC(pin)` đọc ADC 8 lần và lấy giá trị trung bình để giảm nhiễu.
- `mapSensorPercent(...)` chuyển ADC sang phần trăm và giới hạn trong 0–100%.
- `enforceRelayTimeout()` chạy trong `loop()`; nếu relay chạy quá `MAX_RELAY_TIME`, nó gọi `setRELAY(false)` và `sendEvent("relay_timeout", ...)`.

### Luồng điều khiển LED

```text
MQTT led/set
  -> mqttCallback(topic, payload, length)
  -> chuẩn hóa payload thành chữ hoa
  -> topic == led/set
       -> ON hoặc 1: setLED(true)
       -> OFF hoặc 0: setLED(false)

setLED(enabled)
  -> cập nhật ledEnabled
  -> điều khiển 3 chân LED_RGB
  -> publishMessage("led/state", "ON"/"OFF", retained=true)
```

- ESP32 nhận lệnh từ Node-RED trên topic `led/set`.
- Sau khi đổi trạng thái hoặc khởi động lại kết nối MQTT, ESP32 publish trạng thái hiện tại lên `led/state`.

### Luồng gửi telemetry và lịch sử

```text
publishTelemetry()
  -> đọc waterLevel, soilMoisture, RELAYRunning,
     ledEnabled, waterAlarm, RELAYFault
  -> tạo JSON
  -> publishMessage("plant/telemetry", payload, retained=true)

publishHistory()
  -> lấy soilMoisture
  -> tạo JSON {"soil":<gia_tri>}
  -> publishMessage("soil/history", payload, retained=false)
```

- `publishTelemetry()` được gọi mỗi 2 giây.
- `publishHistory()` được gọi mỗi 10 giây.
- `publishMessage(topic, payload, retained)` chỉ publish khi MQTT đã kết nối; hàm luôn ghi topic/payload ra Serial và trả về kết quả publish.

### Luồng gửi sự kiện

```text
checkWaterLevel() hoặc automaticWatering() hoặc enforceRelayTimeout()
  -> sendEvent(event, message)
  -> tạo JSON {event, message, water, soil}
  -> publishMessage("event", payload, retained=false)
```

Các luồng sự kiện chính:

- Mực nước thấp: `water_low`
- Máy bơm bị dừng do thiếu nước: `watering_aborted`
- Nước được bổ sung: `water_refilled`
- Relay chạy quá thời gian: `relay_timeout`
- Đất khô: `soil_dry`
- Bắt đầu tưới: `watering_started`
- Tưới thành công: `watering_success`

### Luồng duy trì kết nối

```text
maintainConnection()
  -> Nếu Wi-Fi/MQTT đã kết nối:
       -> mqtt.loop()
  -> Nếu Wi-Fi mất kết nối:
       -> chờ 10 giây
       -> WiFi.begin(WIFI_SSID, WIFI_PASSWORD)
  -> Nếu Wi-Fi đã kết nối nhưng MQTT chưa kết nối:
       -> chờ RECONNECT_INTERVAL
       -> mqtt.connect(clientId)
       -> nếu thành công:
            -> mqtt.subscribe("led/set")
            -> publish led/state
            -> publishTelemetry()
```

- `mqtt.loop()` phải được gọi định kỳ để nhận lệnh callback và duy trì session MQTT.
- Sau reconnect MQTT thành công, hệ thống đăng ký lại `led/set`, publish trạng thái LED và gửi telemetry lần đầu để đồng bộ trạng thái.
- Nếu subscribe thất bại, firmware ghi log `MQTT subscribe failed`; nếu không có kết nối, các hàm publish sẽ trả về `false`.

## Cài đặt và chạy

1. Mở [`esp32_mqtt/esp32_mqtt.ino`](esp32_mqtt/esp32_mqtt.ino) trong Arduino IDE.
2. Cài ESP32 board package và thư viện **PubSubClient**.
3. Cấu hình Wi-Fi và địa chỉ IP LAN của MQTT broker trong `esp32_mqtt.ino`. Có thể dùng `hostname -I` trên máy chạy broker để xem địa chỉ IP.
4. Nạp chương trình lên ESP32.

Xem [MQTT topics](MQTT_TOPICS.md) để biết các topic được dùng trong firmware và Node-RED. Trong cấu hình flow, broker host là `localhost`; ESP32 cần dùng IP LAN của máy chạy broker thay cho `localhost`.

Flow Node-RED cung cấp điều khiển LED, lưu lịch sử độ ẩm đất mỗi 10 giây và hiển thị 10 phút dữ liệu gần nhất trên biểu đồ Moist history. Cấu hình `GROUP3_USER_ID` và thông tin cơ sở dữ liệu trước khi triển khai flow.
