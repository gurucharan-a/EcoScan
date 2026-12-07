/*
  EcoScan — ESP32 + HX711 + servo hardware demo for Wokwi

  Pin mapping (Wokwi ESP32 DevKit):
    HX711 VCC  -> 3V3
    HX711 GND  -> GND
    HX711 DT   -> GPIO 12
    HX711 SCK  -> GPIO 13
    Servo V+   -> 5V
    Servo GND  -> GND (shared ground)
    Servo PWM  -> GPIO 14

  Open the Serial Monitor and send one command:
    R = REUSE (30 degrees)
    P = REPAIR (70 degrees)
    C = RECYCLE (110 degrees)
    H = HAZARDOUS (150 degrees)
    Q = QUARANTINE / safe position (90 degrees)

  The Wokwi HX711 part provides an adjustable virtual load-cell input.
  This is a hardware-component demo, not the full cloud/backend connection.
*/
#include <Arduino.h>
#include <ESP32Servo.h>
#include "HX711.h"

static constexpr int SERVO_PIN = 14;
static constexpr int HX711_DOUT = 12;
static constexpr int HX711_SCK = 13;
static constexpr int SAFE_ANGLE = 90;
static constexpr int MIN_ANGLE = 20;
static constexpr int MAX_ANGLE = 160;
// Wokwi 5kg model: 2100 raw counts / 5000 g = 0.42 counts per gram.
// Recalibrate this factor for the real load cell before physical deployment.
static constexpr float SCALE_FACTOR = 0.42f;

Servo diverter;
HX711 loadCell;
unsigned long lastWeightLog = 0;

void printHelp() {
  Serial.println();
  Serial.println("EcoScan hardware demo ready.");
  Serial.println("Send R=REUSE, P=REPAIR, C=RECYCLE, H=HAZARDOUS, Q=QUARANTINE");
  Serial.println("The servo returns to 90 degrees after each movement.");
  Serial.println();
}

void executeSort(const String& command) {
  String destination;
  int targetAngle = SAFE_ANGLE;

  if (command == "R" || command == "REUSE") {
    destination = "REUSE";
    targetAngle = 30;
  } else if (command == "P" || command == "REPAIR") {
    destination = "REPAIR";
    targetAngle = 70;
  } else if (command == "C" || command == "RECYCLE") {
    destination = "RECYCLE";
    targetAngle = 110;
  } else if (command == "H" || command == "HAZARDOUS") {
    destination = "HAZARDOUS";
    targetAngle = 150;
  } else if (command == "Q" || command == "QUARANTINE") {
    destination = "QUARANTINE";
    targetAngle = SAFE_ANGLE;
  } else {
    Serial.println("Unknown command. Send R, P, C, H or Q.");
    return;
  }

  targetAngle = constrain(targetAngle, MIN_ANGLE, MAX_ANGLE);
  Serial.printf("SORT command: destination=%s angle=%d\n",
                destination.c_str(), targetAngle);

  diverter.write(targetAngle);
  delay(1800);

  diverter.write(SAFE_ANGLE);
  Serial.println("Servo parked at 90 degrees.");
  Serial.println("Movement completed; bin deposit is not sensed.");
}

void setup() {
  Serial.begin(115200);
  delay(300);

  diverter.setPeriodHertz(50);
  diverter.attach(SERVO_PIN, 500, 2400);
  diverter.write(SAFE_ANGLE);

  loadCell.begin(HX711_DOUT, HX711_SCK);
  loadCell.set_scale(SCALE_FACTOR);
  if (loadCell.is_ready()) {
    loadCell.tare();
    Serial.println("HX711 tare complete.");
  } else {
    Serial.println("HX711 not ready yet; check wiring.");
  }

  Serial.println("ESP32 booted. Servo parked safely at 90 degrees.");
  printHelp();
}

void loop() {
  if (millis() - lastWeightLog >= 1000) {
    lastWeightLog = millis();
    if (loadCell.is_ready()) {
      const float weightG = loadCell.get_units(3);
      Serial.printf("HX711 weight: %.1f g\n", weightG);
    } else {
      Serial.println("HX711 waiting for load-cell data...");
    }
  }

  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();
    if (command.length()) executeSort(command);
  }
  delay(10);
}
