#include <WiFi.h>
#include <PubSubClient.h>

// Set these to the Wi-Fi network and the broker host reachable by the ESP32.
const char *WIFI_SSID = "YOUR_WIFI_SSID";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char *MQTT_SERVER = "192.168.1.100";
const uint16_t MQTT_PORT = 1883;

#define WATER_PIN 1
#define SOIL_PIN 2
#define PUMP_PIN 4
#define LED_R 5
#define LED_G 6
#define LED_B 7

const int PUMP_ON = LOW;
const int PUMP_OFF = HIGH;
const int LED_ON = HIGH;
const int LED_OFF = LOW;

const int WATER_MIN = 20;
const int WATER_RECOVER = 25;
const int SOIL_MIN = 30;
const int SOIL_MAX = 60;

const unsigned long MAX_PUMP_TIME = 30000UL;
const unsigned long HISTORY_INTERVAL = 10000UL;
const unsigned long TELEMETRY_INTERVAL = 2000UL;
const unsigned long SENSOR_INTERVAL = 200UL;
const unsigned long RECONNECT_INTERVAL = 5000UL;

#define BASE_TOPIC "irrigation/group3-demo"

const char *TOPIC_TELEMETRY = BASE_TOPIC "/telemetry";
const char *TOPIC_HISTORY = BASE_TOPIC "/history";
const char *TOPIC_EVENT = BASE_TOPIC "/event";
const char *TOPIC_LED_SET = BASE_TOPIC "/led/set";
const char *TOPIC_LED_STATE = BASE_TOPIC "/led/state";
const char *TOPIC_PUMP = BASE_TOPIC "/pump/state";
const char *TOPIC_STATUS = BASE_TOPIC "/status";

// flows.json has an MQTT-out node with an empty topic. Its upstream button
// sets msg.topic to "topic" and sends "check".
const char *TOPIC_FLOW_CHECK = "topic";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

int waterLevel = 0;
int soilMoisture = 0;

bool pumpRunning = false;
bool ledEnabled = false;
bool waterAlarm = false;
bool dryAlarm = false;
bool pumpFault = false;

unsigned long pumpStartedAt = 0;
unsigned long lastSensor = 0;
unsigned long lastTelemetry = 0;
unsigned long lastHistory = 0;
unsigned long lastReconnect = 0;

bool publishMessage(const char *topic, const char *payload, bool retained = false);
void readSensors();
void setLED(bool enabled);
void sendEvent(const char *event, const char *message);
void setPump(bool enabled);
void checkWaterLevel();
void automaticWatering();
void publishTelemetry();
void publishHistory();
void mqttCallback(char *topic, byte *payload, unsigned int length);
void maintainConnection();
void handleSerial();

void setup() {
  Serial.begin(115200);

  pinMode(WATER_PIN, INPUT);
  pinMode(SOIL_PIN, INPUT);

  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, PUMP_OFF);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  analogReadResolution(12);
  setLED(false);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setBufferSize(512);
  mqtt.setSocketTimeout(1);
  mqtt.setKeepAlive(15);

  readSensors();
  checkWaterLevel();

  Serial.println("============================");
  Serial.println("SMART IRRIGATION SYSTEM");
  Serial.println("MQTT topics: irrigation/group3-demo");
  Serial.println("============================");
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSensor >= SENSOR_INTERVAL) {
    lastSensor = now;
    readSensors();
    checkWaterLevel();
    automaticWatering();
  }

  handleSerial();

  if (now - lastTelemetry >= TELEMETRY_INTERVAL) {
    lastTelemetry = now;
    publishTelemetry();
  }

  if (now - lastHistory >= HISTORY_INTERVAL) {
    lastHistory = now;
    publishHistory();
  }

  if (!pumpRunning || mqtt.connected()) {
    maintainConnection();
  }

  delay(10);
}
