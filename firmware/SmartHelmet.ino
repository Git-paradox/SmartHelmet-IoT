/*
 * Smart Helmet - reconstructed ESP32 + MPU6050 starter firmware
 *
 * IMPORTANT:
 * This is newly authored example code, NOT recovered original source.
 * The example pin mapping and thresholds are unverified. Test on your exact
 * hardware before using or describing it as a working implementation.
 * This is not a certified safety device.
 */

#include <Arduino.h>
#include <Wire.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

static constexpr uint8_t MPU6050_ADDR = 0x68;
static constexpr int I2C_SDA_PIN = 21;  // Example ESP32 DevKit mapping
static constexpr int I2C_SCL_PIN = 22;  // Example ESP32 DevKit mapping
static constexpr float ACCEL_LSB_PER_G = 16384.0f; // MPU6050 +/-2g range

// Illustrative thresholds only; calibrate and validate on the mounted device.
static constexpr float LOW_G_THRESHOLD = 0.45f;
static constexpr float IMPACT_G_THRESHOLD = 2.50f;
static constexpr uint32_t EVENT_COOLDOWN_MS = 3000;
static constexpr uint32_t SAMPLE_INTERVAL_MS = 100;

uint32_t lastEventMs = 0;
uint32_t lastSampleMs = 0;

bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readAcceleration(int16_t &ax, int16_t &ay, int16_t &az) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom(MPU6050_ADDR, (uint8_t)6, (uint8_t)true) != 6) {
    return false;
  }

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

void publishStatus(const char *status, float magnitudeG) {
  String message = String(status) + ",accel_g=" + String(magnitudeG, 2);
  Serial.println(message);
  if (SerialBT.hasClient()) {
    SerialBT.println(message);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!SerialBT.begin("SmartHelmet")) {
    Serial.println("ERROR: Bluetooth initialization failed.");
  }

  // Wake MPU6050 from sleep mode.
  if (!writeRegister(0x6B, 0x00)) {
    Serial.println("ERROR: MPU6050 not responding. Check I2C wiring/address.");
    publishStatus("SENSOR_ERROR", 0.0f);
    return;
  }

  Serial.println("Smart Helmet reconstruction started.");
  Serial.println("Event thresholds are illustrative; validate before use.");
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = now;

  int16_t rawAx = 0, rawAy = 0, rawAz = 0;
  if (!readAcceleration(rawAx, rawAy, rawAz)) {
    publishStatus("SENSOR_ERROR", 0.0f);
    return;
  }

  const float ax = rawAx / ACCEL_LSB_PER_G;
  const float ay = rawAy / ACCEL_LSB_PER_G;
  const float az = rawAz / ACCEL_LSB_PER_G;
  const float magnitudeG = sqrtf(ax * ax + ay * ay + az * az);

  const bool possibleImpact = magnitudeG >= IMPACT_G_THRESHOLD;
  const bool possibleFreeFall = magnitudeG <= LOW_G_THRESHOLD;

  if ((possibleImpact || possibleFreeFall) &&
      (now - lastEventMs >= EVENT_COOLDOWN_MS)) {
    lastEventMs = now;
    publishStatus(possibleImpact ? "POSSIBLE_IMPACT" : "POSSIBLE_FREE_FALL",
                  magnitudeG);
  } else {
    publishStatus("NORMAL", magnitudeG);
  }
}
