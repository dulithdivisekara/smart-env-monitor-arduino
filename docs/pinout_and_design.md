# Circuit Design & Pinout Specification

**Project:** Smart Environmental Monitoring and Automation System  
**Target MCU:** Arduino Uno (`ATmega328P`, 5 V logic, 10-bit ADC `0–1023`)  
**Firmware:** [smart_env_monitor.ino](../firmware/smart_env_monitor/smart_env_monitor.ino)

## Pin Connections

| Arduino Uno Pin | Direction | Connected Component | Supporting Components | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| `5V` / `GND` | Power | Breadboard `+` / `-` rails | — | Regulated 5 V sensor & logic supply, common ground |
| `A0` | Analog In | TMP36 Temperature Sensor (`Vout`) | `VCC` $\rightarrow$ `5V`, `GND` $\rightarrow$ `GND` | Analog voltage proportional to °C ($10\text{ mV}/^\circ\text{C}$, $500\text{ mV}$ at $0^\circ\text{C}$) |
| `A1` | Analog In | Photoresistor (LDR) divider | `10 kΩ` pull-down resistor to `GND` | Light intensity voltage divider (higher ADC = brighter) |
| `D6` | Digital Out | Lighting LED (Anode `+`) | `220 Ω` series current-limiting resistor | Ambient lighting indicator; cathode to `GND` |
| `D8` | Digital Out | Piezo Buzzer (`+`) | `100 Ω` series resistor | 1 kHz high-temperature alarm (`tone()` / `noTone()`) |
| `D9` | Digital Out | DC Motor (Cooling Fan) driver | `1 kΩ` base resistor, `2N2222` NPN BJT, `1N4007` flyback diode | Low-side transistor switch; motor never driven directly from `D9` |

## Supporting Component Justifications

1. **NPN Transistor (`2N2222`) + `1 kΩ` Base Resistor (Motor Driver):**  
   An Arduino Uno I/O pin is rated for a maximum of `40 mA` (recommended `20 mA`), whereas a DC motor draws `100–300 mA` under load and higher stall/inrush current. Driving the motor via a `2N2222` NPN transistor in low-side switching configuration isolates the MCU pin. The `1 kΩ` base resistor limits base current to $I_B \approx (5.0 - 0.7)/1000 = 4.3\text{ mA}$, safely saturating the transistor without overloading `D9`.
2. **Flyback Diode (`1N4007`) Across Motor Terminals:**  
   Connected in reverse bias (cathode to `+5V`, anode to transistor collector). When the transistor turns OFF, inductive energy stored in the motor windings generates a high-voltage reverse-polarity spike (back-EMF); the diode provides a safe recirculation path, protecting the transistor and Arduino from voltage damage.
3. **`10 kΩ` Pull-Down Resistor (LDR Voltage Divider):**  
   Forms a ratiometric voltage divider with the LDR: $V_{A1} = 5.0 \times \frac{R_{\text{pd}}}{R_{\text{LDR}} + R_{\text{pd}}}$. Because $R_{\text{LDR}}$ decreases as illuminance increases, $V_{A1}$ rises monotonically with brightness. A `10 kΩ` resistor places the mid-scale transition squarely within indoor/ambient lighting ranges.
4. **`220 Ω` LED Current-Limiting Resistor:**  
   For a standard red/green LED ($V_F \approx 2.0\text{ V}$), limits forward current to $I_F = (5.0 - 2.0)/220 \approx 13.6\text{ mA}$, protecting both the LED and `D6`.
5. **`100 Ω` Piezo Series Resistor:**  
   Damps capacitive current spikes when `D8` toggles at `1 kHz` via `tone()`.
