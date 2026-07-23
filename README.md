# ArtTree IoT Air Quality System

An ESP32-based IoT system that monitors environmental conditions, detects poor air quality and automatically activates a simulated air purifier.

The complete project was developed and tested using the Wokwi simulator and sends live sensor data to a ThingSpeak cloud dashboard.

## Live Simulation

[Open the ArtTree Wokwi Simulation](https://wokwi.com/projects/470367345316689921)

> The public simulation uses `YOUR_WRITE_API_KEY` for security. Add your own ThingSpeak Write API Key to enable cloud uploads.

## Features

- Measures temperature and humidity using a DHT22 sensor
- Monitors simulated gas and air-quality levels using an MQ2 sensor
- Displays live readings on an SSD1306 OLED
- Classifies air quality as GOOD, MODERATE or POOR
- Automatically activates the purifier when pollution is high
- Uses hysteresis to prevent rapid purifier switching
- Sends sensor readings to ThingSpeak through Wi-Fi
- Allows live monitoring from a computer or phone

## Components

- ESP32 development board
- DHT22 temperature and humidity sensor
- MQ2 gas sensor
- SSD1306 OLED display
- LED representing the air purifier
- 220-ohm resistor

## System Flow

```text
DHT22 and MQ2 Sensors
          ↓
        ESP32
          ↓
OLED Display and Purifier Control
          ↓
     Wokwi Wi-Fi
          ↓
ThingSpeak Cloud Dashboard
          ↓
Computer or Mobile Phone
```

## Pin Connections

| Component | Pin | ESP32 |
|---|---|---|
| DHT22 | Data | GPIO 15 |
| MQ2 | Analog output | GPIO 34 |
| Purifier LED | Control | GPIO 4 |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |

## Air-Quality Logic

| Gas sensor value | Air quality | Purifier |
|---|---|---|
| Below 1200 | GOOD | OFF |
| 1200–1999 | MODERATE | OFF |
| 2000 or above | POOR | ON |

The purifier switches on when the gas value reaches 2000 and switches off when it falls to 1700 or below.

## ThingSpeak Fields

| Field | Data |
|---|---|
| Field 1 | Temperature |
| Field 2 | Humidity |
| Field 3 | Gas sensor value |
| Field 4 | Purifier status |
| Field 5 | Air-quality level |

Air-quality values sent to ThingSpeak:

- `1` = GOOD
- `2` = MODERATE
- `3` = POOR

Purifier values:

- `0` = OFF
- `1` = ON

## Running the Simulation

1. Open the project files in Wokwi.
2. Replace `YOUR_WRITE_API_KEY` in `sketch.ino` with your ThingSpeak Write API Key.
3. Start the simulation.
4. Adjust the MQ2 gas PPM slider.
5. Observe the OLED, LED, Serial Monitor and ThingSpeak charts.

> Never publish your real ThingSpeak Write API Key on GitHub.

## Project Files

- `sketch.ino` – ESP32 program
- `diagram.json` – Wokwi circuit configuration
- `libraries.txt` – required Arduino libraries
- `wokwi-project.txt` – Wokwi project configuration

## Testing Results

The system successfully demonstrated:

- Live temperature and humidity monitoring
- Gas-level changes through the Wokwi MQ2 slider
- GOOD, MODERATE and POOR air-quality classification
- Automatic purifier activation
- OLED and Serial Monitor output
- Successful ThingSpeak uploads
- Live dashboard access from a mobile phone

## Project Screenshots

### Wokwi Circuit

![Wokwi circuit](wokwi_circuit.png)

### Moderate Air Quality

![Moderate air quality](wokwi_poor_air.png)

### Poor Air Quality and Purifier ON

![Poor air quality](wokwi_moderate_air.png)

### ThingSpeak Cloud Dashboard

![ThingSpeak dashboard](thingspeak_dashboard.png)

## Limitations

This version is simulation-based and has not yet been validated using physical sensors or a real purifier.

The MQ2 readings demonstrate system behaviour and should not be treated as calibrated real-world air-quality measurements.

## Future Improvements

- Build a physical ESP32 prototype
- Add a relay-controlled fan or purifier
- Include PM2.5 and CO2 sensors
- Add warning notifications
- Add location information for multiple ArtTree units
- Develop a custom web dashboard

## Author

Developed as an Electronics and Communication Engineering IoT portfolio project.
