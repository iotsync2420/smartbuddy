# 🌤️ WeatherBuddy: Smart IoT Weather Monitoring System

A cute and smart **IoT-based Weather Monitoring System** built using **NodeMCU (ESP8266)**, **DHT11 sensor**, and an **OLED display**. The system measures real-time temperature and humidity and displays them visually on an OLED screen — enhanced with **animated OLED eyes** for a friendly touch 👀✨.

An **advanced Telegram Bot feature** allows users to remotely check accurate weather conditions directly from the sensor.

---

## 🚀 Features

* 📡 Real-time **Temperature & Humidity Monitoring**
* 🖥️ **OLED Display Output**

  * Weather readings
  * Cute animated **OLED eyes** for visual appeal
* 🤖 **Telegram Bot Integration** (Advanced Feature)

  * Get live weather updates via Telegram chat
  * Data is accurate as it comes directly from the physical sensor
* 🌐 IoT-enabled using **Wi-Fi (NodeMCU ESP8266)**

---

## 🛠️ Hardware Components Used

* NodeMCU (ESP8266)
* DHT11 Temperature & Humidity Sensor
* OLED Display (I2C)
* Jumper Wires
* Breadboard / PCB
* Power Supply (USB)

---

## 💻 Software & Tools

* Arduino IDE
* ESP8266 Board Package
* Required Libraries:

  * `DHT.h`
  * `Adafruit_SSD1306.h`
  * `Adafruit_GFX.h`
  * `ESP8266WiFi.h`
  * `UniversalTelegramBot.h`

---

## ⚙️ System Working

1. The **DHT11 sensor** continuously senses temperature and humidity from the environment.
2. NodeMCU processes the sensor data.
3. Readings are displayed on the **OLED screen**, along with animated OLED eyes for a cute interface.
4. NodeMCU connects to Wi-Fi and communicates with the **Telegram Bot**.
5. When a user sends a command (e.g., `/weather`) to the bot, the system responds with **real-time weather data**.

---

## 🤖 Telegram Bot – Advanced Feature

* The Telegram bot is connected to the NodeMCU via Wi-Fi.
* Users can request weather updates anytime, anywhere.
* Unlike API-based weather apps, this bot provides **sensor-based local weather data**, ensuring higher accuracy for the specific location.

**Example Commands:**

* `/start` – Initialize the bot
* `/weather` – Get current temperature and humidity

---

## 📷 Output Preview

* OLED shows:

  * Temperature (°C)
  * Humidity (%)
  * Cute OLED eyes animation 👀
* Telegram chat displays real-time weather status

##

---

## 📌 Applications

* Smart Home Weather Monitoring
* Educational IoT Projects
* Mini Desk Weather Assistant
* College Mini Project / IoT Showcase

---

## ❤️ Conclusion

This project combines **IoT, sensors, and user-friendly design** to create an interactive and reliable weather monitoring system. The addition of **OLED eyes** makes it visually engaging, while the **Telegram bot** adds powerful remote accessibility.

---

> *Built with curiosity, creativity, and a touch of cuteness 👀🌦️*

