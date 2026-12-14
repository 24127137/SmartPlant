
// #define RELAY_PIN 32

// // true: Relay kích mức thấp (Active LOW)
// // false: Relay kích mức cao (Active HIGH)
// const bool ACTIVE_LOW = false;

// void setRelay(bool state) {
//     digitalWrite(RELAY_PIN, state ^ ACTIVE_LOW);
// }

// void setup() {
//     Serial.begin(9600);

//     digitalWrite(RELAY_PIN, ACTIVE_LOW ? HIGH : LOW);
//     pinMode(RELAY_PIN, OUTPUT);

//     setRelay(false);
// }

// void loop() {
//     Serial.println("Relay ON");
//     setRelay(true);
//     delay(3000);

//     Serial.println("Relay OFF");
//     setRelay(false);
//     delay(3000);
// }
