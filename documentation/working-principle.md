# Working Principle

## 1. Introduction

The Smart Hospital Noise Monitoring and Automatic Voice Alert System is an ESP32-based embedded system designed to monitor ambient sound and generate automatic voice announcements when the detected sound level exceeds a predefined threshold.

The system uses a KY-038 sound sensor for acoustic signal acquisition, an ESP32 for signal processing and control, and a DFPlayer Mini audio module for prerecorded voice playback.

Additionally, Wi-Fi connectivity enables the ESP32 to transmit measurement data to the ThingSpeak cloud platform for remote monitoring and visualization.

The system operates using two firmware implementations: one based on raw analogue sensor readings and another using an approximate dB conversion.

## 2. System Initialization

When the system is powered on, the ESP32 performs the following initialization operations:

1. Initializes serial communication at 115200 baud for debugging and monitoring.
2. Configures the LED output pin.
3. Establishes a Wi-Fi connection using the configured network credentials.
4. Initializes UART2 communication with the DFPlayer Mini at 9600 baud.
5. Checks the availability of the DFPlayer Mini.
6. Configures the audio playback volume to level 25.
7. Initializes the alert state machine in the IDLE state.

After initialization, the system begins acquiring sound measurements and executing the monitoring process.

## 3. Sound Signal Acquisition

The KY-038 sound sensor detects acoustic variations in the surrounding environment and generates an analogue electrical signal.

The analogue output is connected to GPIO35 of the ESP32, where the built-in ADC converts the incoming signal into digital readings.

For the classic ESP32, the ADC provides a nominal 12-bit resolution, corresponding to digital values from 0 to 4095.

The acquired readings are processed differently in the two firmware implementations.

### 3.1 Raw Analogue Measurement

In the basic firmware version, the ESP32 reads the analogue output directly using the `analogRead()` function.

The resulting ADC value is used for threshold comparison.

The configured threshold is:

- Sensor threshold: 3010

When the raw sensor reading exceeds this value, the system identifies a noise event and activates the alert mechanism.

### 3.2 Peak-to-Peak Amplitude Measurement

In the dB-conversion firmware, the ESP32 collects 200 consecutive analogue samples during each measurement cycle.

The maximum and minimum values within the sampling window are identified.

The peak-to-peak amplitude is calculated as:

$$A = V_{\max} - V_{\min}$$

Where:

- $A$ = Peak-to-peak amplitude.
- $V_{\max}$ = Maximum sampled ADC value.
- $V_{\min}$ = Minimum sampled ADC value.

This method evaluates the variation in the microphone signal over the sampling window rather than relying on a single ADC reading.

### 3.3 Approximate dB Conversion

The calculated peak-to-peak amplitude is converted into an approximate sound-level value using a linear conversion equation:

$$L_{\text{estimated}} = (0.46 \times A) + 33.5$$

Where:

- $L_{\text{estimated}}$ = Estimated sound-level value.
- $A$ = Peak-to-peak amplitude.
- 0.46 = Conversion slope.
- 33.5 = Conversion offset.

The configured threshold is:

$$L_{\text{threshold}} = 55.0$$

The estimated value is subsequently used for threshold comparison and ThingSpeak data transmission.

**Measurement limitation:** The KY-038 is a basic microphone sensor module and does not directly measure calibrated sound pressure level. The calculated values are approximate estimates based on the selected conversion constants. They should not be interpreted as accurate dB SPL measurements without calibration against a reference sound-level meter.

## 4. Noise Detection and Threshold Comparison

After acquiring the sensor readings, the ESP32 compares the processed measurement against the predefined threshold.

The decision condition is:

$${\text{Measured Value}} > {\text{Threshold}}$$

The system operates as follows:

- If the measured value exceeds the threshold, an excessive-noise event is detected.
- If the measured value remains below or equal to the threshold, the system continues monitoring without activating an alert.

The threshold is defined in the firmware and can be adjusted according to the sensor response and operating environment.

## 5. Automatic Voice Alert Mechanism

The automatic alert mechanism uses a DFPlayer Mini MP3 module connected to the ESP32 through UART2 communication.

When an excessive-noise event is detected, the ESP32 sends a playback command to the DFPlayer Mini.

### 5.1 UART Communication

The communication between the ESP32 and DFPlayer Mini uses the following configuration:

| Parameter | Configuration |
|:--|:--|
| Communication interface | UART2 |
| Baud rate | 9600 bps |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| ESP32 RX2 | GPIO16 |
| ESP32 TX2 | GPIO17 |

The communication sequence is:

1. The ESP32 detects an excessive-noise condition.
2. The ESP32 generates a playback command using the DFPlayer library.
3. The command is transmitted through the ESP32 TX2 pin.
4. The DFPlayer Mini receives the command through its RX pin.
5. The DFPlayer Mini accesses the requested audio file from the microSD card.
6. The module decodes the MP3 audio.
7. The audio signal is delivered to the connected speaker.

This arrangement allows the DFPlayer Mini to handle audio decoding independently, reducing the processing requirements of the ESP32.

### 5.2 Audio Playback

The microSD card stores the prerecorded voice announcement in MP3 format.

The current firmware uses the following file:

```text
0001.mp3
```

The ESP32 requests playback using:

```cpp
player.play(1);
```

The DFPlayer Mini retrieves and decodes the corresponding audio file and reproduces the voice announcement through the speaker.

The playback volume is configured to level 25 during system initialization.

## 6. Alert Timing and State Machine

The alert mechanism is controlled using a non-blocking, time-based state machine implemented with the `millis()` function.

The system contains three operating states.

| State | Function |
|:--|:--|
| IDLE | Continuously checks the measured value against the threshold. |
| ALERT_ON | Activates the LED and initiates audio playback. |
| ALERT_OFF_WAIT | Deactivates the LED and waits before returning to IDLE. |

### 6.1 IDLE State

The system continuously monitors the sound sensor.

When the measured value exceeds the configured threshold:

1. The LED connected to GPIO25 is switched ON.
2. The DFPlayer Mini receives a playback command if the module was successfully initialized.
3. The event timestamp is recorded.
4. The system transitions to the ALERT_ON state.

### 6.2 ALERT_ON State

During this state, the LED remains ON for the configured duration.

$$T_{\text{ON}} = 3000 \text{ ms}$$

After the interval expires:

1. The LED is switched OFF.
2. The event timestamp is updated.
3. The system transitions to the ALERT_OFF_WAIT state.

### 6.3 ALERT_OFF_WAIT State

The system waits for the configured interval:

$$T_{\text{WAIT}} = 3000 \text{ ms}$$

After the waiting period expires, the system returns to the IDLE state and resumes threshold-based detection.

If the measured value is still above the threshold when monitoring resumes, another alert cycle can be initiated.

This timing mechanism prevents immediate repeated triggering during a single alert cycle.

## 7. ThingSpeak Cloud Monitoring

The ESP32 uses its Wi-Fi interface to transmit sound measurement data to the ThingSpeak cloud platform.

Data transmission is performed using HTTP GET requests to the ThingSpeak update endpoint.

The firmware checks the elapsed time using `millis()` and attempts an upload approximately every 15 seconds.

The measurement is transmitted to Field 1 of the configured ThingSpeak channel.

---
The uploaded data depends on the selected firmware:

| Firmware Version | Uploaded Measurement |
|:--|:--|
| Without dB conversion | Raw analogue sensor reading |
| With dB conversion | Approximate dB value |

---

After receiving the HTTP request, ThingSpeak stores the measurement and makes it available for graphical visualization.

The resulting time-series graph allows users to observe changes in the recorded sensor measurements remotely.

## 8. Complete Operating Sequence

The complete system operation can be summarized as follows:

1. Power is supplied to the ESP32 and connected modules.
2. The ESP32 initializes the required GPIO pins, serial interfaces and DFPlayer Mini.
3. The ESP32 establishes a Wi-Fi connection.
4. The KY-038 sound sensor detects ambient acoustic variations.
5. The ESP32 acquires and processes the analogue sensor readings.
6. The processed measurement is compared against the configured threshold.
7. When the threshold is exceeded, the LED is activated and the DFPlayer Mini is instructed to play the prerecorded voice announcement.
8. The alert mechanism follows the programmed ON and waiting intervals.
9. The system returns to the IDLE state and continues monitoring.
10. Measurement data is periodically transmitted to ThingSpeak through Wi-Fi.
11. The process repeats while the system remains powered.

## 9. Firmware Implementation Comparison

Both firmware implementations use the same hardware configuration and automatic alert mechanism. Their primary difference is the sound measurement and processing method.

| Feature | Basic Version | dB Conversion Version |
|:--|:--|:--|
| Analogue acquisition | Direct ADC reading | 200-sample window |
| Signal processing | Raw ADC value | Peak-to-peak amplitude |
| Measurement output | ADC reading | Approximate dB estimate |
| Threshold | 3010 | 55.0 |
| ThingSpeak Field 1 | Raw ADC reading | Approximate dB estimate |
| LED indication | Yes | Yes |
| Automatic voice alert | Yes | Yes |
| Wi-Fi monitoring | Yes | Yes |

## 10. Operational Considerations

The following considerations are important for reliable system operation:

- **Sensor calibration:** The threshold depends on the sensor module, its sensitivity, placement and surrounding environment.
- **Measurement accuracy:** The basic KY-038 sensor is not a calibrated sound-level measurement instrument.
- **Power stability:** The DFPlayer Mini requires a stable supply, particularly during speaker playback.
- **Audio storage:** The microSD card must contain the correctly named and supported audio file.
- **Network availability:** ThingSpeak updates require an active Wi-Fi connection.
- **Alert volume:** The speaker volume should be kept at an appropriate level to avoid unnecessarily increasing the surrounding noise.

## 11. Summary

The system combines analogue sound acquisition, threshold-based processing, automatic voice announcements and wireless cloud monitoring.

The ESP32 acts as the central controller, coordinating the sensor, LED, DFPlayer Mini and ThingSpeak communication.

The two firmware implementations provide alternative approaches to representing sound measurements while retaining the same overall automatic alert functionality.