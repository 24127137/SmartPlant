void handleSerial() {
  while (Serial.available()) {
    const char command = Serial.read();

    if (command == '1') {
      setLED(true);
    } else if (command == '0') {
      setLED(false);
    } else if ((command == 'R' || command == 'r') &&
               !waterAlarm && !RELAYRunning) {
      RELAYFault = false;
      Serial.println("Relay fault cleared");
    }
  }
}
