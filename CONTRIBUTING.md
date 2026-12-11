# Contributing

Contributions, hardware improvements, and bug fixes are welcome.

## Workflow

1. Fork the repository and create a topic branch from `main`.
2. Make your changes and keep hardware wiring changes synchronized with `docs/pinout_and_design.md`.
3. Verify that the Arduino sketch compiles cleanly with zero warnings in your code:
   ```bash
   arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/smart_env_monitor
   ```
4. If you modify sensor thresholds or actuator logic, test the behavior in Tinkercad Circuits (or on an Arduino Uno) and include Serial Monitor output in your pull request description.
5. Open a pull request against `main` with a clear summary of your changes.

## Code Style

- Omit `#include <Arduino.h>` in `.ino` files so the sketch remains compatible with both `arduino-cli` and Tinkercad's preprocessor.
- Use non-blocking `millis()` timing instead of long `delay()` calls in `loop()`.
- Document any resistor, transistor, or diode value changes in `docs/pinout_and_design.md`.
