# Smart Water Monitoring System over Web

**Smart Water Monitoring System over Web** is an IoT-based web
application designed to monitor important water quality parameters in
real time using ESP32 and multiple sensors.

The system uses pH, TDS (Total Dissolved Solids), and DS18B20
temperature sensors to collect water quality data. The ESP32 reads
sensor values and transmits them to a Spring Boot backend through Wi-Fi
using HTTP POST requests.

The backend processes incoming sensor readings and temporarily stores
the latest values in memory without using a database. A React-based web
dashboard retrieves this data through REST APIs and displays it in an
easy-to-understand format.

## Project Photos

### 1. Overall Circuit Diagram

![Overall circuit diagram](images/overall-circuit-diagram.jpg)

### 2. Components Used

![TDS module and probe](images/tds-module-and-probe.jpg)

### 3. ESP32 and DS18B20 Wiring

![ESP32 and DS18B20 wiring diagram](images/ds18b20-esp32-wiring.jpg)

### 4. Working Prototype

![Working prototype setup 1](images/working-prototype-setup-1.jpg)

![Working prototype setup 2](images/working-prototype-setup-2.jpg)

## Monitored Parameters

-   **pH Level:** Monitors the acidic or alkaline nature of water.
-   **TDS Level:** Measures the total dissolved solids present in water.
-   **Temperature:** Monitors the water temperature using a DS18B20
    sensor.

## Technology Stack

  Layer           Technologies
  --------------- ----------------------------------------------------------
  Hardware        ESP32, pH Sensor, TDS Sensor, DS18B20 Temperature Sensor
  Backend         Java, Spring Boot, REST APIs
  Frontend        React.js, JavaScript, Axios
  Communication   Wi-Fi, HTTP

## Key Features

-   Real-time water parameter monitoring.
-   Wireless data transmission using ESP32.
-   REST API-based communication between hardware and software.
-   Web-based dashboard for displaying sensor readings.
-   Simple and user-friendly monitoring interface.

## System Workflow

1.  The pH, TDS, and DS18B20 sensors collect water-related readings.
2.  The ESP32 reads the sensor values.
3.  The ESP32 sends the readings to the Spring Boot backend over Wi-Fi
    using an HTTP POST request.
4.  The backend processes the readings and keeps the latest values
    temporarily in memory.
5.  The React dashboard fetches the latest readings through REST APIs
    and displays them.

## Project Objective

The main objective is to develop a low-cost and accessible IoT-based
water monitoring solution that integrates embedded systems with modern
web technologies. It demonstrates how hardware sensors, wireless
communication, backend development, and frontend technologies can work
together to provide a centralized water quality monitoring system.

------------------------------------------------------------------------

**Note:** This project is intended for monitoring and demonstration.
Sensor readings should not be treated as certified drinking-water safety
results without proper calibration and validation.
