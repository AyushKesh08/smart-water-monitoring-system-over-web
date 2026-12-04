# smart-water-monitoring-system-over-web

**Smart Water Monitoring System over Web** is an IoT-based web application designed to monitor important water quality parameters in real time using ESP32 and multiple sensors.

The system uses pH, TDS (Total Dissolved Solids), and DS18B20 temperature sensors to collect water quality data. ESP32 reads sensor values and transmits them to a Spring Boot backend through Wi-Fi using HTTP POST requests.

The backend processes the incoming sensor readings and temporarily stores the latest values in memory without using a database. A React-based web dashboard retrieves this data through REST APIs and displays it in an easy-to-understand format.

The dashboard provides real-time monitoring of:
- **pH Level:** Monitors the acidic or alkaline nature of water.
- **TDS Level:** Measures the total dissolved solids present in water.
- **Temperature:** Monitors the water temperature using a DS18B20 sensor.

**Technology Stack:**
- **Hardware:** ESP32, pH Sensor, TDS Sensor, DS18B20 Temperature Sensor
- **Backend:** Java, Spring Boot, REST APIs
- **Frontend:** React.js, JavaScript, Axios
- **Communication:** Wi-Fi, HTTP
- **Data Handling:** In-memory data storage

**Key Features:**
- Real-time water parameter monitoring.
- Wireless data transmission using ESP32.
- REST API-based communication between hardware and software.
- Web-based dashboard for displaying sensor readings.
- Simple and user-friendly monitoring interface.

**Project Objective:**

The main objective is to develop a low-cost and accessible IoT-based water monitoring solution that integrates embedded systems with modern web technologies. It demonstrates how hardware sensors, wireless communication, backend development, and frontend technologies can work together to provide a centralized water quality monitoring system.
