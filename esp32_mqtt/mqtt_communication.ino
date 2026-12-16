bool publishMessage(const char *topic, const char *payload, bool retained) {
  Serial.printf("[%s] %s\n", topic, payload);
  return mqtt.connected() && mqtt.publish(topic, payload, retained);
}

void publishTelemetry() {
  char payload[256];
  snprintf(
    payload,
    sizeof(payload),
    "{\"water\":%d,\"soil\":%d,\"relay\":%s,\"led\":%s,"
    "\"water_alarm\":%s,\"relay_fault\":%s}",
    waterLevel,
    soilMoisture,
    RELAYRunning ? "true" : "false",
    ledEnabled ? "true" : "false",
    waterAlarm ? "true" : "false",
    RELAYFault ? "true" : "false"
  );
  publishMessage(TOPIC_TELEMETRY, payload, true);
}

void publishHistory() {
  char payload[128];
  snprintf(payload, sizeof(payload), "{\"soil\":%d,\"water\":%d}", soilMoisture, waterLevel);
  publishMessage(TOPIC_HISTORY, payload);
}

void mqttCallback(char *topic, byte *payload, unsigned int length) {
  String message;
  message.reserve(length);
  for (unsigned int i = 0; i < length; i++) {
    message += static_cast<char>(payload[i]);
  }
  message.trim();
  message.toUpperCase();

  if (strcmp(topic, TOPIC_LED_SET) == 0) {
    if (message == "ON" || message == "1") {
      setLED(true);
    } else if (message == "OFF" || message == "0") {
      setLED(false);
    }
  } else if (strcmp(topic, TOPIC_FLOW_CHECK) == 0 && message == "CHECK") {
    publishTelemetry();
  }
}

void maintainConnection() {
  if (mqtt.connected() && WiFi.status() == WL_CONNECTED) {
    mqtt.loop();
    return;
  }

  // Nếu mất WiFi: chờ 10 giây mới gọi lại để tránh đè lên tiến trình đang kết nối
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastReconnect >= 10000UL) {
      lastReconnect = millis();
      Serial.println("Reconnecting WiFi...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    return;
  }

  // Khi đã có WiFi (WL_CONNECTED), thử kết nối MQTT mỗi 5 giây
  if (millis() - lastReconnect < RECONNECT_INTERVAL) {
    return;
  }
  lastReconnect = millis();

  char clientId[40];
  snprintf(clientId, sizeof(clientId), "irrigation-%llX",
           static_cast<unsigned long long>(ESP.getEfuseMac()));

  const bool connected = mqtt.connect(
    clientId,
    TOPIC_STATUS,
    0,
    true,
    "offline"
  );

  if (!connected) {
    Serial.printf("MQTT connection failed, state=%d\n", mqtt.state());
    return;
  }

  Serial.println("MQTT connected");
  mqtt.subscribe(TOPIC_LED_SET);
  mqtt.subscribe(TOPIC_FLOW_CHECK);
  publishMessage(TOPIC_STATUS, "online", true);
  publishMessage(TOPIC_LED_STATE, ledEnabled ? "ON" : "OFF", true);
  publishMessage(TOPIC_RELAY, RELAYRunning ? "ON" : "OFF", true);
  publishTelemetry();
}
