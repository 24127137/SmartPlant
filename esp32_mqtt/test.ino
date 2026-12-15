
// #define LED_R 25
// // #define LED_G 26
// // #define LED_B 27

// // false: Cathode chung (GND)
// // true:  Anode chung (3V3)
// const bool COMMON_ANODE = false;

// void setRGB(bool r, bool g, bool b) {
//     digitalWrite(LED_R, r ^ COMMON_ANODE);
//     // digitalWrite(LED_G, g ^ COMMON_ANODE);
//     // digitalWrite(LED_B, b ^ COMMON_ANODE);
// }

// void setup() {
//     Serial.begin(96000);

//     pinMode(LED_R, OUTPUT);
//     // pinMode(LED_G, OUTPUT);
//     // pinMode(LED_B, OUTPUT);

//     setRGB(0, 0, 0);
// }

// void loop() {
//     Serial.println("RED");
//     setRGB(1, 0, 0);
//     delay(1000);

//     // Serial.println("GREEN");
//     // setRGB(0, 1, 0);
//     // delay(1000);

//     // Serial.println("BLUE");
//     // setRGB(0, 0, 1);
//     // delay(1000);

//     // Serial.println("WHITE");
//     // setRGB(1, 1, 1);
//     delay(1000);

//     Serial.println("OFF");
//     setRGB(0, 0, 0);
//     delay(1000);
// }
