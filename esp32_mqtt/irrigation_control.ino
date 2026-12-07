void setLED(bool enabled) {
  ledEnabled = enabled;

  digitalWrite(LED_R, enabled ? LED_ON : LED_OFF);
  digitalWrite(LED_G, enabled ? LED_ON : LED_OFF);
  digitalWrite(LED_B, enabled ? LED_ON : LED_OFF);

  publishMessage(TOPIC_LED_STATE, enabled ? "ON" : "OFF", true);
}

void setPump(bool enabled) {
  if (pumpRunning == enabled) {
    return;
  }

  pumpRunning = enabled;
  digitalWrite(PUMP_PIN, enabled ? PUMP_ON : PUMP_OFF);

  if (enabled) {
    pumpStartedAt = millis();
  }

  publishMessage(TOPIC_PUMP, enabled ? "ON" : "OFF", true);
}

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
