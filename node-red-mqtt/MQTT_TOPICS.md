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

Node-RED đọc trường `water` từ JSON trên `water/level`. Gửi `CHECK` qua `water/get` để ESP32 gửi lại JSON này. Trạng thái bơm `ON`/`OFF` nằm trên `relay/state`. Topic cũ `plant/+/tank` vẫn được nhận cho thiết bị đời trước.
