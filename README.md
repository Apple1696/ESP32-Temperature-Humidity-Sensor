# ESP32 + 2×DHT22 + REST API

This project demonstrates how to use an **ESP32** microcontroller with **two DHT22 temperature & humidity sensors** to collect environmental data and send it to a **backend REST API** using HTTP POST requests.

Each sensor is identified by its own **IoT ID**, allowing the backend to distinguish data sources.

---

## Features

* Reads temperature and humidity from **2× DHT22 sensors**
* Uses **ESP32 built-in WiFi** for internet connectivity
* Sends data in **JSON format** via **HTTP POST**
* Supports **multiple sensor IDs (iotId)**
* Serial output for debugging and monitoring

---

## Hardware Requirements

* ESP32 development board (ESP32 Dev Module or equivalent)
* 2 × DHT22 (AM2302) temperature & humidity sensors
* Jumper wires
* 4.7kΩ–10kΩ pull-up resistors (if not included in sensor module)
* USB cable for programming and power

### Wiring

| DHT22 Pin       | ESP32 Pin |
| --------------- | --------- |
| VCC             | 3.3V      |
| DATA (Sensor 1) | GPIO 4    |
| DATA (Sensor 2) | GPIO 5    |
| GND             | GND       |

> Ensure a pull-up resistor is connected between **DATA** and **VCC** if required.

---

## Software Requirements

* Arduino IDE (v1.8.x or v2.x)
* ESP32 Board Support Package (Espressif)
* Required Libraries:

  * DHT sensor library (by Adafruit)
  * Adafruit Unified Sensor

---

## Installation

### 1. Install Arduino IDE

Download and install Arduino IDE from:

* [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)

### 2. Install ESP32 Board Support

1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add the following URL to **Additional Board Manager URLs**:

   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for **ESP32** and install **esp32 by Espressif Systems**

### 3. Install Required Libraries

1. Go to **Sketch → Include Library → Manage Libraries**
2. Install:

   * **DHT sensor library** by Adafruit
   * **Adafruit Unified Sensor**

---

## Configuration

### WiFi Credentials

Update the following lines in the source code:

```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* pass = "YOUR_WIFI_PASSWORD";
```

### Backend API Endpoint

Set your backend REST API URL:

```cpp
const char* serverUrl = "http://<SERVER_IP>:<PORT>/api/temperature";
```

### Sensor IDs

Each sensor must have a unique IoT ID:

```cpp
const char* iotId1 = "iot001";
const char* iotId2 = "iot002";
```

---

## Uploading the Code

1. Connect ESP32 to your computer via USB
2. Select board:

   * **Tools → Board → ESP32 Dev Module**
3. Select correct **COM Port**
4. Click **Upload**
5. Hold the **BOOT** button if upload does not start automatically

---

## Running & Monitoring

1. Open **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. Expected output:

```
✅ WiFi Connected!
📶 IP Address: 192.168.1.100
📡 Sending data to backend API...
→ [iot001] Temp: 26.50°C | Hum: 58.20%
→ [iot002] Temp: 27.10°C | Hum: 60.00%
```

---

## API Payload Format

Data is sent as JSON:

```json
{
  "iotId": "iot001",
  "temperature": 26.50,
  "humidity": 58.20
}
```

---

## Timing Considerations

* DHT22 recommended minimum read interval: **2 seconds**
* Default code interval:

```cpp
const long interval = 500; // milliseconds
```

> ⚠️ For production use, increase interval to **2000 ms or more** to ensure accurate readings.

---

## Common Issues

| Issue               | Solution                 |
| ------------------- | ------------------------ |
| WiFi not connecting | Check SSID & password    |
| Upload fails        | Hold BOOT button         |
| Sensor read error   | Increase read interval   |
| HTTP POST fails     | Verify server URL & port |

---

## Security Notes

* Do not commit real WiFi credentials
* Use HTTPS instead of HTTP if possible
* Consider API authentication for production deployments

---

## License

This project is released under the **MIT License**.

You are free to use, modify, and distribute this code for personal or commercial projects.

---

## Author

Developed for ESP32-based IoT temperature & humidity monitoring using REST APIs.

---

## Future Improvements

* HTTPS support
* Retry logic & offline buffering
* MQTT support
* OTA firmware updates
* Configurable sensor intervals
