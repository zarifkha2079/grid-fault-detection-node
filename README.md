# Grid Fault Detection Node

A real-time power grid monitoring system built on Arduino Mega 2560 that detects voltage anomalies and overcurrent events on AC lines. Designed as a low-cost, embeddable fault detection node for distribution-level monitoring applications.

---

## Overview

Grid faults — including voltage sags, swells, and overcurrent conditions — can cause cascading failures in power distribution systems. This project implements a standalone sensor node capable of continuously sampling AC voltage and current, computing RMS values in real time, and flagging fault conditions against configurable thresholds.

The hardware has been laid out as a custom PCB designed in KiCad, replacing the original breadboard prototype.

---

## Features

- Real-time AC RMS voltage monitoring via ZMPT101B voltage transformer module
- Real-time AC RMS current monitoring via ACS712 Hall-effect current sensor
- Fault detection for overvoltage, undervoltage, and overcurrent conditions
- Serial output of voltage, current, and fault status at configurable sample rates
- KiCad schematic and PCB layout included

---

## Hardware

| Component | Part | Notes |
|-----------|------|-------|
| Microcontroller | Arduino Mega 2560 | Primary compute and ADC |
| Voltage Sensor | ZMPT101B | Isolated AC voltage measurement |
| Current Sensor | ACS712 (30A variant) | Hall-effect, analog output |
| Power Supply | 5V regulated | From USB or external barrel jack |

### Wiring Summary

- **ZMPT101B** analog output → Arduino Mega `A0`
- **ACS712** analog output → Arduino Mega `A1`
- Both sensors powered from Arduino 5V and GND rails

---

## Software

### Dependencies

- Arduino IDE 1.8+ or Arduino CLI
- No external libraries required — all signal processing is implemented from scratch

### How It Works

The firmware samples both sensor outputs at high frequency, computes windowed RMS values, and compares them against fault thresholds defined at the top of the sketch.

```cpp
// Configurable thresholds (adjust to your grid nominal values)
#define VOLTAGE_NOMINAL    120.0   // V RMS
#define VOLTAGE_OVERVOLT   126.0   // +5% swell threshold
#define VOLTAGE_UNDERVOLT  114.0   // -5% sag threshold
#define CURRENT_MAX        20.0    // A RMS overcurrent threshold

#define SAMPLE_WINDOW      20      // ms per RMS window (1 cycle @ 50Hz)
```

Serial output (9600 baud) reports once per window:

```
V_RMS: 119.4 V  |  I_RMS: 4.2 A  |  STATUS: NORMAL
V_RMS: 128.1 V  |  I_RMS: 4.3 A  |  STATUS: FAULT [OVERVOLT]
```

---

## PCB Design

The KiCad project files are located in `/pcb/`. The design consolidates the Arduino shield footprint, both sensor connectors, and decoupling capacitors onto a single board.

```
/pcb/
├── grid-fault-node.kicad_sch    # Schematic
├── grid-fault-node.kicad_pcb    # PCB layout
├── grid-fault-node.kicad_pro    # Project file
└── gerbers/                     # Fabrication-ready Gerber files
```

Layer stackup: 2-layer FR4, 1oz copper, standard 1.6mm thickness. Compatible with JLCPCB and PCBWay design rules.

---

## Repository Structure

```
grid-fault-detection-node/
├── firmware/
│   └── grid_fault_node/
│       └── grid_fault_node.ino
├── pcb/
│   ├── grid-fault-node.kicad_sch
│   ├── grid-fault-node.kicad_pcb
│   ├── grid-fault-node.kicad_pro
│   └── gerbers/
├── docs/
│   ├── schematic.pdf
│   └── wiring-diagram.png
└── README.md
```

---

## Getting Started

1. **Clone the repo**
   ```bash
   git clone https://github.com/your-username/grid-fault-detection-node.git
   ```

2. **Flash the firmware**
   Open `firmware/grid_fault_node/grid_fault_node.ino` in Arduino IDE, select **Arduino Mega 2560** as the target board, and upload.

3. **Wire up the sensors**
   Connect the ZMPT101B and ACS712 per the wiring summary above. Ensure your AC signal path is properly isolated before powering on.

4. **Monitor output**
   Open Serial Monitor at **9600 baud**. Fault events will be printed in real time.

> ⚠️ **Safety Note:** This project interfaces with AC mains voltage. The ZMPT101B provides galvanic isolation, but exercise appropriate caution. Do not probe live AC circuits without proper equipment and training.

---

## Background

This project was developed as part of an independent study in power systems and embedded sensing. The broader motivation is applying low-cost microcontroller platforms to grid edge monitoring — a problem space relevant to microgrid management, fault localization in distribution networks, and HVDC systems.

---

## Future Work

- Add SD card logging for post-event analysis
- Implement FFT-based harmonic distortion detection
- Explore STM32 migration for higher ADC resolution and faster sampling
- Add wireless (LoRa or ESP8266) for remote fault alerting

---

## License

MIT License. See `LICENSE` for details.
