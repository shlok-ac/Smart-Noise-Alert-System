# Hardware Setup

## 1. Hardware Overview

The system is built around an ESP32 development board interfaced with a KY-038 sound sensor, DFPlayer Mini audio module, speaker and LED.

The ESP32 handles sound measurement, threshold detection, alert control and wireless communication.

## 2. Hardware Components


| Component | Quantity | Purpose |
|:--|:--:|:--|
| ESP32 Development Board &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Main controller |
| KY-038 Sound Sensor &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Ambient sound detection |
| DFPlayer Mini &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Audio playback |
| 8 Ω Speaker &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Voice alert output |
| LED &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Visual alert indication |
| 220 Ω Resistor &nbsp;&nbsp; | 1 &nbsp;&nbsp; | LED current limiting |
| 1 kΩ Resistor &nbsp;&nbsp; | 1 &nbsp;&nbsp; | DFPlayer UART input interface |
| 2 kΩ Resistor &nbsp;&nbsp; | 1 &nbsp;&nbsp; | DFPlayer UART voltage divider |
| microSD Card &nbsp;&nbsp; | 1 &nbsp;&nbsp; | Stores prerecorded voice alert |
| Connecting Wires &nbsp;&nbsp; | As required &nbsp;&nbsp; | Electrical connections |
| 5 V USB Supply &nbsp;&nbsp; | 1 &nbsp;&nbsp; | System power supply |

## 3. Circuit Schematic

The circuit connections are illustrated in the following schematic.

![Circuit Schematic](../hardware/schematic/circuit_diagram.png)

## 4. Pin Connections

### 4.1 KY-038 Sound Sensor

| KY-038 Pin | ESP32 Connection |
|---|---|
| AO | GPIO35 |
| VCC | 3.3 V |
| GND | GND |
| DO | Not connected |

The analogue output is connected to GPIO35, allowing the ESP32 to read the sensor signal.

### 4.2 DFPlayer Mini

| DFPlayer Mini Pin | ESP32 / Connection |
|---|---|
| VCC | 5 V |
| GND | GND |
| RX | GPIO17 (TX2), through the resistor network |
| TX | GPIO16 (RX2) |
| SPK1 | Speaker terminal 1 |
| SPK2 | Speaker terminal 2 |

The ESP32 communicates with the DFPlayer Mini through UART2 at 9600 baud.

A 1 kΩ and 2 kΩ resistor network is used on the ESP32 TX-to-DFPlayer RX connection as shown in the schematic.

### 4.3 LED Indicator

| LED Connection | Connection |
|---|---|
| Anode | ESP32 GPIO25 |
| Cathode | GND through a 220 Ω resistor |

The LED provides a visual indication when the system enters the alert state.

### 4.4 Speaker

The 8 Ω speaker is connected directly to the DFPlayer Mini's SPK1 and SPK2 output terminals.

The speaker reproduces the prerecorded voice alert stored on the microSD card.

## 5. Power Supply

The system uses a 5 V USB power supply.

- The ESP32 development board receives 5 V through its VIN connection.
- The DFPlayer Mini receives 5 V through its VCC pin.
- The KY-038 sensor is powered from the ESP32 3.3 V output.
- All modules share a common ground.

The sensor analogue output must remain within the ESP32's permitted input voltage range.

## 6. Audio File Configuration

The prerecorded voice alert is stored on the microSD card inserted into the DFPlayer Mini.

The audio file must use the following naming convention:

```text
0001.mp3
```

The firmware uses the DFPlayer Mini command `player.play(1)` to play this file.

## 7. Hardware Implementation

The assembled prototype is shown below.

![Hardware Implementation](../hardware/prototype/hardware_implementation.jpg)

The components are assembled on a perforated prototyping board and interconnected according to the circuit schematic.

