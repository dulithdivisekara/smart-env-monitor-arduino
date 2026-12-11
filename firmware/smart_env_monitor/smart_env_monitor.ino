/*
 * Smart Environmental Monitoring and Automation System
 * Author: Dulith Divisekara
 * Target Board: Arduino Uno R3 (ATmega328P, 5V logic, 10-bit ADC)
 *
 * Hardware Connections:
 *   A0  - TMP36 Temperature Sensor Vout (VCC=5V, GND=GND)
 *   A1  - LDR Voltage Divider midpoint (LDR to 5V, 10kOhm pull-down to GND)
 *   D6  - Lighting LED via 220 Ohm current-limiting resistor
 *   D8  - Piezo Buzzer via 100 Ohm series resistor
 *   D9  - Cooling Fan (DC Motor) via 1kOhm base resistor -> 2N2222 NPN BJT
 *         with 1N4007 flyback diode across motor terminals
 */

// Pin Definitions (Arduino.h is auto-included by Arduino IDE & Tinkercad)
const uint8_t PIN_TMP36  = A0;
const uint8_t PIN_LDR    = A1;
const uint8_t PIN_LED    = 6;
const uint8_t PIN_BUZZER = 8;
const uint8_t PIN_FAN    = 9;

// Calibration & Threshold Constants
const float         ADC_REF_VOLTAGE    = 5.0f;
const float         ADC_MAX_COUNTS     = 1023.0f;
const uint8_t       ADC_SAMPLE_COUNT   = 5;       // Burst samples for noise reduction
const float         TEMP_FAN_ON_C      = 30.0f;   // Fan ON at >= 30.0 C
const float         TEMP_BUZZER_ON_C   = 40.0f;   // Alarm ON at >= 40.0 C
const int           LIGHT_THRESHOLD    = 500;     // <= 500 => Low Light (LED ON)
const unsigned int  BUZZER_FREQ_HZ     = 1000;    // Audible 1 kHz alarm tone
const unsigned long REPORT_INTERVAL_MS = 2000UL;  // Serial Monitor interval (2 s)

unsigned long lastReportMs = 0UL;

/**
 * Reads an analog channel using a short burst average to suppress
 * single-sample ADC jitter while preserving responsiveness.
 */
int readAveragedAdc(uint8_t pin, uint8_t samples) {
  long sum = 0;
  for (uint8_t i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delay(2);
  }
  return (int)(sum / samples);
}

/**
 * Converts a 10-bit TMP36 ADC reading to degrees Celsius.
 * TMP36 transfer function: Vout = 0.5V + 10mV/C => T(C) = (Vout - 0.5) * 100
 */
float convertTmp36ToCelsius(int adcValue) {
  float voltage = (adcValue * ADC_REF_VOLTAGE) / ADC_MAX_COUNTS;
  return (voltage - 0.5f) * 100.0f;
}

/**
 * Converts a 10-bit LDR voltage-divider ADC reading to relative light (%).
 * Pull-down topology: higher ADC count corresponds to higher light intensity.
 */
int convertLdrToPercent(int adcValue) {
  long pct = ((long)adcValue * 100L) / 1023L;
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return (int)pct;
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_FAN, OUTPUT);

  digitalWrite(PIN_LED, LOW);
  digitalWrite(PIN_FAN, LOW);
  noTone(PIN_BUZZER);

  Serial.begin(9600);
  Serial.println(F("=== Smart Environmental Monitoring & Automation System ==="));
  Serial.println(F("Thresholds: Fan >= 30.0 C | Buzzer >= 40.0 C | LED <= 500 ADC"));
  Serial.println(F("Time(s) | Temp(C) | LDR(ADC) | Light(%) | Fan | LED | Buzzer"));
}

void loop() {
  // 1. Sensor Acquisition
  int   tmpRaw  = readAveragedAdc(PIN_TMP36, ADC_SAMPLE_COUNT);
  float tempC   = convertTmp36ToCelsius(tmpRaw);
  int   ldrRaw  = readAveragedAdc(PIN_LDR, ADC_SAMPLE_COUNT);
  int   lightPct = convertLdrToPercent(ldrRaw);

  // 2. Independent Automated Control Logic
  bool fanOn    = (tempC >= TEMP_FAN_ON_C);
  bool buzzerOn = (tempC >= TEMP_BUZZER_ON_C);
  bool ledOn    = (ldrRaw <= LIGHT_THRESHOLD);  // Explicit boundary: <= threshold => ON

  digitalWrite(PIN_FAN, fanOn ? HIGH : LOW);
  digitalWrite(PIN_LED, ledOn ? HIGH : LOW);

  if (buzzerOn) {
    tone(PIN_BUZZER, BUZZER_FREQ_HZ);
  } else {
    noTone(PIN_BUZZER);
  }

  // 3. Non-Blocking Periodic Serial Monitor Reporting (every 2000 ms)
  unsigned long now = millis();
  if ((unsigned long)(now - lastReportMs) >= REPORT_INTERVAL_MS) {
    lastReportMs = now;

    Serial.print(now / 1000UL);
    Serial.print(F("s | "));
    Serial.print(tempC, 1);
    Serial.print(F(" C | "));
    Serial.print(ldrRaw);
    Serial.print(F(" | "));
    Serial.print(lightPct);
    Serial.print(F("% | Fan: "));
    Serial.print(fanOn ? F("ON") : F("OFF"));
    Serial.print(F(" | LED: "));
    Serial.print(ledOn ? F("ON") : F("OFF"));
    Serial.print(F(" | Buzzer: "));
    Serial.println(buzzerOn ? F("ON") : F("OFF"));
  }
}
