# ESP32 DHT11 Firebase Dashboard

An IoT monitoring project using an **ESP32** and **DHT11 sensor** to measure temperature and humidity, store data in **Firebase Realtime Database**, and display it on an **always-online web dashboard** hosted on **GitHub Pages**.

## 📸 Project Overview

### Hardware Setup
![ESP32 + DHT11](images/hardware.jpg)

### Web Dashboard
![Web Dashboard](images/dashboard.png)

---

## 🧱 System Architecture

ESP32 + DHT11
│
│ HTTPS (JSON)
▼
Firebase Realtime Database
▲
│ HTTPS (fetch)
▼
Web Dashboard (GitHub Pages)


- ESP32 only **pushes data**
- Website only **reads data**
- Website works even if ESP32 is offline

---

## 🔧 Hardware Used

- ESP32 development board
- DHT11 temperature & humidity sensor
- Jumper wires
- USB cable

### Wiring Table

| DHT11 Pin | ESP32 Pin |
|----------|----------|
| VCC      | 3.3V     |
| DATA     | GPIO 4   |
| GND      | GND      |

---

## 📡 Software & Services

- Arduino IDE
- Firebase Realtime Database
- GitHub Pages
- Chart.js (graph)
- NTP (time synchronization)

---

## ⚙️ ESP32 Firmware Features

- Wi-Fi connection
- DHT11 readings every 2 seconds
- NTP time synchronization
- Sends data to Firebase:
  - temperature
  - humidity
  - lastSeen (Unix timestamp)

---

## 🌐 Web Dashboard Features

- Always online (GitHub Pages)
- Live temperature & humidity values
- Historical line graph
- ONLINE / OFFLINE indicator
- Dark mode
- Firebase-backed (no direct ESP32 connection)

---

## 🔌 ONLINE / OFFLINE Logic

- ESP32 sends `lastSeen` as Unix time
- Website compares it with current time
- If difference < 5 seconds → **ONLINE**
- Otherwise → **OFFLINE**

Works reliably across reboots and power loss.

---

## 🚀 Setup Summary

### 1️⃣ Firebase
- Create Firebase project
- Enable Realtime Database
- Set rules:
```json
{
  "rules": {
    "sensor": {
      ".read": true,
      ".write": true
    }
  }
}
