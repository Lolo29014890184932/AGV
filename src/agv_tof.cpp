#include "agv_tof.h"
#include <Arduino.h>

// Constructor
TimeOfLight::TimeOfLight() : initialized(false), enabled(true) {
}

// Destructor
TimeOfLight::~TimeOfLight() {
    // No specific cleanup needed for VL53L0X
}

// Initialize the ToF sensor
bool TimeOfLight::begin() {
    // Initialize I2C if not already done (assuming Wire.begin() is called in main.cpp)
    // Wire.begin(); // Uncomment if I2C not initialized elsewhere

    // Initialize the sensor
    if (!sensor.init()) {
        Serial.println("Failed to initialize VL53L0X sensor!");
        initialized = false;
        return false;
    }

    // Set measurement timing budget to 33ms (30 Hz max)
    sensor.setMeasurementTimingBudget(33000);

    // Start continuous measurement mode
    sensor.startContinuous();

    initialized = true;
    Serial.println("VL53L0X sensor initialized successfully.");
    return true;
}

// Read distance measurement from the sensor
TimeOfLightData TimeOfLight::readDistance() {
    TimeOfLightData data;
    data.addr = getI2CAddress();
    data.timestamp_ms = millis();
    data.valid = false;

    if (!initialized) {
        Serial.println("VL53L0X not initialized!");
        data.distance_mm = 0;
        return data;
    }

    if (!enabled) {
        // sensor logically disabled
        data.distance_mm = 0;
        data.valid = false;
        return data;
    }

    // Read distance in millimeters
    uint16_t distance = sensor.readRangeContinuousMillimeters();

    // Check if measurement is valid
    if (sensor.timeoutOccurred()) {
        Serial.println("VL53L0X timeout occurred!");
        data.distance_mm = 0;
    } else {
        data.distance_mm = distance;
        data.valid = true;
    }

    return data;
}

// Check if the sensor is operational
bool TimeOfLight::isOperational() {
    return initialized;
}

// software enable/disable
void TimeOfLight::setEnabled(bool en) {
    enabled = en;
}

bool TimeOfLight::isEnabled() const {
    return enabled;
}

uint16_t TimeOfLight::getI2CAddress()
{
    return sensor.getAddress();
}