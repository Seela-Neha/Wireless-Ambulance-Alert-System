#include <SPI.h>
#include <LoRa.h>

#define BUTTON_PIN 4

// LoRa pins
#define SS 18
#define RST 14
#define DIO0 26

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(433E6)) {   // Use 433E6 or 868E6 as per module
    Serial.println("LoRa init failed!");
    while (1);
  }

  Serial.println("LoRa Transmitter Ready");
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("Button Pressed - Sending Alert");

    LoRa.beginPacket();
    LoRa.print("AMBULANCE_ALERT");
    LoRa.endPacket();

    Serial.println("Alert Sent");

    delay(2000); // avoid multiple sends
  }
}
