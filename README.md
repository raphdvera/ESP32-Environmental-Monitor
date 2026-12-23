# ESP32 Wireless Environmental Monitoring System

## Project Overview

An embedded IoT environmental monitoring system that collects and displays real-time temperature, humidity, atmospheric pressure, and ambient light intensity using an ESP32 microcontroller.

The system operates through a standalone Wi-Fi access point and an embedded HTTP web server, allowing users to monitor environmental conditions through an interactive web dashboard without requiring an internet connection.

## Live Monitoring Dashboard

![Environmental Monitoring Dashboard](images/dashboard.png)

## Key Features

- Real-time environmental data acquisition
- I2C communication with multiple sensors
- Standalone Wi-Fi access point
- Embedded HTTP web server
- JSON-based sensor data API
- Responsive HTML, CSS, and JavaScript dashboard
- Automatic sensor updates every two seconds
- Interactive historical graphs with up to 60 readings
- Celsius and Fahrenheit temperature measurements
- Connection status and sensor error handling 
- Offline wireless operation

## Hardware Components

| Components | Purpose |
| --- | --- | 
| Adafruit ESP32 Feather V2 | Microcontroller and wireless communication |
| BME280 | Temperature, humidity, and atmospheric pressure | 
| BH1750 | Ambient light intensity measurement |
| STEMMA QT cables | I2C communication and power | 
| USB-C cable | Power supply and programming | 

## Hardware Implementation

![Hardware Setup](images/hardware_setup.jpg)

### Sensor Connections 

![Sensor Connections](images/sensor_connection.jpg)

Both sensors communicate with the ESP32 through a shared I2C bus using daisy-chained STEMMA QT connections.

## System Architecture

```mermaid
flowchart TD
    A[BME280 Sensor] --> |I2C| C[ESP32]
    B[BH1750 Sensor] --> |I2C| C
    C --> D[Embedded HTTP Server]
    D --> E[JSON Data API]
    E --> F[Wi-Fi Access Point]
    F --> G[Web Browser]
    G --> H[Real-Time Dashboard]
    H --> I[Historical Sensor Graphs]
```

## Software and Technologies

- C++
- Arduino IDE
- HTML
- CSS
- JavaScript
- JSON
- I2C communication
- HTTP networking
- Git and GitHub

## Development Process

1. Tested individual environmental sensors.
2. Integrated both sensors through a shared I2C bus.
3. Established an independent Wi-Fi access point.
4. Implemented an embedded HTTP web server.
5. Developed a JSON endpoint for sensor measurements.
6. Designed an interactive monitoring dashboard.
7. Implemented historical data visualization.
8. Conducted functional hardware and software testing.

## Project Structure

| Directory | Description | 
| --- | --- |
| BME280_Test | Individual environmental sensor test |
| BH1750_Test | Individual light sensor test |
| Combined_Sensors | Integrated sensor measurements | 
| WiFi_AP_Test | Wireless access point testing | 
| WebServer_Test | Initial HTTP web server | 
| Environmental_Monitor | Complete monitoring system | 
| images | Hardware photographs and testing results | 

## Testing and Results

### Light Intensity Response Test

![Light Sensor Test](images/light_sensor_test.png)

The BH1750 sensor was tested under varying lighting conditions to evaluate its responsiveness.

| Test Condition | Approximate Measurement | 
| --- | --- |
| Normal ambient lighting | 15 lx |
| Sensor covered | Near 0 lx | 
| Flashlight applied | Up to 1,300 lx |
| Flashlight removed | 15 lx | 

The system successfully detected changes in ambient light and displayed the measurements through the wireless dashboard in real time.

These results demonstrate functional responsiveness rather than calibrated measurement accuracy.

### System Initialization

![Serial Monitor](images/serial_monitor.png)

The Serial Monitor confirms successful sensor initialization, Wi-Fi access point creation, and monitoring system startup.

## Installation and Usage

### Requirements

- Arduino IDE
- ESP32 board package by Espressif Systems
- Adafruit BME280 Library
- Adafruit Unified Sensor Library
- Adafruit BusIO Library
- BH1750 Library by Christopher Laws

### Instructions

1. Connect the BME280 and BH1750 sensors to the ESP32.
2. Open Environmental_Monitor.ino in Arduino IDE.
3. Select Adafruit Feather ESP32 V2 as the board.
4. Select the appropriate serial port.
5. Compile and upload the program.
6. Connect a phone or computer to the ESP32 Wi-Fi network.
7. Open the local dashboard in a web browser.

### Network Configuration

- Network: ESP32_Monitor
- Password: Monitor123
- Local address: http://192.168.4.1

An internet connection is not required. The network password is intended for local demonstration purposes.

## Engineering Skills Demonstrated

- Embedded systems programming
- Microcontroller and sensor integration
- Hardware-software interfacing
- Serial communication and debugging 
- Wireless networking
- Real-time data acquisition
- Web interface development
- System integration and functional testing
- Version control and technical documentation

## Future Improvements

- Persistent sensor data storage
- CSV data export
- Configurable environmental alerts
- Battery-powered operation
- Custom PCB and protective enclosure
- Remote monitoring capabilities

## Author

Raphael De Vera

Computer Engineering Student

December 2026