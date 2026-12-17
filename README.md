# ESP32 irrigation project

Arduino IDE tabs in [`esp32_mqtt/`](esp32_mqtt/):
Get mqtt_server: 
run:

```bash
hostname -I
```
paste the first ip to MQTT_SERVER

- `esp32_mqtt.ino`: shared configuration, state, `setup()` and `loop()`.
- `irrigation_sensors.ino`: sensor sampling, water-level protection and automatic watering.
- `irrigation_control.ino`: RGB LED, pump and event control.
- `mqtt_communication.ino`: MQTT topics, telemetry/history publishing and incoming commands.
- `serial_debug.ino`: optional LED serial test commands (`1`, `0`). The pump stops automatically after at most 30 seconds and waits for soil moisture to recover before another cycle.

Open [`esp32_mqtt/esp32_mqtt.ino`](esp32_mqtt/esp32_mqtt.ino) in Arduino IDE. Install the ESP32 board package and **PubSubClient** library, then configure the Wi-Fi credentials and broker LAN IP in the main tab.

See [MQTT topics](node-red-mqtt/MQTT_TOPICS.md) for the firmware and Node-RED topic names. The broker host in the flow is `localhost`; the ESP32 must use the broker computer's LAN IP instead of `localhost`.

The Node-RED flow provides LED ON/OFF controls, logs soil moisture every 10 seconds for demos, and displays the latest 10 minutes on the Moist history chart. Set the flow's `GROUP3_USER_ID` and database credentials before deploying.
