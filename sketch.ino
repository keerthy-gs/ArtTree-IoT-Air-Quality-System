#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHTesp.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin connections
const int DHT_PIN = 15;
const int GAS_PIN = 34;
const int PURIFIER_LED_PIN = 4;

// Purifier control thresholds
const int GAS_THRESHOLD_ON = 2000;
const int GAS_THRESHOLD_OFF = 1700;

// OLED settings
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const int OLED_RESET = -1;
const int OLED_ADDRESS = 0x3C;
const char* thingSpeakServer = "http://api.thingspeak.com/update";
String writeAPIKey = "YOUR_WRITE_API_KEY";

DHTesp dhtSensor;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

bool purifierOn = false;
unsigned long lastUploadTime = 0;
const unsigned long uploadInterval = 20000;


void showStartupScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(20, 15);
  display.println("ArtTree IoT");

  display.setCursor(8, 30);
  display.println("Air Quality System");

  display.setCursor(25, 45);
  display.println("Starting...");

  display.display();
}


void setup() {
  Serial.begin(115200);
  Serial.print("Connecting to WiFi");

WiFi.begin("Wokwi-GUEST", "", 6);

while (WiFi.status() != WL_CONNECTED) {
  delay(200);
  Serial.print(".");
}

Serial.println();
Serial.println("WiFi connected!");

Serial.print("ESP32 IP address: ");
Serial.println(WiFi.localIP());

  // Start the DHT22 sensor
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  pinMode(GAS_PIN, INPUT);
  pinMode(PURIFIER_LED_PIN, OUTPUT);

  digitalWrite(PURIFIER_LED_PIN, LOW);

  // Start I2C using ESP32 pins
  Wire.begin(21, 22);

  // Start the OLED display
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {
    Serial.println("OLED display could not be started.");

    while (true) {
      delay(1000);
    }
  }

  showStartupScreen();
  delay(1500);

  Serial.println("ArtTree IoT Air Quality System");
  Serial.println("--------------------------------");
}


void loop() {
  TempAndHumidity sensorData =
    dhtSensor.getTempAndHumidity();

  int gasValue = analogRead(GAS_PIN);

  // Hysteresis prevents rapid ON/OFF switching
  if (!purifierOn &&
      gasValue >= GAS_THRESHOLD_ON) {
    purifierOn = true;
  } else if (
      purifierOn &&
      gasValue <= GAS_THRESHOLD_OFF
  ) {
    purifierOn = false;
  }

  digitalWrite(
    PURIFIER_LED_PIN,
    purifierOn ? HIGH : LOW
  );

String airQuality;
int airQualityLevel;

if (gasValue < 1200) {
  airQuality = "GOOD";
  airQualityLevel = 1;
} else if (gasValue < 2000) {
  airQuality = "MODERATE";
  airQualityLevel = 2;
} else {
  airQuality = "POOR";
  airQualityLevel = 3;
}

  // Serial Monitor output
  Serial.println("ArtTree Sensor Reading");

  Serial.print("Temperature: ");
  Serial.print(sensorData.temperature, 1);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(sensorData.humidity, 1);
  Serial.println(" %");

  Serial.print("Gas Sensor Value: ");
  Serial.println(gasValue);

  Serial.print("Air Quality: ");
  Serial.println(airQuality);

  Serial.print("Purifier: ");
  Serial.println(purifierOn ? "ON" : "OFF");

  Serial.println("--------------------------------");

  // OLED display output
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("ArtTree Air Monitor");

  display.setCursor(0, 12);
  display.print("Temp: ");
  display.print(sensorData.temperature, 1);
  display.println(" C");

  display.setCursor(0, 22);
  display.print("Humidity: ");
  display.print(sensorData.humidity, 1);
  display.println(" %");

  display.setCursor(0, 32);
  display.print("Gas: ");
  display.println(gasValue);

  display.setCursor(0, 42);
  display.print("Air: ");
  display.println(airQuality);

  display.setCursor(0, 52);
  display.print("Purifier: ");
  display.println(purifierOn ? "ON" : "OFF");

  display.display();

  if (millis() - lastUploadTime >= uploadInterval) {
  lastUploadTime = millis();

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String url = String(thingSpeakServer) +
                 "?api_key=" + writeAPIKey +
                 "&field1=" + String(sensorData.temperature, 1) +
                 "&field2=" + String(sensorData.humidity, 1) +
                 "&field3=" + String(gasValue) +
                 "&field4=" + String(purifierOn ? 1 : 0) +
                 "&field5=" + String(airQualityLevel);

    http.begin(client, url);

    int responseCode = http.GET();

    Serial.print("ThingSpeak response: ");
    Serial.println(responseCode);

    http.end();
  }
}

  delay(2000);
}