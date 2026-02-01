#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>

BH1750 lightMeter;
constexpr int mosfetPin = 4;

// Simulation variables
bool autoSystemEnabled = true; // System ON/OFF toggle
bool carLightSwitch = false;  // Car light switch
void setup() {
    Serial.begin(9600);
    Wire.begin();
    pinMode(mosfetPin, OUTPUT);
    lightMeter.begin();

    Serial.println("--- Car Auto light Debug Mode ---");
    Serial.println("Commands: 'a' -> Toggle System | 's' -> Car light switch");
}

void loop() {
    // Inputs simulation
    static unsigned long lastTimeOfTurnOnByAutoLight = 0;
    if (Serial.available()) {
        char cmd = Serial.read();
        if (cmd == 'a') {
            if (carLightSwitch == false) {
                autoSystemEnabled = !autoSystemEnabled;
                Serial.print("System State: "); Serial.println(autoSystemEnabled ? "ENABLED" : "DISABLED");
            }
        }
        if (cmd == 's') {
            autoSystemEnabled = false;
            carLightSwitch = !carLightSwitch;
            lastTimeOfTurnOnByAutoLight = 0;
            Serial.print("Car Light Switch Simulation: "); Serial.println(carLightSwitch ? "ON" : "OFF");
        }
    }

    float lux = lightMeter.readLightLevel();


    if (autoSystemEnabled) {
        // Under 30 lux or car light switch is ON
        if (lux < 30.0 and not carLightSwitch) {
            digitalWrite(mosfetPin, HIGH);
            lastTimeOfTurnOnByAutoLight = millis();

        } else if (carLightSwitch) {
            digitalWrite(mosfetPin, HIGH);
        } else if (millis() - lastTimeOfTurnOnByAutoLight >= 15 * 1000) {
            digitalWrite(mosfetPin, LOW);

        }
    } else {
        if (carLightSwitch) {
            digitalWrite(mosfetPin, HIGH);
        }
        else {
            digitalWrite(mosfetPin, LOW); // It's off
        }
    }

    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 1000) {
        Serial.print("Last time of turn on: "); Serial.print(lastTimeOfTurnOnByAutoLight / 1000);
        Serial.print(" How many secodns passed from last turn on: "); Serial.print((millis() - lastTimeOfTurnOnByAutoLight) / 1000);
        Serial.print(" Light: "); Serial.print(lux);
        Serial.print(" lx | autoSystemEnabled: "); Serial.print(autoSystemEnabled ? "ON" : "OFF");
        Serial.print(" | carLightSwitch: "); Serial.println(carLightSwitch ? "ACTIVE" : "OFF");
        lastPrint = millis();
    }
}