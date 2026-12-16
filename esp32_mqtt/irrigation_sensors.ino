
//Doc pin 8 lần tính trung bình tránh nhiễu
int readADC(int pin) {
  long total = 0;
  for (int i = 0; i < 8; i++) {
    total += analogRead(pin);
  }
  return total / 8;
}

//map giá trị
int mapSensorPercent(int raw, int rawAtZeroPercent, int rawAtHundredPercent) {
  return constrain(map(raw, rawAtZeroPercent, rawAtHundredPercent, 0, 100), 0, 100);
}

//đọc ensore mực nước độ ẩm
void readSensors() {
  const int waterRaw = readADC(WATER_PIN);
  const int soilRaw = readADC(SOIL_PIN);

  waterLevel = mapSensorPercent(waterRaw, WATER_EMPTY_ADC, WATER_FULL_ADC);
  soilMoisture = mapSensorPercent(soilRaw, SOIL_DRY_ADC, SOIL_WET_ADC);
}

//ktra mực nước, hết thì k tưới được
void checkWaterLevel() {
  if (waterLevel < WATER_MIN) {
    const bool wasRunning = RELAYRunning;
    setRELAY(false);

    if (!waterAlarm) {
      waterAlarm = true;
      sendEvent("water_low", "Binh nuoc gan het");
    }

    if (wasRunning) {
      sendEvent("watering_aborted", "Dung tuoi do binh nuoc gan het");
    }
  } else if (waterAlarm && waterLevel >= WATER_RECOVER) {
    waterAlarm = false;
    sendEvent("water_refilled", "Da bo sung nuoc");
  }
}

//F03
void automaticWatering() {
  if (soilMoisture < SOIL_MIN && !dryAlarm) {
    dryAlarm = true;
    sendEvent("soil_dry", "Cay dang thieu nuoc");
  }

  if (soilMoisture >= SOIL_MAX) {
    dryAlarm = false;
  }

  if (waterAlarm || RELAYFault) {
    setRELAY(false);
    return;
  }

  if (RELAYRunning) {
    if (soilMoisture >= SOIL_MAX) {
      setRELAY(false);
      sendEvent("watering_success", "Tuoi nuoc thanh cong");
      return;
    }

    if (millis() - RELAYStartedAt >= MAX_RELAY_TIME) {
      setRELAY(false);
      RELAYFault = true;
      sendEvent("relay_timeout", "Tuoi qua thoi gian cho phep");
      return;
    }
  } else if (soilMoisture < SOIL_MIN) {
    setRELAY(true);
    sendEvent("watering_started", "Bat dau tuoi tu dong");
  }
}
