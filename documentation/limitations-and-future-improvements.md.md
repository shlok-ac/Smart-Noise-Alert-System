# Limitations and Future Improvements

## 1. Limitations

The current system demonstrates noise-level monitoring and automatic voice alerts using an ESP32, KY-038 sound sensor, and DFPlayer Mini. However, some limitations remain in the sensing method, measurement accuracy, firmware operation, and communication reliability.

### 1.1 Sound Measurement Accuracy

- The KY-038 is a low-cost sound detection module and is not a calibrated sound pressure level (SPL) measurement instrument.
- The analogue output is affected by microphone sensitivity, module configuration, supply voltage, and environmental conditions.
- The dB-conversion firmware uses a linear approximation based on predefined slope and offset values. Therefore, the calculated value represents an estimated sound level rather than an accurate SPL measurement.
- The system does not currently implement a complete calibration procedure against a reference sound level meter.

### 1.2 Signal Processing

- The current peak-to-peak measurement is calculated from a limited set of 200 analogue samples.
- Environmental noise and sudden acoustic variations can influence the measured amplitude.
- Advanced signal-processing techniques, such as digital filtering, frequency analysis, and weighted sound-level measurement, are not implemented.
- The system does not distinguish between different types or sources of sound.

### 1.3 Noise Detection and Alert Control

- The noise detection mechanism uses a fixed threshold. It does not automatically adapt to changes in the surrounding acoustic environment.
- The alert mechanism uses predefined timing intervals. During the alert and waiting states, new threshold crossings are not processed as independent alert events.
- The current implementation does not include configurable alert parameters through a user interface.

### 1.4 Embedded Firmware

- The firmware uses a sequential execution model with periodic delays and blocking operations for certain communication tasks.
- Wi-Fi connection handling occurs during system initialization. A failed connection can affect the availability of cloud-based monitoring.
- The current implementation does not provide a complete Wi-Fi reconnection and network recovery mechanism.
- DFPlayer Mini initialization is checked at startup, but automatic recovery from communication or playback failures is not implemented.

### 1.5 IoT Communication

- ThingSpeak updates are transmitted periodically over Wi-Fi. Cloud monitoring therefore depends on network availability.
- Network interruptions can prevent measurements from reaching the cloud platform.
- The current implementation does not include local data buffering for measurements generated during network outages.
- Cloud updates are periodic and are not intended to provide real-time communication.

### 1.6 Hardware and Power Considerations

- The system is implemented using prototype-level hardware and wiring.
- Electrical noise, loose connections, and power-supply fluctuations may affect sensor readings and peripheral operation.
- The DFPlayer Mini and speaker require a suitable power supply, particularly during audio playback.
- The prototype does not include a dedicated enclosure or a mechanically secured installation suitable for permanent deployment.

---

## 2. Future Improvements

The following improvements can increase measurement accuracy, firmware reliability, hardware robustness, and system functionality.

### 2.1 Improved Sound Measurement

- Replace the KY-038 with a suitable analogue or digital microphone module designed for more consistent acoustic measurements.
- Implement a calibration procedure using a reference sound level meter.
- Develop a more accurate conversion method for estimating sound pressure levels.
- Implement A-weighted sound-level measurement to better represent the frequency sensitivity of human hearing.
- Calculate additional acoustic parameters such as equivalent continuous sound level (Leq) and maximum sound level.

### 2.2 Advanced Signal Processing

- Implement digital filtering to reduce unwanted variations and improve measurement stability.
- Use RMS-based amplitude measurement instead of relying only on peak-to-peak amplitude.
- Apply moving-average or exponential smoothing to reduce short-duration fluctuations.
- Introduce configurable sampling rates and measurement windows for improved signal acquisition.
- Explore frequency-domain analysis using the Fast Fourier Transform (FFT) to study the frequency characteristics of environmental noise.

### 2.3 Improved Noise Detection and Alert Logic

- Implement separate threshold levels for warning and critical noise conditions.
- Introduce hysteresis to prevent repeated triggering when measurements fluctuate around the threshold.
- Add configurable detection duration to distinguish sustained noise from short transient sounds.
- Improve the alert state machine to support event handling, retrigger control, and configurable alert intervals.
- Allow threshold and timing parameters to be modified without changing the firmware source code.

### 2.4 Firmware Optimization

- Replace blocking delays with a fully non-blocking, time-based scheduling approach using `millis()`.
- Separate sensor acquisition, signal processing, alert control, and network communication into independent firmware modules.
- Implement robust error handling and automatic recovery for Wi-Fi and DFPlayer communication.
- Use FreeRTOS tasks or event-driven programming where appropriate to improve concurrency between monitoring, alert generation, and cloud communication.
- Add watchdog-based recovery and system-status monitoring to improve long-term operation.

### 2.5 Improved IoT Communication

- Implement local buffering to temporarily store measurements when network connectivity is unavailable.
- Add automatic reconnection and data synchronization after network recovery.
- Extend cloud monitoring to include additional parameters such as estimated sound level, alert status, and system connectivity.
- Develop a web-based dashboard for viewing historical measurements and monitoring system status.
- Evaluate communication protocols such as MQTT for more flexible IoT integration.

### 2.6 Hardware Improvements

- Develop a dedicated PCB to improve wiring reliability, component placement, and electrical connections.
- Introduce suitable power regulation and decoupling to reduce supply fluctuations and electrical noise.
- Improve separation between analogue sensor circuitry and digital or audio-related circuitry.
- Design a suitable enclosure with appropriate microphone placement and ventilation.
- Evaluate long-term power consumption and consider a more efficient power-management arrangement.

### 2.7 System Expansion

- Extend the system to support multiple monitoring nodes across different rooms or locations.
- Assign individual node identifiers to distinguish measurements from different monitoring locations.
- Implement centralized monitoring to compare noise conditions across multiple areas.
- Add configurable alert notifications through a remote monitoring interface.

---

## 3. Conclusion

The current implementation establishes the basic functionality of an embedded noise-monitoring and automatic voice-alert system. It combines analogue sound acquisition, threshold-based processing, timed alert control, audio playback, and IoT data transmission.

Future development can focus on improving acoustic measurement accuracy, implementing more advanced signal processing, strengthening firmware fault handling, and improving hardware reliability. These improvements would help evolve the prototype into a more robust and scalable embedded monitoring system.