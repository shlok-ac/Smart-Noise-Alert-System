# System Architecture

## 1. Overview

The Smart Hospital Noise Monitoring and Automatic Voice Alert System is an ESP32-based system designed to monitor ambient noise levels and provide automatic voice alerts when the measured sound level exceeds a predefined threshold.

The system consists of a sound sensing unit, an ESP32-based processing unit, an audio alert unit, and a cloud monitoring interface using ThingSpeak.

## 2. System Block Diagram

The overall architecture and interaction between the system components are illustrated below.

![System Block Diagram](diagrams/block_diagram.svg)

## 3. Main System Components

The system is organized into the following functional units:

| Component | Function |
|---|---|
| ESP32 | Reads sensor data, processes measurements, controls alerts and communicates with ThingSpeak. |
| KY-038 Sound Sensor | Detects ambient sound and provides an analogue output to the ESP32. |
| DFPlayer Mini | Plays the prerecorded voice alert stored on a microSD card. |
| Speaker | Outputs the voice alert when excessive noise is detected. |
| LED | Provides a visual indication during an alert event. |
| Wi-Fi | Provides wireless connectivity for cloud data transmission. |
| ThingSpeak | Stores and visualizes uploaded sound measurement data. |

## 4. Functional Architecture

The system operates through four main functional stages:

### 4.1 Sound Acquisition

The KY-038 sound sensor detects ambient sound and provides an analogue signal to the ESP32. The signal is read through the ESP32's analogue input.

### 4.2 Data Processing and Threshold Detection

The ESP32 processes the sensor readings and compares the measured value with a predefined threshold.

Two firmware versions are provided:

- **Without dB conversion:** Uses the raw analogue sensor reading for threshold detection.
- **With dB conversion:** Calculates peak-to-peak sensor amplitude and applies an approximate conversion formula to estimate the sound level in dB.

### 4.3 Automatic Voice and Visual Alert

When the measured value exceeds the configured threshold, the ESP32 activates the LED and sends a playback command to the DFPlayer Mini.

The DFPlayer Mini plays the prerecorded audio file (`0001.mp3`) through the connected speaker. The alert operation is controlled using a timed state machine.

### 4.4 Cloud Monitoring

The ESP32 uses Wi-Fi connectivity to upload measurement data to ThingSpeak at regular intervals.

The uploaded values are displayed as a time-based graph on the ThingSpeak channel. The basic firmware uploads raw sensor readings, whereas the dB-conversion firmware uploads approximate dB values.

## 5. System Operation Flow

1. The ESP32 initializes the sound sensor interface, LED, DFPlayer Mini and Wi-Fi connection.
2. The sound sensor continuously provides ambient sound readings.
3. The ESP32 processes the readings and checks them against the configured threshold.
4. If the threshold is exceeded, the LED is activated and the DFPlayer Mini plays the voice alert.
5. The alert sequence follows the configured timing intervals.
6. Sound measurement data is periodically uploaded to ThingSpeak through Wi-Fi.
7. The monitoring and alert process continues while the system is running.

## 6. Communication Interfaces

| Interface   | Connection   | Purpose   |
|---|---|---|
| Analog Input   | KY-038 to ESP32 GPIO35   | Sound measurement   |
| UART2   | ESP32 GPIO16 and GPIO17 to DFPlayer Mini   | Audio playback control   |
| Digital Output   | ESP32 GPIO25 to LED   | Visual alert indication   |
| Wi-Fi   | ESP32 to wireless network   | Cloud data transmission   |
| HTTP   | ESP32 to ThingSpeak   | Measurement data upload   |

## 7. Firmware Organization

The project provides two firmware implementations:

- `firmware/without_dB_conversion/Smart_Noise_Alert_System.ino`
- `firmware/with_dB_conversion/Smart_Noise_Alert_System_dB.ino`

Both implementations use the same overall hardware architecture and automatic alert mechanism. They differ in how sound measurements are processed and represented before threshold comparison and cloud upload.

## 8. Measurement Note

The dB-conversion firmware uses an approximate conversion based on the KY-038 sensor's peak-to-peak analogue output. The resulting values are estimates and should not be considered calibrated sound pressure level measurements (dB SPL) without appropriate calibration against a reference sound-level meter.