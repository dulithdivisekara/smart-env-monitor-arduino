<p align="center">
  <a href="https://www.tinkercad.com/things/ak4nGs7eAWY" target="_blank" rel="noopener noreferrer">
    <img src="assets/logo.png" width="120" alt="Smart Environmental Monitoring & Automation Logo" />
  </a>
</p>

<h1 align="center">Smart Environmental Monitoring &amp; Automation System</h1>

<p align="center">
  Arduino Uno R3 sensor acquisition and independent actuator control (DC cooling fan, LED lighting, and piezo alarm) built and simulated in Tinkercad Circuits.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Board-Arduino%20Uno%20R3-00979D?style=flat-square" alt="Arduino Uno R3">
  <img src="https://img.shields.io/badge/Simulator-Tinkercad%20Circuits-2563EB?style=flat-square" alt="Tinkercad Circuits">
  <img src="https://img.shields.io/badge/Language-C%2B%2B%20(Arduino)-00599C?style=flat-square" alt="C++">
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-16A34A?style=flat-square" alt="MIT License"></a>
</p>

<p align="center">
  <a href="#overview">Overview</a> &bull;
  <a href="#architecture--hardware">Hardware</a> &bull;
  <a href="#circuit--simulation-screenshots">Screenshots</a> &bull;
  <a href="#project-structure">Structure</a> &bull;
  <a href="#build--simulation">Build</a> &bull;
  <a href="#verification-results">Verification</a> &bull;
  <a href="#contributing">Contributing</a> &bull;
  <a href="#license">License</a>
</p>

## Overview

This personal embedded systems project demonstrates closed-loop environmental monitoring and automated actuation on an **Arduino Uno R3** (`ATmega328P`). A `TMP36` analog temperature sensor and a photoresistor (`LDR`) voltage divider feed 10-bit ADC channels (`A0`, `A1`), driving three independent outputs:

- **Cooling Fan (`D9`):** DC motor switched via a `2N2222` NPN low-side transistor (`1 kΩ` base resistor) and `1N4007` flyback diode when temperature reaches `>= 30.0 °C`.
- **Lighting (`D6`):** LED driven through a `220 Ω` current-limiting resistor when ambient light drops to `<= 500` ADC (`<= 49%` relative intensity).
- **High-Temperature Alarm (`D8`):** Piezo buzzer driven at `1 kHz` via `tone()` (`100 Ω` series resistor) when temperature reaches `>= 40.0 °C`.
- **Serial Telemetry:** Non-blocking `millis()` reporting every `2000 ms` at `9600` baud showing temperature (`°C`), raw LDR ADC, relative light (`%`), and all actuator states.

Interactive Tinkercad Circuit: https://www.tinkercad.com/things/ak4nGs7eAWY

## Architecture & Hardware

<p align="center">
  <img src="docs/system_architecture.png" width="760" alt="System Architecture Diagram">
</p>

| Arduino Pin | Component | Supporting Parts | Control / Electrical Role |
| :--- | :--- | :--- | :--- |
| `5V` / `GND` | Breadboard Rails | Color-coded jumpers | Regulated `5 V` supply and common ground reference |
| `A0` | `TMP36` Sensor | Direct `Vout` | `10 mV/°C` linear output (`500 mV` at `0 °C`) |
| `A1` | Photoresistor (`LDR`) | `10 kΩ` pull-down resistor | Ratiometric divider (`54` ADC dark to `974` ADC bright) |
| `D6` | Lighting LED | `220 Ω` resistor | `ON` when `ldrRaw <= 500`, `OFF` when `> 500` |
| `D8` | Piezo Buzzer | `100 Ω` resistor | `1 kHz` tone when `tempC >= 40.0 °C` |
| `D9` | DC Motor (Fan) | `1 kΩ` base R, `2N2222` NPN, `1N4007` diode | Low-side transistor switch + flyback protection (`>= 30.0 °C`) |

See [docs/pinout_and_design.md](docs/pinout_and_design.md) for current calculations and component rationales.

## Circuit & Simulation Screenshots

### Non-Overlapping Breadboard Layout

<p align="center">
  <img src="screenshots/circuit_overview.png" width="760" alt="Tinkercad Breadboard Circuit Overview">
</p>

### Live Simulation Evidence

| Normal Operation (`25 °C`, High Light) | Low Light Trigger (`25 °C`, Low Light) |
| :---: | :---: |
| <img src="screenshots/test1_25C_high_light.png" width="380" alt="Test 1"> | <img src="screenshots/test2_25C_low_light.png" width="380" alt="Test 2"> |
| **Fan Threshold (`30 °C`, High Light)** | **Pre-Alarm + Low Light (`38 °C`, Low Light)** |
| <img src="screenshots/test3_30C_high_light.png" width="380" alt="Test 3"> | <img src="screenshots/test4_38C_low_light.png" width="380" alt="Test 4"> |
| **All Actuators Active (`42 °C`, Low Light)** | **High Temp + Bright Light (`46 °C`, High Light)** |
| <img src="screenshots/test5_42C_low_light.png" width="380" alt="Test 5"> | <img src="screenshots/test6_46C_high_light.png" width="380" alt="Test 6"> |

## Project Structure

```text
.
├── CODE_OF_CONDUCT.md                      # Community behavior standards
├── CONTRIBUTING.md                         # Contribution and compile-check workflow
├── LICENSE                                 # MIT License
├── README.md                               # Project overview and verification results
├── SECURITY.md                             # Hardware safety and vulnerability policy
├── docs/
│   ├── pinout_and_design.md                # Pin map and component calculations
│   └── system_architecture.png             # High-level signal flow diagram
├── firmware/
│   └── smart_env_monitor/
│       └── smart_env_monitor.ino           # Arduino Uno sketch (5-sample burst ADC + millis)
└── screenshots/
    ├── circuit_overview.png                # Full non-overlapping Tinkercad circuit
    ├── test1_25C_high_light.png            # Fan OFF / LED OFF / Buzzer OFF
    ├── test2_25C_low_light.png             # Fan OFF / LED ON  / Buzzer OFF
    ├── test3_30C_high_light.png            # Fan ON  / LED OFF / Buzzer OFF
    ├── test4_38C_low_light.png             # Fan ON  / LED ON  / Buzzer OFF
    ├── test5_42C_low_light.png             # Fan ON  / LED ON  / Buzzer ON
    └── test6_46C_high_light.png            # Fan ON  / LED OFF / Buzzer ON
```

## Build & Simulation

### Prerequisites
- [Arduino CLI](https://arduino.github.io/arduino-cli/) with `arduino:avr` core (`arduino-cli core install arduino:avr`)
- Or [Tinkercad Circuits](https://www.tinkercad.com/circuits) for browser-based simulation

### Compile Locally
```bash
git clone https://github.com/dulithdivisekara/smart-env-monitor-arduino.git
cd smart-env-monitor-arduino
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/smart_env_monitor
```

## Verification Results

All six test cases were verified in Tinkercad Circuits with `9600` baud Serial Monitor logging:

| Test | Input Conditions | Expected (Fan / LED / Buzzer) | Observed Serial Monitor Output | Status |
| :---: | :--- | :--- | :--- | :---: |
| 1 | `25 °C` (`24.8 °C`), High Light (`974` / `95%`) | `OFF / OFF / OFF` | `16s \| 24.8 C \| 974 \| 95% \| Fan: OFF \| LED: OFF \| Buzzer: OFF` | Pass |
| 2 | `25 °C` (`24.8 °C`), Low Light (`54` / `5%`) | `OFF / ON / OFF` | `50s \| 24.8 C \| 54 \| 5% \| Fan: OFF \| LED: ON \| Buzzer: OFF` | Pass |
| 3 | `30 °C` (`31.1 °C`), High Light (`974` / `95%`) | `ON / OFF / OFF` | `147s \| 31.1 C \| 974 \| 95% \| Fan: ON \| LED: OFF \| Buzzer: OFF` | Pass |
| 4 | `38 °C` (`38.0 °C`), Low Light (`54` / `5%`) | `ON / ON / OFF` | `220s \| 38.0 C \| 54 \| 5% \| Fan: ON \| LED: ON \| Buzzer: OFF` | Pass |
| 5 | `42 °C` (`41.9 °C`), Low Light (`54` / `5%`) | `ON / ON / ON` | `318s \| 41.9 C \| 54 \| 5% \| Fan: ON \| LED: ON \| Buzzer: ON` | Pass |
| 6 | `46 °C` (`45.8 °C`), High Light (`974` / `95%`) | `ON / OFF / ON` | `330s \| 45.8 C \| 974 \| 95% \| Fan: ON \| LED: OFF \| Buzzer: ON` | Pass |

## Contributing

Contributions are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) and [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) before opening a pull request, and review [SECURITY.md](SECURITY.md) for hardware safety notes.

## License

This project is licensed under the [MIT License](LICENSE).
