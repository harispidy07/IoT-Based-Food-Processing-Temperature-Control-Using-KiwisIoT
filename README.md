# IoT-Based Food Processing Temperature Control Using KiwisIoT

## About the Project

The **IoT-Based Food Processing Temperature Control System** is designed to monitor and automatically regulate temperature during food-processing operations using an ESP8266 NodeMCU, DS18B20 waterproof temperature sensor, and relay module.

The DS18B20 sensor measures the temperature of the monitored material or liquid. The ESP8266 processes the readings and controls a heating element through a relay based on predefined temperature thresholds.

The system also connects to the KiwisIoT platform through Wi-Fi, allowing users to remotely monitor temperature readings, heater status, and the configured temperature setpoint through an online dashboard.

This project demonstrates how IoT technology can be used for temperature monitoring and automatic heating control.

## Features

- Real-time temperature monitoring.
- Automatic heating element control.
- DS18B20 waterproof temperature sensor.
- ESP8266-based wireless communication.
- Relay-based heater switching.
- Hysteresis-based temperature regulation.
- Remote monitoring through KiwisIoT.
- Heater ON/OFF status monitoring.
- Temperature setpoint visualization.

## Hardware Components

| Component                             | Purpose                                   |
| ------------------------------------- | ----------------------------------------- |
| ESP8266 NodeMCU                       | Main controller and Wi-Fi communication   |
| DS18B20 Waterproof Temperature Sensor | Measures processing temperature           |
| 4.7kΩ Resistor                        | DS18B20 pull-up resistor                  |
| Relay Module                          | Controls the heating element              |
| Heating Element                       | Provides heat for the demonstration       |
| Power Supply                          | Powers the controller and heating circuit |
| Connecting Wires                      | Circuit connections                       |

## Software and Libraries

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library
- OneWire Library
- DallasTemperature Library

## Circuit Connections

### DS18B20 Temperature Sensor

| DS18B20 Pin | ESP8266 NodeMCU |
| ----------- | --------------- |
| VCC         | 3.3V            |
| GND         | GND             |
| DATA        | D2              |

Connect a 4.7kΩ pull-up resistor between DATA and 3.3V.

### Relay Module

| Relay Pin | ESP8266 Connection      |
| --------- | ----------------------- |
| VCC       | Compatible relay supply |
| GND       | Common GND              |
| IN        | D1                      |

The relay module controls the heating element according to the temperature readings.

**Important:** Verify the relay's operating voltage, triggering logic, and contact ratings. Use an appropriately rated, insulated switching arrangement. Mains-powered heating equipment must be installed by a qualified person.

## KiwisIoT Dashboard Setup

1. Visit the [KiwisIoT platform](https://kiwisiot.in/login).
2. Sign in to your KiwisIoT account.
3. Create a new IoT project or device.
4. Configure three monitoring channels.
5. Copy the device Topic ID.
6. Add your Wi-Fi credentials and Topic ID to the Arduino program.
7. Upload the code to the ESP8266 NodeMCU.
8. Open the KiwisIoT dashboard to monitor temperature and heater status.

### Dashboard Channel Configuration

| Channel | Parameter              | Data            |
| ------- | ---------------------- | --------------- |
| 0       | Processing Temperature | °C              |
| 1       | Heater Status          | 0 = OFF, 1 = ON |
| 2       | Temperature Setpoint   | °C              |

## How It Works

The DS18B20 temperature sensor continuously measures the temperature of the monitored material or liquid.

The ESP8266 receives the temperature readings through the OneWire communication protocol and compares them with predefined temperature thresholds.

In the demonstration program, the temperature setpoint is 60°C, with a lower threshold of 58°C.

When the temperature falls to or below 58°C, the ESP8266 activates the relay and switches ON the heating element.

When the temperature reaches or exceeds 60°C, the controller switches OFF the heating element.

This hysteresis-based control method helps prevent frequent relay switching.

The ESP8266 sends the measured temperature, heater status, and temperature setpoint to KiwisIoT through Wi-Fi.

Users can monitor the system remotely using the KiwisIoT dashboard.

## Applications

- Food-processing temperature monitoring demonstrations.
- Temperature-controlled liquid heating.
- Small-scale food-processing prototypes.
- Laboratory temperature-control experiments.
- Educational IoT automation projects.
- Heating equipment monitoring.

## Future Improvements

- Add adjustable temperature setpoints.
- Integrate additional temperature
