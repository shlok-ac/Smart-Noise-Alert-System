# Results

## 1. Overview

The system was tested using two firmware configurations:

- **Without dB Conversion:** Monitors the raw analogue values received from the KY-038 sound sensor.
- **With dB Conversion:** Processes the acquired sensor signal and displays an estimated sound level using the implemented conversion formula.

The following screenshots show the observed sensor readings, signal variations, and cloud-monitoring output.

## 2. Results Without dB Conversion

### 2.1 Serial Monitor Output

![Serial Monitor - Without dB Conversion](../media/results/without_dB_conversion/serial-monitor.png)

The Serial Monitor displays the raw ADC readings acquired by the ESP32 from the sound sensor. These values are used by the firmware for comparison with the configured threshold to detect excessive noise.

### 2.2 Serial Plotter Output

![Serial Plotter - Without dB Conversion](../media/results/without_dB_conversion/serial-plotter.png)

The Serial Plotter displays the variation in raw ADC readings over time. The horizontal reference line represents the configured threshold of 3010, allowing the sensor readings to be visually compared against the noise-detection limit.

### 2.3 ThingSpeak Cloud Monitoring

![ThingSpeak Graph - Without dB Conversion](../media/results/without_dB_conversion/thingspeak-graph.png)

The ThingSpeak graph displays the raw sensor readings uploaded by the ESP32 through Wi-Fi. It provides a time-based representation of the monitored values and demonstrates cloud-based data transmission.

## 3. Results With dB Conversion

### 3.1 Serial Monitor Output

![Serial Monitor - With dB Conversion](../media/results/with_dB_conversion/serial-monitor.png)

The Serial Monitor displays the estimated sound-level values alongside the configured threshold of 55.00 dB. This allows the calculated values to be observed and compared with the alert activation threshold.

### 3.2 Serial Plotter Output

![Serial Plotter - With dB Conversion](../media/results/with_dB_conversion/serial-plotter.png)

The Serial Plotter presents the estimated sound-level variation over time. The horizontal reference line represents the 55 dB threshold. The visible peaks above this line demonstrate instances where the measured values exceed the configured noise threshold.

## 4. Result Summary

The test observations demonstrate the following:

- Raw analogue sound readings can be acquired and monitored using the ESP32.
- Threshold-based noise detection can be implemented using the sensor readings.
- The dB-conversion firmware provides an estimated sound-level representation.
- The Serial Plotter helps visualize changes in sound readings and identify threshold crossings.
- ThingSpeak integration demonstrates the transmission and visualization of sensor data through a cloud platform.

**Note:** The dB values are approximate estimates obtained using the implemented conversion equation. They should not be considered calibrated sound pressure level measurements.