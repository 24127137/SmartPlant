
// F02
void setLED(bool enabled) {
  ledEnabled = enabled;

  digitalWrite(LED_R, enabled ? LED_ON : LED_OFF);
  digitalWrite(LED_G, enabled ? LED_ON : LED_OFF);
  digitalWrite(LED_B, enabled ? LED_ON : LED_OFF);

  publishMessage(TOPIC_LED_STATE, enabled ? "ON" : "OFF", true);
}

// F03
void setRELAY(bool enabled) {
  if (RELAYRunning == enabled) {
    return;
  }

  RELAYRunning = enabled;
  digitalWrite(RELAY_PIN, enabled ? RELAY_ON : RELAY_OFF);

  if (enabled) {
    RELAYStartedAt = millis();
  }

  publishMessage(TOPIC_RELAY, enabled ? "ON" : "OFF", true);
}

//TODO:  Chỉ gửi thông báo **1 lần duy nhất** khi trạng thái chuyển từ bình thường sang thiếu nước, và chỉ reset cờ khi đất đã ẩm trở lại.
void sendEvent(const char *event, const char *message) {
  char payload[384];
  snprintf(
    payload,
    sizeof(payload),
    "{\"event\":\"%s\",\"message\":\"%s\",\"water\":%d,\"soil\":%d}",
    event,
    message,
    waterLevel,
    soilMoisture
  );
  publishMessage(TOPIC_EVENT, payload);
}
