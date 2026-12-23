# Air Quality Monitoring System (IoT)

**B.Sc. Computer Science — Final Year Project (Semester VI, 2024–25)**

| Field | Details |
|---|---|
| **Author** | Sahil Rishikesh Shukla *(Roll No. `2425038`)* |
| **Project Guide** | Ms. Shreya Tiwari |
| **HOD / Incharge** | Ms. Laxmi Jeswani |
| **Institution** | Seva Sadan's R. K. Talreja College of Arts, Science & Commerce, Ulhasnagar (University of Mumbai) |
| **Full Report** | [`docs/project-report.pdf`](docs/project-report.pdf) *(41 pages)* |

---

## Overview

An affordable, real-time **IoT-based Air Quality Monitoring System** powered by a **NodeMCU ESP8266** microcontroller, **MQ-135** air quality gas sensor, and **DHT22** temperature & humidity sensor. Sensor readings are streamed continuously over Wi-Fi to the **Arduino IoT Cloud**, enabling remote visualization, live dashboards, and threshold-based pollution alerts via web and mobile interfaces.

### Key Features
- **Real-Time Telemetry:** Continuous sampling of temperature (°C), relative humidity (%), and air quality index approximation (PPM).
- **Cloud Dashboard:** Live gauges, historical trend charts, and formatted status messages via **Arduino IoT Cloud**.
- **Low-Cost & Scalable:** Built on widely available hobbyist modules and expandable to additional gas/PM2.5 sensors (e.g., MQ-7, SDS011/PMS5003).
- **Error Handling:** Built-in `isnan()` checks alert via Serial Monitor if the DHT22 sensor disconnects or fails to respond.

---

## System Architecture

```mermaid
flowchart LR
    subgraph Sensors["1. Sensor Layer"]
        MQ["MQ-135 Gas Sensor\n(CO2, NH3, NOx, Benzene)"]
        DHT["DHT22 Sensor\n(Temperature & Humidity)"]
    end

    subgraph MCU["2. Processing Layer"]
        ESP["NodeMCU ESP8266\n(A0 Analog · GPIO4/D2 Digital)\nWi-Fi MCU"]
    end

    subgraph Cloud["3. Cloud & Presentation Layer"]
        AIC["Arduino IoT Cloud\n(Properties & History)"]
        UI["Web / Mobile Dashboard\n& Threshold Alerts"]
    end

    MQ -->|"Analog (A0)"| ESP
    DHT -->|"Digital (GPIO4 / D2)"| ESP
    ESP -->|"Wi-Fi / MQTT-TLS"| AIC
    AIC --> UI
```

## Runtime Workflow (Data Flow)

```mermaid
flowchart TD
    Start(["Power On / Boot"]) --> Init["Initialize Serial, IoT Cloud & DHT22"]
    Init --> Connect{"Connected to\nWi-Fi & Cloud?"}
    Connect -- No --> Retry["Retry Connection"]
    Retry --> Connect
    Connect -- Yes --> Read["Read DHT22 (Temp, Humidity)\n& MQ-135 (Analog A0)"]
    Read --> Valid{"DHT22 Reading\nValid?"}
    Valid -- No --> Err["Log Wiring Error\nto Serial Monitor"]
    Valid -- Yes --> Map["Compute Air Quality\nEstimate (PPM) & Format Message"]
    Err --> Map
    Map --> Push["ArduinoCloud.update()\nSend Telemetry to Dashboard"]
    Push --> Wait["Delay 2s"]
    Wait --> Read
```

## Logical Class Diagram

```mermaid
classDiagram
    class MQ135Sensor {
        +int analogPin = A0
        +readRaw() int
        +estimatePPM() float
    }
    class DHT22Sensor {
        +int digitalPin = 4
        +readTemperature() float
        +readHumidity() float
    }
    class ESP8266Controller {
        +setup()
        +loop()
        +validateReadings() bool
        +publishTelemetry()
    }
    class ArduinoIoTCloud {
        +float temperature
        +float humidity
        +float airquality
        +String message
        +update()
    }
    class UserDashboard {
        +viewLiveMetrics()
        +viewHistory()
        +receiveAlerts()
    }

    MQ135Sensor --> ESP8266Controller : supplies gas reading
    DHT22Sensor --> ESP8266Controller : supplies temp/humidity
    ESP8266Controller --> ArduinoIoTCloud : syncs properties
    ArduinoIoTCloud --> UserDashboard : renders gauges & alerts
```

---

## Hardware & Software Stack

| Layer | Component / Tool |
|---|---|
| **Microcontroller** | NodeMCU v1.0 (**ESP8266** Wi-Fi) — *ESP32 recommended for future expansion* |
| **Air Quality Sensor** | **MQ-135** (detects NH₃, NOₓ, alcohol, benzene, smoke, CO₂ trends) |
| **Temp / Humidity Sensor** | **DHT22** *(AM2302)* — or DHT11 as budget fallback |
| **Prototyping** | Breadboard, jumper wires, USB 5V power supply |
| **Firmware IDE** | Arduino IDE (`C / C++`), `DHT sensor library`, `ArduinoIoTCloud` |
| **Cloud Platform** | [Arduino IoT Cloud](https://create.arduino.cc/iot) |

Full wiring pinout & Bill of Materials: [`hardware/wiring-and-bom.md`](hardware/wiring-and-bom.md)

---

## Repository Structure

```text
air-quality-monitoring-system-iot/
├── docs/
│   └── project-report.pdf                # Full 41-page B.Sc. CS Sem VI final report
├── firmware/
│   └── air_quality_monitor/
│       ├── air_quality_monitor.ino       # Main Arduino IoT Cloud sketch
│       ├── thingProperties.h.example     # Cloud variable configuration template
│       └── arduino_secrets.h.example     # Wi-Fi & device secret template
└── hardware/
    └── wiring-and-bom.md                 # Pin connections, voltage notes & BOM
```

---

## Getting Started (Firmware Setup)

1. Open [Arduino IoT Cloud](https://create.arduino.cc/iot) and create a new **Thing** associated with your **ESP8266 NodeMCU** device.
2. Add the 4 cloud variables listed in [`firmware/air_quality_monitor/thingProperties.h.example`](firmware/air_quality_monitor/thingProperties.h.example):
   - `temperature` (`float`, Read-Only)
   - `humidity` (`float`, Read-Only)
   - `airquality` (`float`, Read-Only)
   - `message` (`String`, Read-Only)
3. Copy `arduino_secrets.h.example` → `arduino_secrets.h` (git-ignored) and fill in your Wi-Fi SSID, password, and Arduino Device Key.
4. Install the **`DHT sensor library`** (Adafruit) and **`ArduinoIoTCloud`** libraries in Arduino IDE.
5. Wire the sensors per [`hardware/wiring-and-bom.md`](hardware/wiring-and-bom.md), select **NodeMCU 1.0 (ESP-12E Module)**, and upload [`air_quality_monitor.ino`](firmware/air_quality_monitor/air_quality_monitor.ino).

> **Calibration Note:** The sketch estimates air quality with `map(analogRead(A0), 0, 1023, 10, 1000)` for rapid prototype visualization. For accurate PPM concentrations, preheat the MQ-135 for 24–48 hours and calibrate `R₀` using the datasheet sensitivity curves (or the `MQUnifiedsensor` library).

---

## Testing Summary

All **10 functional test cases (`TC-01` – `TC-10`)** in the project report passed — covering sensor data acquisition, real-time cloud dashboard refresh, Wi-Fi connectivity, pollution threshold alerting, historical data logging, power-failure recovery, mobile app sync, and multi-sensor stability.

## Future Scope
- **ML Forecasting & Anomaly Detection:** Predict air-quality spikes from historical time-series telemetry.
- **Additional Sensors:** Add calibrated **PM2.5/PM10** (e.g., PMS5003), **CO (MQ-7)**, and **NO₂/SO₂** sensors.
- **Low-Power / Long-Range Connectivity:** Migrate to **ESP32** with deep sleep or **LoRaWAN** for campus/smart-city deployments.
- **Custom Alerting & Multilingual Voice Updates:** Configurable AQI thresholds with push/email/voice notifications.
