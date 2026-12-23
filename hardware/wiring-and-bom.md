# Hardware Wiring & Bill of Materials

## Bill of Materials (BOM)

| Qty | Component | Role |
|---:|---|---|
| 1 | **NodeMCU v1.0 (ESP8266 ESP-12E)** | Microcontroller with built-in Wi-Fi |
| 1 | **MQ-135 Gas Sensor Module** | Detects NH₃, NOₓ, alcohol, benzene, smoke, CO₂ trends |
| 1 | **DHT22 (AM2302)** *(or DHT11)* | Digital temperature & relative humidity sensor |
| 1 | Breadboard (400/830 tie-point) | Solderless prototyping |
| — | Male-to-Female / Male-to-Male Jumper Wires | Interconnections |
| 1 | Micro-USB Cable + 5V 1A/2A Adapter | Power supply |
| Opt. | Status LED + 220 Ω resistor | Visual pollution alert indicator |

## Pinout / Wiring Table

| Sensor | Sensor Pin | NodeMCU ESP8266 Pin | Notes |
|---|---|---|---|
| **MQ-135** | `VCC` | `VIN` / `VU` (5V) | Internal heater requires **5V** |
| **MQ-135** | `GND` | `GND` | Common ground |
| **MQ-135** | `A0` | `A0` | Analog air quality reading *(use voltage divider if `A0` output exceeds 3.3V)* |
| **DHT22** | `VCC` | `3V3` (3.3V) | Logic-safe 3.3V supply |
| **DHT22** | `DATA` | `D2` (`GPIO4`) | Pull-up resistor (4.7 kΩ–10 kΩ) if bare sensor without breakout board |
| **DHT22** | `GND` | `GND` | Common ground |

## Real-Device Safety Notes
- **Voltage divider on `MQ-135 A0`:** Some NodeMCU dev boards already divide `A0` down from `3.3V` to `1.0V` max for the ESP8266 ADC — verify your module's max `A0` output under high gas exposure so you don't clip or damage the ADC.
- **Warm-up time:** Allow the MQ-135 heater to stabilize for 24–48 hours before first calibration and a few minutes after each cold boot.
- **Never power the MQ-135 heater from `3V3`:** Insufficient voltage prevents the sensor heater from reaching operating temperature and gives flat/inaccurate readings.
