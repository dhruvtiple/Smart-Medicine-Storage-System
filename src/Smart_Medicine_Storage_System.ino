#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// -------- PIN CONFIGURATION --------
#define DHTPIN 4
#define DHTTYPE DHT11
#define BUZZER_PIN 5

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

// Temperature alarm threshold
#define TEMP_LIMIT 32.0

// Buzzer module is assumed active-LOW.
// If your buzzer test confirms active-HIGH,
// swap these two values.
#define BUZZER_ON LOW
#define BUZZER_OFF HIGH

DHT dht(DHTPIN, DHTTYPE);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void buzzerOff() {
  digitalWrite(BUZZER_PIN, BUZZER_OFF);
}

void buzzerOn() {
  digitalWrite(BUZZER_PIN, BUZZER_ON);
}

void setup() {
  Serial.begin(115200);

  // Set buzzer OFF during startup
  digitalWrite(BUZZER_PIN, BUZZER_OFF);
  pinMode(BUZZER_PIN, OUTPUT);
  buzzerOff();

  // I2C OLED: SDA = GPIO 21, SCL/SCK = GPIO 22
  Wire.begin(21, 22);

  dht.begin();

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS)) {
    Serial.println("OLED not detected!");
    while (true) {
      buzzerOff();
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART MEDICINE");
  display.println("STORAGE SYSTEM");
  display.println();
  display.println("Starting sensor...");
  display.display();

  Serial.println("Smart Medicine Storage System");
  delay(2000);
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART MEDICINE");
  display.println("----------------");

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed! Check wiring.");

    display.println("Sensor error!");
    display.println("Check DHT11 wiring");

    // Never trigger the temperature alarm
    // when the sensor reading is invalid.
    buzzerOff();
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    display.print("Temp: ");
    display.print(temperature, 1);
    display.println(" C");

    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");

    if (temperature > TEMP_LIMIT) {
      Serial.println("WARNING: HIGH TEMPERATURE!");

      display.println();
      display.println("HIGH TEMPERATURE!");
      display.println("BUZZER: ON");

      buzzerOn();
    } else {
      Serial.println("Temperature normal.");

      display.println();
      display.println("Status: NORMAL");
      display.println("Buzzer: OFF");

      buzzerOff();
    }
  }

  display.display();

  Serial.println("------------------------");
  delay(2000);
}
