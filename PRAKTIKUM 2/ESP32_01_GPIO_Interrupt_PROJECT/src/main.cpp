#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define LED_PIN 2
#define BUTTON_PIN 15

volatile bool resetAlarm = false;
bool alarmState = false;

void IRAM_ATTR handleInterrupt() {
  resetAlarm = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), handleInterrupt, FALLING);

  dht.begin();

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal");
    while(true);
  }

  display.clearDisplay();
}

void loop() {
  float suhu = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(suhu) || isnan(hum)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" C\tHumidity: ");
  Serial.print(hum);
  Serial.println(" %");

  if (suhu > 30 && !alarmState) {
    Serial.println("WARNING! Suhu tinggi terdeteksi.");
    alarmState = true;
    digitalWrite(LED_PIN, HIGH);
  }

  if (resetAlarm) {
    Serial.println("Alarm di-reset.");
    alarmState = false;
    digitalWrite(LED_PIN, LOW);
    resetAlarm = false;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.print("Suhu: ");
  display.print(suhu);
  display.println(" C");

  display.print("Humidity: ");
  display.print(hum);
  display.println(" %");

  if (alarmState) {
    display.setCursor(0,40);
    display.setTextSize(2);
    display.println("WARNING!");
  }

  display.display();
  delay(2000);
}