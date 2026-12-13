void readPrivate(long *sensor_values) {
  unsigned char i, j;
  for (i = 0; i < numSensors; i++) sensor_values[i] = 0;
  for (j = 0; j < numSamplesPerSensor; j++) {
    for (i = 0; i < numSensors; i++) {
      sensor_values[i] += analogRead(pins[i]);
    }
  }
  for (i = 0; i < numSensors; i++) {
    sensor_values[i] = (sensor_values[i] + (numSamplesPerSensor >> 1)) / numSamplesPerSensor;
  }
}

void Read(long *sensorValue) {
  unsigned char i, j;
  readPrivate(sensorValue);
  for (i = 0; i < numSensors; i++) {
    sensorValue[i] = map(sensorValue[i], Min[i], Max[i], 1000, 0);
    if (sensorValue[i] > 1000) sensorValue[i] = 1000;
    else if (sensorValue[i] < 0) sensorValue[i] = 0;
  }
}

int ReadLine(long *sensorValue) {
  int on_line = 0;
  unsigned long avg = 0;
  unsigned int sum = 0;
  unsigned long value = 0;
  on_line = 0;
  Read(sensorValue);
  avg = 0;
  sum = 0;
  for (int i = 0; i < numSensors; i++) {
    value = sensorValue[i];
    if (Background == 1) {
      value = 1000 - value;
      sensorValue[i] = value;
    }
    if (value > 200) on_line = 1;
    if (value > 10) {
      avg += value * (i * 1000);
      sum += value;
    }
  }
  if (on_line == 0) {
    if (last_value < ((numSensors - 1) * 1000) / 2) return 0;
    else return (numSensors - 1) * 1000;
  }
  else last_value = avg / sum;
  return last_value;
}

void viewSerial() {
  while (true) {
    readPrivate(F);
    for (int i = 0; i < numSensors; i++) {
      Serial.print(F[i]); Serial.print(",\t");
    }
    Serial.println();
  }
}

void viewReadLineSerial() {
  while (true) {
    for (int i = 0; i < numSensors; i++) {
      Serial.print(F[i]); Serial.print("\t");
    }
    Serial.println(ReadLine(F));
  }
}