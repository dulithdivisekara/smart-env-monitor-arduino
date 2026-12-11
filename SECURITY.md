# Security Policy

## Supported Versions

| Version | Supported |
| :--- | :--- |
| `1.0.x` | Yes |

## Hardware & Electrical Safety

- **Never drive a DC motor directly from an Arduino Uno I/O pin.** ATmega328P pins are rated for `40 mA` absolute maximum (`20 mA` recommended). Always use a transistor/MOSFET driver stage and a reverse-biased flyback diode across inductive loads.
- When building on physical hardware, add a `100 nF` decoupling capacitor across the TMP36 power pins and power high-current motors from an external regulated supply sharing a common ground with the Arduino.

## Reporting Issues

If you discover a firmware bug, electrical hazard in the schematic, or security concern, please open an issue on GitHub or contact `dulithmdivisekara@gmail.com`.
