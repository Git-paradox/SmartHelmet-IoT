# Smart Helmet Monitoring System

> **Reconstruction notice:** The original device and source files were lost. This repository contains newly written starter firmware and documentation based on the project features described by the author. It is not a recovery of the original source code. The firmware has not been validated on the original physical hardware.

## Overview

An ESP32-based smart helmet prototype intended to monitor motion using an MPU6050 inertial measurement unit (IMU), identify possible fall/impact events, and communicate status over Bluetooth. The original prototype was also described as using the Blynk IoT mobile application for live monitoring.

## Intended functionality

- Read accelerometer measurements from an MPU6050 over I2C.
- Calculate acceleration magnitude and apply a simple threshold heuristic to flag possible motion events.
- Send status messages through the ESP32 Bluetooth Classic serial interface.
- Provide a documented integration path for a Blynk IoT dashboard.

## Hardware

| Component | Purpose |
|---|---|
| ESP32 development board | Main microcontroller |
| MPU6050 | Accelerometer and gyroscope |
| Bluetooth Classic | Wireless status communication |
| Blynk IoT | Intended mobile monitoring interface |

### Example wiring (verify your exact board)

| MPU6050 | ESP32 DevKit example |
|---|---|
| VCC | 3.3V (check breakout specifications) |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

This is a common ESP32 DevKit pin mapping, not a verified record of the original prototype wiring. Confirm the board pinout and sensor module voltage requirements before connecting power.

## Firmware

The Arduino sketch is located at [firmware/SmartHelmet.ino](firmware/SmartHelmet.ino).

### Build and upload

1. Install the Arduino IDE and ESP32 board support package.
2. Select an ESP32 board that supports Bluetooth Classic (the `BluetoothSerial` library is not supported by every ESP32 family variant).
3. Connect the MPU6050 using the wiring appropriate for your board.
4. Open `firmware/SmartHelmet.ino`, select the board and serial port, and upload.
5. Open Serial Monitor at 115200 baud.
6. Pair with the Bluetooth device named `SmartHelmet` to inspect status messages.

The sketch uses Arduino `Wire` and ESP32 `BluetoothSerial`. It reads accelerometer values and sends normal or possible-event messages. Its thresholds are illustrative and require calibration and controlled testing.

## Blynk IoT integration

The original Blynk template, datastream definitions, device token and configuration files were not available. They have not been fabricated or embedded in this repository. To restore this part:

1. Create a Blynk template and device in your own account.
2. Define datastreams for acceleration and event status.
3. Add credentials locally (never commit tokens).
4. Extend the firmware to publish readings and event state.
5. Document the resulting configuration without exposing secrets.

## Safety and limitations

This is an educational prototype and is **not certified protective equipment or a safety-critical fall detector**. A simple acceleration threshold can produce false positives and false negatives. Do not rely on it for emergency response, rider safety, or medical decisions.

## Validation checklist

- [ ] Confirm exact ESP32 model and wiring.
- [ ] Verify MPU6050 I2C address and raw sensor readings.
- [ ] Calibrate sensor orientation and event thresholds.
- [ ] Test Bluetooth connection and message handling.
- [ ] Rebuild Blynk integration with a new template and credentials.
- [ ] Run controlled tests and record detection performance.
- [ ] Add photographs of the actual hardware and a demonstration video.

See [docs/RECONSTRUCTION_NOTES.md](docs/RECONSTRUCTION_NOTES.md) for what is known and what remains unverified.
