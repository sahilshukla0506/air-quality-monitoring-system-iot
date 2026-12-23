/*
  Air Quality Monitoring System — Arduino IoT Cloud Sketch
  Author: Sahil Rishikesh Shukla (Roll No. 2425038)
  Institution: Seva Sadan's R. K. Talreja College, Ulhasnagar
  Hardware: NodeMCU ESP8266 v1.0 + DHT22 (GPIO4 / D2) + MQ-135 (A0)

  Setup:
    1. Copy arduino_secrets.h.example -> arduino_secrets.h and fill credentials.
    2. Copy thingProperties.h.example -> thingProperties.h (or auto-generate via Arduino IoT Cloud).
    3. Install libraries: "DHT sensor library" (Adafruit) & "ArduinoIoTCloud".
*/

#include "arduino_secrets.h"
#include "thingProperties.h"
#include "DHT.h"

#define DHTPIN  4      // GPIO4 (D2 on NodeMCU ESP8266)
#define DHTTYPE DHT22  // Change to DHT11 if using a DHT11 module

DHT dht(DHTPIN, DHTTYPE);
const int MQ135_PIN = A0;  // MQ-135 Analog Output

void setup() {
  Serial.begin(9600);
  delay(1500);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  dht.begin();
  delay(2000);  // Allow DHT22 to stabilize

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();

  float hm = dht.readHumidity();
  float temp = dht.readTemperature();

  if (isnan(hm) || isnan(temp)) {
    Serial.println("Error: DHT22 sensor not responding! Check wiring.");
  } else {
    humidity = hm;
    temperature = temp;

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println("%");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");
  }

  // Approximate mapping of raw ADC value to 10–1000 PPM range (see README calibration note)
  int rawAir = analogRead(MQ135_PIN);
  float airQualityValue = map(rawAir, 0, 1023, 10, 1000);
  airquality = airQualityValue;

  Serial.print("Air Quality (est. PPM): ");
  Serial.println(airquality);

  message = "Temperature = " + String(temperature, 1) +
            " °C | Humidity = " + String(humidity, 1) +
            "% | Air Quality = " + String(airquality, 1) + " PPM";

  delay(2000);
}

/*
  Arduino IoT Cloud variable change callbacks
*/
void onTemperatureChange() {}
void onHumidityChange() {}
void onAirqualityChange() {}
void onMessageChange() {}
