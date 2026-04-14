#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// DHT22
#define DHTPIN 12
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Soil Moisture
#define SOIL_PIN 34

void setup() {
  Serial.begin(115200);

  // I2C
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // DHT
  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();
}

void loop() {
  // 🌡️ Read DHT22
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  // 🌱 Read Soil Moisture
  int soilValue = analogRead(SOIL_PIN);

  // Convert to percentage (adjust based on calibration)
  int soilPercent = map(soilValue, 3000, 1200, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  // Serial Monitor
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C  Hum: ");
  Serial.print(hum);
  Serial.print(" %  Soil: ");
  Serial.print(soilPercent);
  Serial.println(" %");

  // LCD Display
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C H:");
  lcd.print(hum, 0);

  lcd.setCursor(0, 1);
  lcd.print("Soil:");
  lcd.print(soilPercent);
  lcd.print("%");

  delay(2000);
}