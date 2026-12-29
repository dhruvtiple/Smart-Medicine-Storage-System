# Smart Medicine Storage System

An ESP32-based medicine storage monitoring system that measures temperature and humidity using a DHT11 sensor. The system displays real-time environmental readings on an OLED display and activates a buzzer when the temperature exceeds a predefined threshold.

## Project Overview

Medicines can be affected by unsuitable storage conditions, particularly temperature and humidity. This project demonstrates a simple electronic monitoring solution that helps identify high-temperature conditions in medicine storage environments.

## Features

- Real-time temperature monitoring.
- Real-time humidity monitoring.
- OLED display for environmental readings.
- Automatic buzzer alert when temperature exceeds 32°C.
- Sensor error detection.
- Serial monitor output for debugging.

## Hardware Components

- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor
- 0.96-inch OLED Display (SSD1306, 128×64)
- Active-LOW Buzzer Module
- Breadboard
- Jumper Wires

## Pin Configuration

| Component | ESP32 Pin |
|---|---|
| DHT11 Data | GPIO 4 |
| Buzzer | GPIO 5 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |

## Working Principle

1. The DHT11 sensor measures temperature and humidity.
2. The ESP32 reads the sensor data.
3. The readings are displayed on the OLED screen.
4. If the temperature exceeds 32°C, the buzzer is activated.
5. If the temperature is within the defined threshold, the buzzer remains OFF.
6. If sensor readings fail, an error message is displayed and the buzzer is switched OFF.

## Software and Libraries

- Arduino IDE
- Adafruit GFX Library
- Adafruit SSD1306 Library
- DHT Sensor Library
- Wire Library

## Temperature Threshold

The system uses a predefined temperature threshold of 32°C.

```cpp
#define TEMP_LIMIT 32.0
```

This threshold is configurable according to the intended storage requirements.

**Note:** This prototype demonstrates environmental monitoring and high-temperature alerts. It is not a certified medicine-storage monitoring device and does not guarantee that medicines are stored within their required conditions.

## Future Improvements

- Wi-Fi-based remote monitoring.
- Cloud-based data logging.
- Mobile notifications.
- Historical temperature and humidity graphs.
- Improved sensor accuracy and calibration.

## Project Status

Hardware prototype and basic monitoring functionality implemented.

## Contributors

- [Dhruv Tiple](https://github.com/dhruvtiple)
- [Chaitanya](https://github.com/chaitanya-k36)

## Author

Dhruv Tiple

---


If you find this project useful, feel free to explore the code and suggest improvements.
