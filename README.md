# Smart Hospital Noise Monitoring and Automatic Voice Alert System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-E7352C?logo=espressif&logoColor=white" alt="ESP32">
  <img src="https://img.shields.io/badge/Framework-Arduino-00979D?logo=arduino&logoColor=white" alt="Arduino">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Connectivity-Wi--Fi-blue?logo=wifi&logoColor=white" alt="Wi-Fi">
  <img src="https://img.shields.io/badge/IoT-ThingSpeak-2E8B57" alt="ThingSpeak">
  <img src="https://img.shields.io/badge/Domain-Embedded%20Systems-orange" alt="Embedded Systems">
</p>

## Project Overview

The **Smart Hospital Noise Monitoring and Automatic Voice Alert System** is an ESP32-based embedded system designed to monitor ambient noise levels and provide automatic audio alerts when the configured noise threshold is exceeded.

The system uses a KY-038 sound sensor to acquire ambient sound signals. The ESP32 processes the sensor readings and controls a DFPlayer Mini audio module to play a prerecorded voice alert through a speaker. An LED provides a visual indication during an alert event.

The system also integrates Wi-Fi connectivity and the ThingSpeak IoT platform to transmit and visualize sensor data remotely.

Two firmware implementations are provided: one operating directly on raw analogue sensor readings and another using an approximate dB conversion.

## Key Features

- **Ambient Noise Monitoring:** Acquires analogue sound-sensor readings using the ESP32 ADC.
- **Threshold-Based Detection:** Detects noise conditions when the measured value exceeds a predefined threshold.
- **Automatic Voice Alert:** Uses the DFPlayer Mini to play a prerecorded audio message.
- **Visual Indication:** Activates an LED during the alert period.
- **Timed Alert Control:** Implements a state-based alert sequence with configurable activation and waiting intervals.
- **IoT Integration:** Transmits sensor measurements to ThingSpeak over Wi-Fi.
- **Two Firmware Variants:** Supports raw ADC monitoring and approximate dB-based monitoring.

## System Architecture [↗](documentation/system-architecture.md)

The system is organized around the ESP32, which performs sensor acquisition, threshold evaluation, alert control, and IoT communication.

![System Block Diagram](documentation/diagrams/block_diagram.svg)

### Main Hardware Components

| Component | Function |
|:--|:--|
| ESP32 Development Board | Main controller and processing unit |
| KY-038 Sound Sensor | Ambient sound signal acquisition |
| DFPlayer Mini | Prerecorded audio playback |
| Speaker | Voice alert output |
| LED | Visual alert indication |
| microSD Card | Stores the audio file |
| Wi-Fi | Wireless communication |
| ThingSpeak | Cloud-based data monitoring |

For detailed hardware connections and pin assignments, refer to the [Hardware Setup](documentation/hardware-setup.md) document.

## Firmware Implementations

Two firmware versions are included in this repository.

| Firmware | Description |
|:--|:--|
| Without dB Conversion | Uses raw analogue ADC readings and a predefined threshold for noise detection. |
| With dB Conversion | Processes sampled sensor amplitude and converts it into an approximate sound-level value using a predefined linear equation. |

### 1. Without dB Conversion

**Source:** [`Smart_Noise_Alert_System.ino`](firmware/without_dB_conversion/Smart_Noise_Alert_System.ino)

This implementation uses the raw ADC output of the KY-038 sensor. The ESP32 compares the acquired reading against a configured threshold to determine whether an alert should be activated.

### 2. With dB Conversion

**Source:** [`Smart_Noise_Alert_System_dB.ino`](firmware/with_dB_conversion/Smart_Noise_Alert_System_dB.ino)

This implementation calculates the peak-to-peak amplitude from a group of analogue samples and applies a linear conversion equation to obtain an estimated sound-level value.

**Measurement note:** The calculated dB values are approximate estimates and are not calibrated sound pressure level (SPL) measurements. The KY-038 module is not a calibrated sound-level measurement instrument.

## Repository Structure

```text
Smart-Noise-Alert-System/
│
├── .gitattributes
├── .gitignore
├── LICENSE
├── README.md
├── index.html
│
├── documentation/
│   ├── diagrams/
│   │   └── block_diagram.svg
│   │
│   ├── hardware-setup.md
│   ├── limitations-and-future-improvements.md
│   ├── results.md
│   ├── system-architecture.md
│   └── working-principle.md
│
├── firmware/
│   ├── with_dB_conversion/
│   │   └── Smart_Noise_Alert_System_dB.ino
│   │
│   └── without_dB_conversion/
│       └── Smart_Noise_Alert_System.ino
│
├── hardware/
│   ├── audio/
│   │   └── 0001.mp3
│   │
│   ├── prototype/
│   │   └── hardware_implementation.jpg
│   │
│   └── schematic/
│       ├── circuit_diagram.pdf
│       └── circuit_diagram.png
│
└── media/
    │
    └── results/
        ├── with_dB_conversion/
        │   ├── serial-monitor.png
        │   └── serial-plotter.png
        │
        └── without_dB_conversion/
            ├── serial-monitor.png
            ├── serial-plotter.png
            └── thingspeak-graph.png
```


## Working Principle

1. The ESP32 initializes the sound sensor input, LED output, DFPlayer Mini serial interface, and Wi-Fi connection.
2. The KY-038 sensor continuously provides an analogue signal corresponding to the detected ambient sound.
3. The ESP32 reads and processes the sensor signal according to the selected firmware implementation.
4. The processed value is compared against the configured noise threshold.
5. When the threshold is exceeded, the ESP32 activates the LED and sends a playback command to the DFPlayer Mini.
6. The DFPlayer Mini plays the prerecorded voice message stored on the microSD card.
7. The alert is controlled through a timed state sequence before the system returns to its monitoring state.
8. Sensor measurements are periodically transmitted to ThingSpeak for remote visualization.

For the detailed operational sequence and firmware logic, refer to [Working Principle](documentation/working-principle.md).

## Hardware Implementation

### Circuit Schematic

<p align="center">
  <img src="hardware/schematic/circuit_diagram.png" width="550" alt="Circuit Schematic">
</p>

The schematic illustrates the electrical connections between the ESP32, KY-038 sound sensor, DFPlayer Mini, speaker, and LED.

- [View Circuit Schematic (PDF)](hardware/schematic/circuit_diagram.pdf)

### Prototype

<p align="center">
  <img src="hardware/prototype/hardware_implementation.jpg" width="500" alt="Hardware Implementation">
</p>

The prototype demonstrates the physical integration of the controller, sound sensor, audio playback module, speaker, and visual alert indicator.


## Results and Testing

The system was observed using the Arduino Serial Monitor, Serial Plotter, and ThingSpeak cloud platform.

### Without dB Conversion

- [Serial Monitor Output](media/results/without_dB_conversion/serial-monitor.png)
- [Serial Plotter Output](media/results/without_dB_conversion/serial-plotter.png)
- [ThingSpeak Monitoring Graph](media/results/without_dB_conversion/thingspeak-graph.png)

### With dB Conversion

- [Serial Monitor Output](media/results/with_dB_conversion/serial-monitor.png)
- [Serial Plotter Output](media/results/with_dB_conversion/serial-plotter.png)

The results illustrate raw sensor acquisition, estimated sound-level variation, threshold comparison, and cloud-based monitoring.

For individual screenshot descriptions, refer to [Results and Testing](documentation/results.md).

## Documentation

The `documentation/` directory contains detailed technical information about the system.

| Document | Description |
|:--|:--|
| [System Architecture](documentation/system-architecture.md) | Explains the overall system architecture, functional blocks, communication interfaces, and firmware organization. |
| [Hardware Setup](documentation/hardware-setup.md) | Describes the hardware components, circuit connections, pin assignments, and power requirements. |
| [Working Principle](documentation/working-principle.md) | Explains sensor acquisition, signal processing, threshold detection, voice alert operation, and ThingSpeak communication. |
| [Results](documentation/results.md) | Presents and explains the Serial Monitor, Serial Plotter, and ThingSpeak observations for both firmware versions. |
| [Limitations and Future Improvements](documentation/limitations-and-future-improvements.md) | Discusses current engineering limitations and possible improvements in sensing, signal processing, firmware, communication, and hardware design. |


## Software and Tools

| Tool / Technology | Application |
|:--|:--|
| Arduino IDE | Firmware development and ESP32 programming |
| C++ | Embedded firmware implementation |
| ESP32 | Main microcontroller platform |
| DFRobot DFPlayer Mini Library | Audio module interfacing |
| Wi-Fi | Wireless data communication |
| ThingSpeak | IoT data visualization |
| Serial Monitor / Plotter | Firmware debugging and signal observation |

## Setup and Usage

### Hardware Setup

1. Assemble the circuit according to the schematic provided in `hardware/schematic/`.
2. Connect the KY-038 sensor, DFPlayer Mini, speaker, and LED to the ESP32.
3. Insert a microSD card containing the prerecorded audio file `0001.mp3` into the DFPlayer Mini.
4. Ensure that the hardware modules share a common ground and have suitable power supplies.

### Firmware Configuration

1. Open the required `.ino` file from the `firmware/` directory in Arduino IDE.
2. Install the required DFPlayer Mini library.
3. Configure the Wi-Fi SSID and password in the firmware.
4. Configure the ThingSpeak Write API Key.
5. Select the appropriate ESP32 board and serial port.
6. Upload the firmware to the ESP32.

**Important:** Replace all credential placeholders with your own values. Do not commit Wi-Fi passwords or ThingSpeak API keys to the repository.

### Monitoring

- Open the Arduino Serial Monitor to observe sensor readings and firmware messages.
- Use the Serial Plotter to visualize sensor-value variations.
- Configure the ThingSpeak channel to view the uploaded measurements.

## Limitations

The current prototype uses a low-cost KY-038 sound sensor and an approximate sound-level conversion method. Its output is not suitable for certified or precision SPL measurement.

Additional limitations include fixed detection thresholds, basic alert scheduling, and dependence on Wi-Fi availability for cloud monitoring.

Further engineering improvements are discussed in [Limitations and Future Improvements](documentation/limitations-and-future-improvements.md).

## License

This project is distributed under the license specified in the [`LICENSE`](LICENSE) file. Refer to that file for the applicable terms and conditions.

---

<p align="center">
  <b>Embedded Systems | ESP32 | Sensor Interfacing | Signal Processing | IoT</b>
</p>