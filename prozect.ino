#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi credentials
#define WIFI_SSID "Lorem"
#define WIFI_PASSWORD "hello_010204"

// Telegram Bot Token
#define BOT_TOKEN "8589908122:AAGW5vHeZnJiVppSjErL9jK6X2k71Na_pRk"

// DHT11 Sensor
#define DHTPIN D4        // DHT11 data pin connected to D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// OLED Display (128x64, I2C)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Telegram
WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// Timing variables
unsigned long lastTimeBotRan = 0;
unsigned long botRequestDelay = 1000;
unsigned long lastSensorRead = 0;
unsigned long sensorReadDelay = 10000; // Read sensor every 10 seconds (in background)
unsigned long lastBlinkTime = 0;
unsigned long blinkDelay = 2500; // Blink every 2.5 seconds
unsigned long lastEyeMove = 0;
unsigned long eyeMoveDelay = 3000; // Move eyes every 3 seconds
unsigned long lastDisplaySwitch = 0;
unsigned long displaySwitchInterval = 3000; // Switch display every 3 seconds

// Temperature and Humidity variables
float temperature = 0;
float humidity = 0;

// Display mode
enum DisplayMode { EYES, DATA };
DisplayMode currentMode = EYES;
unsigned long lastModeChange = 0;
unsigned long modeDisplayTime = 2000; // Show data for 2 seconds when switched

// Eye animation variables
int eyeX = 0;
int eyeY = 0;
bool isBlinking = false;
unsigned long blinkStartTime = 0;
int blinkDuration = 200;

// Threshold values for alerts
float tempThresholdHigh = 35.0;
float tempThresholdLow = 10.0;
float humidityThresholdHigh = 80.0;
float humidityThresholdLow = 20.0;

// Store chat IDs for notifications
String subscribedUsers[5];
int userCount = 0;

// Alert tracking to prevent spam
bool tempHighAlertSent = false;
bool tempLowAlertSent = false;
bool humidHighAlertSent = false;
bool humidLowAlertSent = false;

void setup() {
  Serial.begin(9600);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Initialize OLED
  // Try 0x3C first, if not working try 0x3D
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found at 0x3C, trying 0x3D..."));
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
      Serial.println(F("SSD1306 allocation failed at both addresses!"));
      Serial.println(F("Check wiring: SDA->D2, SCL->D1"));
      for(;;);
    }
  }
  Serial.println("OLED initialized successfully!");
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Initializing...");
  display.display();
  
  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  display.println("Connecting WiFi");
  display.display();
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi Connection Failed!");
    Serial.println("Check your credentials and WiFi band (2.4GHz only)");
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("WiFi Failed!");
    display.println("Check:");
    display.println("1. SSID/Password");
    display.println("2. 2.4GHz WiFi");
    display.println("3. Serial Monitor");
    display.display();
    while(1); // Stop here
  }
  
  Serial.println("\nWiFi Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi Connected!");
  display.print("IP: ");
  display.println(WiFi.localIP());
  display.display();
  delay(2000);
  
  client.setInsecure();
  
  Serial.println("System Ready!");
  Serial.println("Telegram Bot initialized");
  Serial.println("Send /start to your bot to begin!");
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Read sensor data in background (doesn't affect display)
  if (currentMillis - lastSensorRead >= sensorReadDelay) {
    readSensorData();
    lastSensorRead = currentMillis;
  }
  
  // Auto switch between EYES and DATA every 3 seconds
  if (currentMillis - lastDisplaySwitch >= displaySwitchInterval) {
    if (currentMode == EYES) {
      currentMode = DATA;
      Serial.println("Switching to DATA mode");
      displayDataOnOLED();
    } else {
      currentMode = EYES;
      Serial.println("Switching to EYES mode");
    }
    lastDisplaySwitch = currentMillis;
  }
  
  // Display based on current mode
  if (currentMode == EYES) {
    handleEyeAnimation();
  }
  
  // Check for Telegram messages
  if (currentMillis - lastTimeBotRan >= botRequestDelay) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    
    while (numNewMessages) {
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    
    lastTimeBotRan = currentMillis;
  }
}

void handleEyeAnimation() {
  unsigned long currentMillis = millis();
  
  // Handle blinking
  if (currentMillis - lastBlinkTime >= blinkDelay && !isBlinking) {
    isBlinking = true;
    blinkStartTime = currentMillis;
    lastBlinkTime = currentMillis;
  }
  
  if (isBlinking && currentMillis - blinkStartTime >= blinkDuration) {
    isBlinking = false;
  }
  
  // Handle eye movement
  if (currentMillis - lastEyeMove >= eyeMoveDelay) {
    eyeX = random(-8, 9);
    eyeY = random(-4, 5);
    lastEyeMove = currentMillis;
  }
  
  drawEyes();
}

void drawEyes() {
  display.clearDisplay();
  
  // Left eye
  int leftEyeCenterX = 40;
  int leftEyeCenterY = 32;
  
  // Right eye
  int rightEyeCenterX = 88;
  int rightEyeCenterY = 32;
  
  if (isBlinking) {
    // Draw closed eyes (horizontal lines)
    display.drawLine(leftEyeCenterX - 12, leftEyeCenterY, leftEyeCenterX + 12, leftEyeCenterY, SSD1306_WHITE);
    display.drawLine(rightEyeCenterX - 12, rightEyeCenterY, rightEyeCenterX + 12, rightEyeCenterY, SSD1306_WHITE);
  } else {
    // Draw left eye
    display.fillCircle(leftEyeCenterX, leftEyeCenterY, 14, SSD1306_WHITE); // Outer white
    display.fillCircle(leftEyeCenterX, leftEyeCenterY, 12, SSD1306_BLACK); // Inner black
    display.fillCircle(leftEyeCenterX + eyeX, leftEyeCenterY + eyeY, 6, SSD1306_WHITE); // Pupil
    display.fillCircle(leftEyeCenterX + eyeX + 2, leftEyeCenterY + eyeY - 2, 2, SSD1306_BLACK); // Highlight
    
    // Draw right eye
    display.fillCircle(rightEyeCenterX, rightEyeCenterY, 14, SSD1306_WHITE);
    display.fillCircle(rightEyeCenterX, rightEyeCenterY, 12, SSD1306_BLACK);
    display.fillCircle(rightEyeCenterX + eyeX, rightEyeCenterY + eyeY, 6, SSD1306_WHITE);
    display.fillCircle(rightEyeCenterX + eyeX + 2, rightEyeCenterY + eyeY - 2, 2, SSD1306_BLACK);
  }
  
  // Show temperature alert expression
  if (temperature > tempThresholdHigh || humidity > humidityThresholdHigh) {
    // Worried eyebrows (raised)
    display.drawLine(leftEyeCenterX - 14, leftEyeCenterY - 18, leftEyeCenterX + 14, leftEyeCenterY - 20, SSD1306_WHITE);
    display.drawLine(rightEyeCenterX - 14, rightEyeCenterY - 20, rightEyeCenterX + 14, rightEyeCenterY - 18, SSD1306_WHITE);
  } else if (temperature < tempThresholdLow || humidity < humidityThresholdLow) {
    // Sad eyebrows (angled down)
    display.drawLine(leftEyeCenterX - 14, leftEyeCenterY - 20, leftEyeCenterX + 14, leftEyeCenterY - 18, SSD1306_WHITE);
    display.drawLine(rightEyeCenterX - 14, rightEyeCenterY - 18, rightEyeCenterX + 14, rightEyeCenterY - 20, SSD1306_WHITE);
  } else {
    // Normal eyebrows (slightly curved)
    display.drawLine(leftEyeCenterX - 14, leftEyeCenterY - 18, leftEyeCenterX + 14, leftEyeCenterY - 18, SSD1306_WHITE);
    display.drawLine(rightEyeCenterX - 14, rightEyeCenterY - 18, rightEyeCenterX + 14, rightEyeCenterY - 18, SSD1306_WHITE);
  }
  
  display.display();
}

void readSensorData() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  
  temperature = t;
  humidity = h;
  
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print("°C | Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
  
  checkThresholds();
}

void displayDataOnOLED() {
  display.clearDisplay();
  
  // Title
  display.setTextSize(1);
  display.setCursor(15, 0);
  display.println("DHT11 Monitor");
  
  // Temperature
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print("T:");
  display.print(temperature, 1);
  display.setTextSize(1);
  display.print("o");
  display.setTextSize(2);
  display.print("C");
  
  // Humidity
  display.setCursor(0, 45);
  display.print("H:");
  display.print(humidity, 1);
  display.print("%");
  
  display.display();
}

void checkThresholds() {
  String alertMessage = "";
  bool sendAlert = false;
  
  // Check temperature high
  if (temperature > tempThresholdHigh && !tempHighAlertSent) {
    alertMessage = "⚠️ HIGH TEMPERATURE ALERT!\nCurrent: " + String(temperature, 1) + "°C\nThreshold: " + String(tempThresholdHigh, 1) + "°C";
    tempHighAlertSent = true;
    tempLowAlertSent = false;
    sendAlert = true;
  } else if (temperature <= tempThresholdHigh) {
    tempHighAlertSent = false;
  }
  
  // Check temperature low
  if (temperature < tempThresholdLow && !tempLowAlertSent) {
    if (alertMessage != "") alertMessage += "\n\n";
    alertMessage += "⚠️ LOW TEMPERATURE ALERT!\nCurrent: " + String(temperature, 1) + "°C\nThreshold: " + String(tempThresholdLow, 1) + "°C";
    tempLowAlertSent = true;
    tempHighAlertSent = false;
    sendAlert = true;
  } else if (temperature >= tempThresholdLow) {
    tempLowAlertSent = false;
  }
  
  // Check humidity high
  if (humidity > humidityThresholdHigh && !humidHighAlertSent) {
    if (alertMessage != "") alertMessage += "\n\n";
    alertMessage += "⚠️ HIGH HUMIDITY ALERT!\nCurrent: " + String(humidity, 1) + "%\nThreshold: " + String(humidityThresholdHigh, 1) + "%";
    humidHighAlertSent = true;
    humidLowAlertSent = false;
    sendAlert = true;
  } else if (humidity <= humidityThresholdHigh) {
    humidHighAlertSent = false;
  }
  
  // Check humidity low
  if (humidity < humidityThresholdLow && !humidLowAlertSent) {
    if (alertMessage != "") alertMessage += "\n\n";
    alertMessage += "⚠️ LOW HUMIDITY ALERT!\nCurrent: " + String(humidity, 1) + "%\nThreshold: " + String(humidityThresholdLow, 1) + "%";
    humidLowAlertSent = true;
    humidHighAlertSent = false;
    sendAlert = true;
  } else if (humidity >= humidityThresholdLow) {
    humidLowAlertSent = false;
  }
  
  if (sendAlert && alertMessage != "") {
    sendAlertToSubscribers(alertMessage);
  }
}

void sendAlertToSubscribers(String message) {
  for (int i = 0; i < userCount; i++) {
    bot.sendMessage(subscribedUsers[i], message, "");
  }
}

void handleNewMessages(int numNewMessages) {
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String text = bot.messages[i].text;
    String from_name = bot.messages[i].from_name;
    
    Serial.println("Message from " + from_name + ": " + text);
    
    if (text == "/start") {
      String welcome = "🌡️ DHT11 Weather Monitor Bot 👀\n\n";
      welcome += "Available commands:\n";
      welcome += "/start - Show this menu\n";
      welcome += "/status - Get current readings\n";
      welcome += "/subscribe - Subscribe to alerts\n";
      welcome += "/unsubscribe - Unsubscribe from alerts\n";
      welcome += "/settemp - Set temperature thresholds\n";
      welcome += "/sethum - Set humidity thresholds\n";
      bot.sendMessage(chat_id, welcome, "");
    }
    
    if (text == "/status") {
      String message = "📊 Current Readings:\n\n";
      message += "🌡️ Temperature: " + String(temperature, 1) + "°C\n";
      message += "💧 Humidity: " + String(humidity, 1) + "%\n\n";
      message += "Thresholds:\n";
      message += "Temp: " + String(tempThresholdLow, 1) + "°C - " + String(tempThresholdHigh, 1) + "°C\n";
      message += "Humidity: " + String(humidityThresholdLow, 1) + "% - " + String(humidityThresholdHigh, 1) + "%";
      bot.sendMessage(chat_id, message, "");
    }
    
    if (text == "/subscribe") {
      bool alreadySubscribed = false;
      for (int j = 0; j < userCount; j++) {
        if (subscribedUsers[j] == chat_id) {
          alreadySubscribed = true;
          break;
        }
      }
      
      if (!alreadySubscribed && userCount < 5) {
        subscribedUsers[userCount] = chat_id;
        userCount++;
        bot.sendMessage(chat_id, "✅ You are now subscribed to alerts!", "");
      } else if (alreadySubscribed) {
        bot.sendMessage(chat_id, "ℹ️ You are already subscribed!", "");
      } else {
        bot.sendMessage(chat_id, "❌ Subscriber limit reached!", "");
      }
    }
    
    if (text == "/unsubscribe") {
      for (int j = 0; j < userCount; j++) {
        if (subscribedUsers[j] == chat_id) {
          for (int k = j; k < userCount - 1; k++) {
            subscribedUsers[k] = subscribedUsers[k + 1];
          }
          userCount--;
          bot.sendMessage(chat_id, "✅ You are now unsubscribed from alerts!", "");
          return;
        }
      }
      bot.sendMessage(chat_id, "ℹ️ You are not subscribed!", "");
    }
    
    if (text == "/settemp") {
      String message = "Current temperature thresholds:\n";
      message += "Low: " + String(tempThresholdLow, 1) + "°C\n";
      message += "High: " + String(tempThresholdHigh, 1) + "°C\n\n";
      message += "To modify, edit the code and reupload.";
      bot.sendMessage(chat_id, message, "");
    }
    
    if (text == "/sethum") {
      String message = "Current humidity thresholds:\n";
      message += "Low: " + String(humidityThresholdLow, 1) + "%\n";
      message += "High: " + String(humidityThresholdHigh, 1) + "%\n\n";
      message += "To modify, edit the code and reupload.";
      bot.sendMessage(chat_id, message, "");
    }
  }
}