# IoT-Based Smart Bus Tracking and Passenger Alert System

An IoT-based real-time bus tracking and passenger notification system developed using **Arduino UNO, ESP8266 NodeMCU, GPS module, GSM module, Firebase Realtime Database, and LCD Display**.
The system continuously tracks the live location of a bus, uploads GPS coordinates to Firebase, and sends automated SMS alerts with Google Maps links to passengers when the bus reaches predefined locations.

---

## 🚀 Features

* 📍 Real-time GPS-based bus tracking
* ☁️ Firebase Realtime Database integration
* 📲 SMS alerts using GSM module
* 🗺️ Google Maps live location link
* 📟 LCD display for status monitoring
* 📡 ESP8266 WiFi connectivity
* 🚌 Bus stop arrival notifications
* 🔋 Portable battery-powered setup

---

## 🛠️ Components Used

| Component            | Quantity |
| -------------------- | -------- |
| Arduino UNO          | 1        |
| ESP8266 NodeMCU      | 1        |
| GPS Module (NEO-6M)  | 1        |
| GSM Module (SIM800L) | 1        |
| 16x2 LCD Display     | 1        |
| 18650 Battery        | 1        |
| Jumper Wires         | Multiple |
| Breadboard / PCB     | 1        |

---

## ⚙️ Working Principle

1. The **GPS module** continuously receives latitude and longitude coordinates from satellites.
2. Arduino processes the GPS data and displays the bus status on the LCD.
3. ESP8266 connects to WiFi and uploads live coordinates to **Firebase Realtime Database**.
4. When the bus reaches a predefined location:

   * GSM module sends SMS notifications to passengers.
   * SMS contains:

     * Bus details
     * Current location
     * Speed
     * Google Maps tracking link
5. Firebase stores the real-time tracking data for monitoring through web or mobile applications.

---

## 📡 Firebase Database Structure

```json
buses
 └── BUS101
      └── location
           ├── lat
           ├── lon
           ├── sat
           └── speed_kmph
```

---

## 📲 Sample SMS Alert

```text
BUS TRACKING

TN45A7479
EXP ERODE - COVAI

THINDAL REACHED

Latitude: 11.221951
Longitude: 77.221990
Speed: 0.91 km/h

Google Map:
https://www.google.com/maps/?q=11.221951,77.221990
```

---

## 🔌 System Architecture

```text
GPS Module ──> Arduino UNO ──> ESP8266 ──> Firebase
                     │
                     ├──> LCD Display
                     │
                     └──> GSM Module ──> SMS Alert
```

---

## 💻 Technologies Used

* Arduino IDE
* Embedded C
* Firebase Realtime Database
* ESP8266 WiFi
* GPS Tracking
* GSM Communication

---

## 📷 Project Output

### Firebase Realtime Tracking

* Live latitude and longitude updates stored in Firebase
* Real-time speed monitoring
* Satellite tracking status

### Hardware Setup

* Arduino UNO with GSM and GPS modules
* ESP8266 NodeMCU for cloud communication
* LCD display for live status

### SMS Notification

* Automatic bus stop alert
* Google Maps location sharing
* Passenger notification system

---

## 🔥 Applications

* College Bus Tracking
* Public Transport Monitoring
* School Bus Safety Systems
* Fleet Management
* Smart Transportation Systems

---

## 📈 Future Enhancements

* Mobile application integration
* Geo-fencing alerts
* Voice announcements
* AI-based arrival prediction
* Multi-bus dashboard monitoring
* RFID-based passenger attendance

---

## 🧠 Advantages

* Real-time monitoring
* Low-cost IoT solution
* Improves passenger safety
* Reduces waiting uncertainty
* Easy cloud integration
* Scalable architecture

---

