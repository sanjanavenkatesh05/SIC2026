# Mini Project: IoT Weather Dashboard with LED Controls

## Overview

This project implements an IoT-based weather dashboard using an ESP32 microcontroller. It features a DHT11 temperature and humidity sensor, four controllable LEDs (white, orange, blue, and green), and a web-based interface for monitoring and control.

![Live Dashboard Screenshot](../images/Screenshot 2026-04-24 151807.png)

## Features

- **Real-time Environmental Monitoring**: Reads temperature and humidity data from DHT11 sensor
- **LED Control**: Remote control of 4 colored LEDs via web interface
- **Web Dashboard**: Modern, responsive web interface with glassmorphism design
- **WiFi Connectivity**: Connects to local WiFi network
- **Auto-refresh**: Dashboard updates every 5 seconds
- **Status Indicators**: Visual temperature status (Hot 🔥, Warm ☀️, Cool ❄️)

## Hardware Requirements

- ESP32 development board
- DHT11 temperature and humidity sensor
- 4 LEDs (white, orange, blue, green)
- 4 resistors (220Ω recommended for LEDs)
- Jumper wires
- Breadboard (optional)

## Pin Connections

| Component | ESP32 Pin |
|-----------|-----------|
| DHT11 Data | GPIO 4   |
| White LED  | GPIO 19  |
| Orange LED | GPIO 21  |
| Blue LED   | GPIO 22  |
| Green LED  | GPIO 23  |

## Software Requirements

- Arduino IDE with ESP32 board support
- Required libraries:
  - WiFi.h (built-in with ESP32)
  - DHT.h (install via Arduino Library Manager)

## Installation

1. **Install Arduino IDE**: Download and install from [arduino.cc](https://www.arduino.cc/en/software)

2. **Add ESP32 Board Support**:
   - Open Arduino IDE
   - Go to File > Preferences
   - Add this URL to "Additional Boards Manager URLs": `https://dl.espressif.com/dl/package_esp32_index.json`
   - Go to Tools > Board > Boards Manager
   - Search for "ESP32" and install

3. **Install Required Libraries**:
   - Go to Sketch > Include Library > Manage Libraries
   - Search for "DHT sensor library" by Adafruit and install it

4. **Configure WiFi Settings**:
   - Open the `dht11.cpp.ino` file
   - Update the WiFi credentials:
     ```cpp
     const char* ssid = "YOUR_WIFI_SSID";
     const char* password = "YOUR_WIFI_PASSWORD";
     ```

5. **Upload the Code**:
   - Connect your ESP32 to your computer
   - Select the correct board and port in Arduino IDE
   - Click Upload

## Usage

1. **Power on the ESP32**: The device will connect to WiFi and start the web server
2. **Find the IP Address**: Check the Serial Monitor for the assigned IP address
3. **Access the Dashboard**: Open a web browser and navigate to the IP address shown
4. **Monitor Environment**: View real-time temperature and humidity readings
5. **Control LEDs**: Use the ON/OFF buttons to control each LED color

## Live Demo Video

Watch the project demo here:

[Live Video Demo](https://drive.google.com/file/d/1PrEjrq5wSltvE3L852ukKWDi5aOhI5Pl/view?usp=drivesdk)

## Web Interface Features

- **Responsive Design**: Works on desktop and mobile devices
- **Modern UI**: Glassmorphism design with gradient background
- **Real-time Updates**: Automatically refreshes every 5 seconds
- **Temperature Status**: Visual indicators for temperature ranges
- **LED Controls**: Intuitive button controls for each LED

## Troubleshooting

- **WiFi Connection Issues**: Verify SSID and password are correct
- **Sensor Not Reading**: Check DHT11 connections and pin assignments
- **LEDs Not Working**: Verify LED connections and resistor values
- **Web Page Not Loading**: Ensure ESP32 is connected to network and check IP address

## Project Structure

```
mini_project/
├── dht11.cpp.ino    # Main Arduino sketch
└── README.md        # This documentation
```

## Future Enhancements

- Add more sensors (light, motion, etc.)
- Implement data logging to cloud services
- Add scheduling features for LED control
- Create mobile app companion
- Add voice control integration

## License

This project is open-source and available under the MIT License.