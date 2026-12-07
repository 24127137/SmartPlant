# ESP32 irrigation project

Arduino IDE tabs in [`esp32_mqtt/`](esp32_mqtt/):

- `esp32_mqtt.ino`: shared configuration, state, `setup()` and `loop()`.
- `irrigation_sensors.ino`: sensor sampling, water-level protection and automatic watering.
- `irrigation_control.ino`: RGB LED, pump and event control.
- `mqtt_communication.ino`: MQTT topics, telemetry/history publishing and incoming commands.
- `serial_debug.ino`: optional serial test commands (`1`, `0`, `R`).

Open [`esp32_mqtt/esp32_mqtt.ino`](esp32_mqtt/esp32_mqtt.ino) in Arduino IDE. Install the ESP32 board package and **PubSubClient** library, then configure the Wi-Fi credentials and broker LAN IP in the main tab.

The firmware uses `irrigation/group3-demo/telemetry`, `/history`, `/event`, `/led/set`, `/led/state`, `/pump/state`, and `/status`. The `#` subscription in the existing Node-RED flow receives these topics. The broker host in the flow is `localhost`; the ESP32 must use the broker computer's LAN IP instead of `localhost`.

The existing `node-red-mqtt/flows.json` was intentionally not changed. Its MQTT-out node sends the `check` command on topic `topic`, which the firmware handles by publishing telemetry. Other missing or mismatched flow connections are listed in the chat response.
