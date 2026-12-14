#include <WiFi.h>
#include <PubSubClient.h>

// Set these to the Wi-Fi network and the broker host reachable by the ESP32.
const char *WIFI_SSID = "YOUR_WIFI_SSID";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char *MQTT_SERVER = "192.168.1.100";
const uint16_t MQTT_PORT = 1883;


#define SOIL_PIN 34
#define WATER_PIN 35
#define RELAY_PIN 32

#define LED_R 25
#define LED_G 26
#define LED_B 27

const int SOIL_DRY_ADC = 3400;
const int SOIL_WET_ADC = 900;
const int WATER_EMPTY_ADC = 200;
const int WATER_FULL_ADC = 2400;

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;
const int LED_ON = HIGH;
const int LED_OFF = LOW;

const int WATER_MIN = 20;
const int WATER_RECOVER = 25;
const int SOIL_MIN = 30;
const int SOIL_MAX = 60;

const unsigned long MAX_RELAY_TIME = 30000UL;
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
const char *TOPIC_RELAY = BASE_TOPIC "/RELAY/state";
const char *TOPIC_STATUS = BASE_TOPIC "/status";

// flows.json has an MQTT-out node with an empty topic. Its upstream button
// sets msg.topic to "topic" and sends "check".
const char *TOPIC_FLOW_CHECK = "topic";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

int waterLevel = 0;
int soilMoisture = 0;

bool RELAYRunning = false;
bool ledEnabled = false;
bool waterAlarm = false;
bool dryAlarm = false;
bool RELAYFault = false;

unsigned long RELAYStartedAt = 0;
unsigned long lastSensor = 0;
unsigned long lastTelemetry = 0;
unsigned long lastHistory = 0;
unsigned long lastReconnect = 0;

bool publishMessage(const char *topic, const char *payload, bool retained = false);
void readSensors();
void setLED(bool enabled);
void sendEvent(const char *event, const char *message);
void setRELAY(bool enabled);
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

  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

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

  if (!RELAYRunning || mqtt.connected()) {
    maintainConnection();
  }

  delay(10);
}
