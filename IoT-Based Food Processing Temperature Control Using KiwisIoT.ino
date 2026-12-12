#include <ESP8266WiFi.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// Sensor and Relay Pins
#define TEMP_SENSOR_PIN D2
#define RELAY_PIN D1

// Temperature Control Settings
const float temperatureSetpoint = 60.0;
const float lowerThreshold = 58.0;
const float upperThreshold = 60.0;

// Relay Configuration
// Change according to your relay module
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Temperature Sensor
OneWire oneWire(TEMP_SENSOR_PIN);
DallasTemperature sensors(&oneWire);

// Heater Status
bool heaterStatus = false;

// Temperature Reading
float temperature = 0.0;

// Timing
unsigned long lastTemperatureRead = 0;
unsigned long lastCloudSend = 0;

const unsigned long temperatureInterval = 2000;
const unsigned long cloudInterval = 5000;

void setHeater(bool state) {

  heaterStatus = state;

  if (heaterStatus) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    Serial.println("Heater: ON");
  }
  else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Heater: OFF");
  }
}

void setup() {

  Serial.begin(115200);

  // Initialize relay safely
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  setHeater(false);

  // Initialize temperature sensor
  sensors.begin();

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("Food Processing Temperature Control");
  Serial.println("System Started");
}

void readTemperature() {

  sensors.requestTemperatures();

  float reading = sensors.getTempCByIndex(0);

  // Check for invalid sensor readings
  if (reading == DEVICE_DISCONNECTED_C ||
      reading < -55.0 ||
      reading > 125.0) {

    Serial.println("Temperature Sensor Error!");

    // Fail-safe: Turn heater OFF
    setHeater(false);

    temperature = -999.0;

    return;
  }

  temperature = reading;

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  // Hysteresis-based heating control
  if (temperature <= lowerThreshold) {

    setHeater(true);
  }
  else if (temperature >= upperThreshold) {

    setHeater(false);
  }
}

void sendToKiwisIoT() {

  // Do not send invalid sensor readings
  if (temperature == -999.0) {
    return;
  }

  // Channel 0: Measured Temperature
  kiwisiot.send("0", temperature);

  // Channel 1: Heater Status
  // 0 = OFF, 1 = ON
  kiwisiot.send("1", heaterStatus ? 1 : 0);

  // Channel 2: Temperature Setpoint
  kiwisiot.send("2", temperatureSetpoint);

  Serial.println("Data Sent to KiwisIoT");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentMillis = millis();

  // Read temperature every 2 seconds
  if (currentMillis - lastTemperatureRead >=
      temperatureInterval) {

    lastTemperatureRead = currentMillis;

    readTemperature();
  }

  // Send monitoring data every 5 seconds
  if (currentMillis - lastCloudSend >=
      cloudInterval) {

    lastCloudSend = currentMillis;

    sendToKiwisIoT();
  }
}