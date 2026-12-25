
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <LiquidCrystal_I2C.h>

// I2C devices
Adafruit_BME280 bme;
LiquidCrystal_I2C lcd(0x27, 20, 4);

// ESP32 I2C pins
#define SDA_PIN 21
#define SCL_PIN 22

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("WEATHER STATION");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  // Initialize BME280
  if (!bme.begin(0x76)) {
    Serial.println("BME280 NOT detected!");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("BME280 ERROR!");
    
    while (1) {
      delay(100);
    }
  }

  Serial.println("BME280 detected!");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sensor Connected!");
  delay(1500);
  lcd.clear();
}

void loop() {
  float temperature = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0F;

  // Serial Monitor
  Serial.println("===== WEATHER DATA =====");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  Serial.println("========================");

  // LCD Row 1
  lcd.setCursor(0, 0);
  lcd.print("WEATHER STATION    ");

  // LCD Row 2
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temperature, 2);
  lcd.print(" C       ");

  // LCD Row 3
  lcd.setCursor(0, 2);
  lcd.print("Humidity: ");
  lcd.print(humidity, 2);
  lcd.print(" %   ");

  // LCD Row 4
  lcd.setCursor(0, 3);
  lcd.print("Press: ");
  lcd.print(pressure, 2);
  lcd.print(" hPa ");

  delay(2000);
}
