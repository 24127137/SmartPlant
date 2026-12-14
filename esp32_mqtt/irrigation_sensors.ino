int readADC(int pin) {
  long total = 0;
  for (int i = 0; i < 8; i++) {
    total += analogRead(pin);
  }
  return total / 8;
}

int mapSensorPercent(int raw, int rawAtZeroPercent, int rawAtHundredPercent) {
  return constrain(map(raw, rawAtZeroPercent, rawAtHundredPercent, 0, 100), 0, 100);
}

void readSensors() {
  const int waterRaw = readADC(WATER_PIN);
  const int soilRaw = readADC(SOIL_PIN);

  waterLevel = mapSensorPercent(waterRaw, WATER_EMPTY_ADC, WATER_FULL_ADC);
  soilMoisture = mapSensorPercent(soilRaw, SOIL_DRY_ADC, SOIL_WET_ADC);
}

void checkWaterLevel() {
  if (waterLevel < WATER_MIN) {
    const bool wasRunning = pumpRunning;
    setPump(false);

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

void automaticWatering() {
  if (soilMoisture < SOIL_MIN && !dryAlarm) {
    dryAlarm = true;
    sendEvent("soil_dry", "Cay dang thieu nuoc");
  }

  if (soilMoisture >= SOIL_MAX) {
    dryAlarm = false;
  }

  if (waterAlarm || pumpFault) {
    setPump(false);
    return;
  }

  if (pumpRunning) {
    if (soilMoisture >= SOIL_MAX) {
      setPump(false);
      sendEvent("watering_success", "Tuoi nuoc thanh cong");
      return;
    }

    if (millis() - pumpStartedAt >= MAX_PUMP_TIME) {
      setPump(false);
      pumpFault = true;
      sendEvent("pump_timeout", "Tuoi qua thoi gian cho phep");
      return;
    }
  } else if (soilMoisture < SOIL_MIN) {
    setPump(true);
    sendEvent("watering_started", "Bat dau tuoi tu dong");
  }
}
