
#include <WiFi.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ======================================
// WINTERGUARD
// GitHub-safe ESP32 firmware
// ======================================

// ======================================
// WIFI CONFIGURATION
// ======================================

// Enter your own Wi-Fi credentials locally.
// Never publish actual passwords on GitHub.

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ======================================
// AWS CONFIGURATION
// ======================================

// AWS API Gateway endpoint intentionally omitted.
// Configure your own endpoint locally if enabling
// cloud upload functionality.

// ======================================
// PIN CONFIGURATION
// ======================================

#define DHT_PIN       4
#define DHT_TYPE      DHT22

#define OLED_SDA      21
#define OLED_SCL      27

#define BUZZER_PIN    33
#define LED_PIN       32
#define BUTTON_PIN    13

// ======================================
// OLED CONFIGURATION
// ======================================

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

// ======================================
// WINTERGUARD SETTINGS
// ======================================

float temperatureLimit = 8.0;
bool systemEnabled = true;

// ======================================
// TIMING
// ======================================

unsigned long lastReading = 0;
unsigned long lastReconnect = 0;
unsigned long lastPageChange = 0;

const unsigned long readingInterval = 2500;
const unsigned long reconnectInterval = 10000;
const unsigned long pageInterval = 3000;

// ======================================
// BUTTON DEBOUNCE
// ======================================

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

bool wifiStarted = false;
bool showPMPage = false;

// ======================================
// OBJECTS
// ======================================

DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ======================================
// BUTTON CONTROL
// ======================================

void handleButton() {

  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime >= debounceDelay) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      if (stableButtonState == LOW) {

        systemEnabled = !systemEnabled;

        Serial.println(
          systemEnabled ? "SYSTEM ON" : "SYSTEM OFF"
        );

        digitalWrite(BUZZER_PIN, LOW);
        digitalWrite(LED_PIN, LOW);

        lastReading = 0;
      }
    }
  }

  lastButtonReading = reading;
}

// ======================================
// WIFI CONNECTION
// ======================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("Connecting to hotspot...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  wifiStarted = true;
  lastReconnect = millis();
}

void handleWiFi() {

  if (WiFi.status() == WL_CONNECTED) {

    if (wifiStarted) {

      Serial.println("WiFi Connected!");

      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());

      wifiStarted = false;
    }

    return;
  }

  if (millis() - lastReconnect >= reconnectInterval) {

    lastReconnect = millis();

    Serial.println("WiFi Disconnected. Reconnecting...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    wifiStarted = true;
  }
}

// ======================================
// DISPLAY SYSTEM OFF
// ======================================

void displaySystemOff() {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(10, 15);
  display.println("WinterGuard");

  display.setCursor(35, 45);
  display.println("SYSTEM OFF");

  display.display();
}

// ======================================
// DISPLAY SENSOR ERROR
// ======================================

void displaySensorError() {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(10, 5);
  display.println("WinterGuard");

  display.setCursor(10, 35);
  display.println("DHT22 ERROR!");

  display.display();
}

// ======================================
// TWO-PAGE OLED DISPLAY
// ======================================

void displayReadings(
  float temperature,
  float humidity,
  bool alert
) {

  if (millis() - lastPageChange >= pageInterval) {

    lastPageChange = millis();
    showPMPage = !showPMPage;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("WinterGuard");

  if (!showPMPage) {

    // PAGE 1: ENVIRONMENTAL DATA

    display.setCursor(0, 17);
    display.print("Temperature: ");
    display.print(temperature, 1);
    display.println(" C");

    display.setCursor(0, 31);
    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");

    display.setCursor(0, 45);
    display.print("WiFi: ");
    display.println(
      WiFi.status() == WL_CONNECTED ?
      "Connected" : "Offline"
    );

    display.setCursor(0, 57);
    display.println("Page 1/2");

  } else {

    // PAGE 2: AIR QUALITY

    display.setCursor(0, 17);
    display.println("AIR QUALITY");

    display.setCursor(0, 31);
    display.println("PM2.5: --");

    display.setCursor(0, 43);
    display.println("PM10:  --");

    display.setCursor(0, 57);
    display.println("Page 2/2");
  }

  display.display();
}

// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS)) {

    Serial.println("OLED initialization failed!");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(10, 10);
  display.println("WinterGuard");

  display.println();
  display.println("Starting system...");

  display.display();

  WiFi.mode(WIFI_STA);
  connectWiFi();

  lastReading = millis() - readingInterval;
  lastPageChange = millis();

  Serial.println("WinterGuard Ready!");
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {

  handleButton();

  if (!systemEnabled) {

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    displaySystemOff();

    delay(20);
    return;
  }

  handleWiFi();
  handleButton();

  if (!systemEnabled) return;

  if (millis() - lastReading < readingInterval) {
    return;
  }

  lastReading = millis();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT22 SENSOR ERROR!");

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    displaySensorError();
    return;
  }

  bool alert = temperature > temperatureLimit;

  digitalWrite(BUZZER_PIN, alert ? HIGH : LOW);
  digitalWrite(LED_PIN, alert ? HIGH : LOW);

  Serial.println("------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Status: ");
  Serial.println(alert ? "WARNING" : "NORMAL");

  Serial.print("WiFi: ");
  Serial.println(
    WiFi.status() == WL_CONNECTED ?
    "Connected" : "Disconnected"
  );

  Serial.print("System: ");
  Serial.println(systemEnabled ? "ON" : "OFF");

  displayReadings(temperature, humidity, alert);
}
