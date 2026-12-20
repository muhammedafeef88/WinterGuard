
# WinterGuard

### IoT-Based Winter Air Quality and Sports Ground Monitoring System

WinterGuard is an IoT-based environmental monitoring prototype designed to help sports teams and outdoor athletes make more informed decisions about outdoor practice locations during periods of winter air pollution.

It combines ESP32-based environmental sensing, AWS cloud services and a web dashboard to collect, store and display environmental information.

**Live Dashboard:** https://winterguarddashboard.amplify.app

---

## Problem Statement

During winter, changing environmental conditions and air pollution can affect outdoor sporting activities. Coaches and team captains may not have convenient access to environmental information when comparing nearby practice locations.

WinterGuard aims to provide a centralized monitoring platform that can help users observe local environmental conditions and compare available regional air-quality reference information.

## Current Features

- Temperature and relative humidity monitoring using ESP32 and DHT22.
- Wireless sensor-data transmission over Wi-Fi.
- Secure HTTPS communication with AWS API Gateway.
- Cloud-based sensor-data processing and storage.
- Timestamped sensor readings.
- Web dashboard for displaying the latest available readings.
- Regional AQI reference comparison.
- Sensor connectivity and data freshness indication.
- OLED display for local monitoring.

## System Architecture

DHT22 Sensor
     |
     v
ESP32 Microcontroller
     |
     | Wi-Fi / HTTPS
     v
Amazon API Gateway
     |
     v
AWS Lambda
     |
     v
Amazon DynamoDB
     |
     | GET API
     v
Web Dashboard
     |
     v
AWS Amplify Hosting


## Hardware Components
----------------------------------------------------------------
| Component      | Purpose                                     |
----------------------------------------------------------------
| ESP32 DevKit   | Main microcontroller and Wi-Fi connectivity |
| DHT22          | Temperature and humidity measurement        |
| 0.96-inch OLED | Local display of sensor information         |
| LED            | System status indication                    |
| Buzzer         | Alert indication                            |
| Push button    | System control                              |
----------------------------------------------------------------
## AWS Services Used

### Amazon API Gateway
Provides REST API endpoints for receiving ESP32 sensor readings and retrieving stored readings for the dashboard.

### AWS Lambda
Runs the Python-based backend function that processes incoming sensor data and handles API requests.

### Amazon DynamoDB
Stores timestamped sensor readings and associated data-source information.

### AWS Amplify
Hosts and deploys the WinterGuard web dashboard.

### Boto3
AWS SDK for Python, used by the Lambda function to interact with DynamoDB.

## Dashboard

The dashboard displays:

- Latest Kaloor temperature and humidity readings.
- PM2.5 and PM10 sections awaiting particulate sensor integration.
- Sensor data reception status and last received timestamp.
- Regional AQI reference values for M.G. Road, Vyttila, Kalamassery and Eloor.

## Regional AQI Reference Data

The current dashboard contains the following fixed reference values:
-----------------------------------
| Location         | AQI Reference|
-----------------------------------
| M.G. Road, Kochi | 48.13        |
| Vyttila, Kochi   | 61.35        |
| Kalamassery      | 62.58        |
| Eloor            | 47.08        |
-----------------------------------
These are displayed as annual-average reference values, not live measurements or current AQI readings.

## Future Enhancements

- Integration of particulate matter sensors such as PMS5003 or SDS011 for actual PM2.5 and PM10 measurements.
- Additional sensor nodes at multiple sports grounds.
- Integration of verified live regional air-quality data sources.
- Historical environmental data analysis.
- Time-based comparisons and improved practice-location decision support.

## Current Limitations

- The present hardware measures temperature and humidity using DHT22.
- PM2.5 and PM10 measurements are not yet available because a particulate matter sensor has not been installed.
- Regional AQI values are fixed references rather than live readings.
- The prototype does not currently provide pollution forecasting or certified health and safety recommendations.

## Getting Started

### 1. Hardware Setup

Connect the ESP32 to the DHT22 sensor and other peripherals according to the hardware configuration.

### 2. Firmware Configuration

Open the Arduino firmware in Arduino IDE.

Install the required ESP32 board package and libraries.

Enter your own Wi-Fi credentials and AWS API endpoint in the firmware configuration.

**Never publish your actual Wi-Fi password or private credentials.**

### 3. AWS Backend Configuration

Configure your own AWS resources:

- API Gateway REST API.
- AWS Lambda function.
- DynamoDB table.

Update the resource names and API endpoint in the code to match your AWS configuration.

Use appropriate IAM permissions and never hardcode AWS access keys.

### 4. Dashboard Configuration

Deploy the dashboard using a static web hosting service such as AWS Amplify.

Configure the dashboard to use your own API Gateway endpoint.

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP32
- Python
- AWS SDK for Python (Boto3)
- HTML, CSS and JavaScript
- Amazon API Gateway
- AWS Lambda
- Amazon DynamoDB
- AWS Amplify

## AI Assistance

ChatGPT was used as an AI-assisted development tool for technical guidance, debugging assistance, code refinement and documentation preparation.

## Project Status

**Working prototype:** ESP32 temperature and humidity monitoring with AWS cloud transmission, data storage and dashboard integration.

Particulate matter monitoring and live regional air-quality integration are planned enhancements.

---

## Author

**Muhammed Afeef**


*WinterGuard is an educational prototype developed to explore IoT-based environmental monitoring and AWS cloud integration. It is not a certified air-quality monitoring or health assessment system.*
