#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define SDA_PIN 8
#define SCL_PIN 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("Error: no es troba la pantalla SSD1306!");
    while (true);
  }

  Serial.println("Pantalla iniciada correctament!");

  display.clearDisplay();

  // Títol
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 0);
  display.println("Practica 5");

  // Subtítol
  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("Bus I2C - ESP32-S3");

  // Adreça detectada
  display.setCursor(15, 35);
  display.println("Adreca: 0x3C");

  // Línia separadora
  display.drawLine(0, 45, 128, 45, SSD1306_WHITE);

  // Peu
  display.setCursor(25, 50);
  display.println("Connexio OK!");

  display.display();
}

void loop() {
}