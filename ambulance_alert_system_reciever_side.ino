#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address (commonly 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// LoRa pins
#define SS 18
#define RST 14
#define DIO0 26

// Outputs
#define BUZZER 25
#define RED_LED 32
#define YELLOW_LED 33
#define GREEN_LED 34

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, HIGH); // Normal green

  lcd.init();
  lcd.backlight();
  lcd.print("Waiting...");

  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed!");
    while (1);
  }

  Serial.println("LoRa Receiver Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String message = "";

    while (LoRa.available()) {
      message += (char)LoRa.read();
    }

    Serial.print("Received: ");
    Serial.println(message);

    if (message == "AMBULANCE_ALERT") {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("AMBULANCE");
      lcd.setCursor(0, 1);
      lcd.print("GIVE WAY!");

      digitalWrite(GREEN_LED, LOW);
      digitalWrite(YELLOW_LED, LOW);
      digitalWrite(RED_LED, HIGH);
      digitalWrite(BUZZER, HIGH);

      delay(5000);  // alert duration

      digitalWrite(BUZZER, LOW);
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);

      lcd.clear();
      lcd.print("Normal Mode");
    }
  }
}
