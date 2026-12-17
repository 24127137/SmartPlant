# Đối chiếu topic MQTT

Topic cũ có tiền tố `irrigation/group3-demo/`. Cột bên phải là tên mới đầy đủ. Không thêm topic, không đổi payload.

| Đuôi cũ | Topic mới |
|---|---|
| `telemetry` | `water/level` |
| `history` | `soil/history` |
| `event` | `event` |
| `led/set` | `led/set` |
| `led/state` | `led/state` |
| `pump/state` | `relay/state` |
| `status` | `status` |
| `telemetry/get` | `water/get` |

Node-RED đọc trường `water` từ JSON trên `water/level`. Gửi `CHECK` qua `water/get` để ESP32 gửi lại JSON này. Trạng thái bơm `ON`/`OFF` nằm trên `relay/state`. Flow không còn đăng ký topic cũ `plant/+/tank`.

Trong bản demo, Node-RED lưu `soil/history` vào `moisture_log` mỗi 10 giây và biểu đồ đọc 10 phút gần nhất. `led/set` gửi `ON`/`OFF` với retain; khi ESP32 kết nối lại, broker có thể phát lại lệnh LED cuối cùng. Trạng thái `water/level`, `led/state`, `relay/state`, `status` được firmware publish với retain; `soil/history` và `event` không retain để tránh xử lý lại sự kiện cũ.
