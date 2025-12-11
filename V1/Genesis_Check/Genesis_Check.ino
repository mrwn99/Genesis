#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include <ESP32Servo.h>

// --- PINS ---
#define AIN1 33
#define AIN2 25
#define PWMA 32
#define BIN1 27
#define BIN2 14
#define PWMB 26
#define SERVO_PIN 4
#define TRIG_PIN 5
#define ECHO_PIN 18
#define PIN_LEDS 13
#define NUM_LEDS 4

Servo monServo;
Adafruit_NeoPixel leds(NUM_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  monServo.attach(SERVO_PIN);
  monServo.write(90);

  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);

  leds.begin(); leds.show();

  Wire.begin(21, 22);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("Erreur OLED")); 
  }
  display.clearDisplay();
  display.setTextSize(1); display.setTextColor(WHITE);
  display.setCursor(0,0); display.println("GENESIS V1 READY");
  display.display();
  delay(1000);
}

void loop() {
  // Test simple : Clignote LED + Bouge Servo
  leds.setPixelColor(0, leds.Color(255,0,0)); leds.show();
  monServo.write(80);
  delay(500);
  leds.setPixelColor(0, leds.Color(0,255,0)); leds.show();
  monServo.write(100);
  delay(500);
}