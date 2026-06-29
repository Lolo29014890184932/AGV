#ifndef AGV_TOF_H
#define AGV_TOF_H

#include <VL53L0X.h>
#include <Wire.h>

// Data structure for Time-of-Light sensor readings
struct TimeOfLightData
{
    uint16_t addr;
    uint16_t distance_mm;  // Measured distance in millimeters
    uint32_t timestamp_ms; // Timestamp of the measurement (from millis())
    bool valid;            // True if measurement is valid, false on error
};

// Class for Time-of-Light distance sensor management
class TimeOfLight {
public:
    TimeOfLight();
    ~TimeOfLight();

    // Initialize the sensor
    bool begin();

    // Read distance measurement
    TimeOfLightData readDistance();

    // Check if sensor is operational
    bool isOperational();

    // software enable flag (sensor may still read but allows application control)
    void setEnabled(bool en);
    bool isEnabled() const;

    uint16_t getI2CAddress();

private:
    VL53L0X sensor;        // VL53L0X sensor instance
    bool initialized;      // Flag indicating if sensor was successfully initialized
    bool enabled;          // application-level enable/disable state
};

#endif // AGV_TOF_H