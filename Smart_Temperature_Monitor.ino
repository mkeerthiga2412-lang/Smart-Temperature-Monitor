#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// DHT22 configuration
DHTesp dht;

#define DHT_PIN 23

void setup() {

  Serial.begin(115200);

  // LCD SDA = 21, SCL = 22
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Initialize DHT22
  dht.setup(DHT_PIN, DHTesp::DHT22);

  lcd.setCursor(0, 0);
  lcd.print("Smart Temperature");

  lcd.setCursor(0, 1);
  lcd.print("Monitor Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  TempAndHumidity data = dht.getTempAndHumidity();

  float temp = data.temperature;
  float hum = data.humidity;

  if (isnan(temp) || isnan(hum)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    delay(2000);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print((char)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(hum, 1);
  lcd.print("%   ");

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(hum);
  Serial.println("%");

  delay(2000);
}
