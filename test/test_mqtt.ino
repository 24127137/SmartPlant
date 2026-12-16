// #include <WiFi.h> // Dùng <ESP8266WiFi.h> nếu là ESP8266
// #include <PubSubClient.h>

// // 1. Cấu hình WiFi
// const char* ssid = "Nobody";
// const char* password = "bamoo566";

// // 2. Cấu hình MQTT Broker (Dùng chung cho cả Mosquitto và EMQX)
// const char* mqtt_server = "172.23.48.72"; // IP của VPS/Raspberry Pi hoặc tên miền
// const int mqtt_port = 1883;                // Port mặc định
// const char* mqtt_user = "";    // Để "" nếu broker cho phép anonymous
// const char* mqtt_pass = "";    // Để "" nếu broker cho phép anonymous

// WiFiClient espClient;
// PubSubClient client(espClient);

// void setup_wifi() {
//   delay(10);
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//   }
// }

// // Hàm nhận dữ liệu khi có tin nhắn gửi tới topic đã subscribe
// void callback(char* topic, byte* payload, unsigned int length) {
//   String message;
//   for (int i = 0; i < length; i++) {
//     message += (char)payload[i];
//   }
//   Serial.print("Nhan tu topic [");
//   Serial.print(topic);
//   Serial.print("]: ");
//   Serial.println(message);
// }

// void reconnect() {
//   while (!client.connected()) {
//     // Tạo Client ID ngẫu nhiên để tránh bị đá văng nếu trùng ID trên EMQX/Mosquitto
//     String clientId = "ESP32Client-";
//     clientId += String(random(0xffff), HEX);

//     // Kết nối với hoặc không có Username/Password
//     bool connected;
//     if (String(mqtt_user) != "") {
//       connected = client.connect(clientId.c_str(), mqtt_user, mqtt_pass);
//     } else {
//       connected = client.connect(clientId.c_str());
//     }

//     if (connected) {
//       Serial.println("Da ket noi MQTT Broker!");
//       // Đăng ký nhận tin nhắn
//       client.subscribe("thietbi/den/lenh");
//     } else {
//       Serial.print("Loi ket noi, ma loi = ");
//       Serial.print(client.state());
//       Serial.println(" thu lai sau 5 giay...");
//       delay(5000);
//     }
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   setup_wifi();
  
//   client.setServer(mqtt_server, mqtt_port);
//   client.setCallback(callback);
// }

// void loop() {
//   if (!client.connected()) {
//     reconnect();
//   }
//   client.loop();

//   // Ví dụ gửi dữ liệu mỗi 5 giây
//   static unsigned long lastMsg = 0;
//   if (millis() - lastMsg > 5000) {
//     lastMsg = millis();
//     client.publish("thietbi/nhietdo", "28.5");
//     Serial.println("Da thietbi/nhietdo 28.5 den MQTT Broker!");
//   }
// }