# Reconstruction Notes

## Source of the reconstruction

The project author reported that their original Smart Helmet prototype used:
- ESP32
- MPU6050
- Bluetooth communication
- Blynk IoT mobile application
- Motion monitoring and fall-detection status

The author lost the device containing the original project files. No original firmware, wiring diagram, board revision, calibration data, Blynk template export or test logs were available when this repository was created.

## What is in this repository

- A newly authored Arduino sketch demonstrating MPU6050 acceleration reads and Bluetooth serial status output.
- A README describing the stated prototype features, an example wiring map, and a validation checklist.

## What is not verified

- The exact ESP32 model used in the original project.
- The exact GPIO assignments or physical wiring.
- The original motion/fall detection algorithm and calibration thresholds.
- The original Bluetooth protocol or mobile application behavior.
- The original Blynk template, datastreams, device credentials or dashboard.
- Compilation and operation on the author's original hardware.

The sketch's GPIO 21/22 I2C mapping is a common ESP32 DevKit example. Its acceleration thresholds are illustrative only. They must not be presented as the original design or validated detection performance.

## Before claiming it works

1. Identify the ESP32 model and sensor breakout.
2. Confirm I2C wiring and read the MPU6050 WHO_AM_I register.
3. Validate acceleration scaling and sensor orientation.
4. Design and evaluate a proper event-detection state machine.
5. Test under controlled conditions and record false positives/negatives.
6. Recreate Blynk integration using newly generated credentials kept outside version control.
7. Capture actual hardware photographs and serial/dashboard evidence.

## Safety

This is an educational prototype scaffold, not certified protective equipment or a safety-critical fall detector. Do not rely on it for rider safety or emergency notification.
