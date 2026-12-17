void handleSerial() {
  while (Serial.available()) {
    const char command = Serial.read();

    if (command == '1') {
      setLED(true);
    } else if (command == '0') {
      setLED(false);
    }
  }
}
