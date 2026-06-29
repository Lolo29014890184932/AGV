/*
 * File: agv_softtimer.h
 * Author(s): 
 *       Robert Berger
 * Date: 23.10.2024
 * Description: Header file for the SoftTimer class, used for timing and delay
 *              management on an ESP32 using the Arduino framework. The class
 *              provides simple functionality to start a timer and check if the
 *              specified time has expired.
 *
 * Usage:
 *   This header should be included in any project that needs software-based
 *   timing management. The class provides basic start and expiration check methods.
 *
 * Example:
 *   #include "softtimer.h"
 *
 *   SoftTimer myTimer;
 *   myTimer.start(5000);  // Start the timer with a 5-second interval
 *   if (myTimer.isExpired()) {
 *       // Timer has expired, take some action
 *   }
 *
 * License:
 *   This software is copyrighted. All rights reserved.
 *   The usage of this software is governed under the terms of the Creative
 *   Commons Attribution-NonCommercial-NoDerivatives (CC BY-NC-ND) License.
 *   A copy of the license can be found in the root directory of the software.
 */

#ifndef __AGV_SOFTTIMER_H
#define __AGV_SOFTTIMER_H

#include <Arduino.h>

/**
 * @class SoftTimer
 * @brief A simple software timer class using the Arduino millis() function for
 *        timing operations.
 */
class SoftTimer
{
private:
    unsigned long startTime; ///< Stores the start time in milliseconds.
    unsigned long interval;  ///< Stores the time interval in milliseconds.

public:
    /**
     * @brief Default constructor, initializes the timer with no interval.
     */
    SoftTimer() : startTime(0), interval(0) {}

    /**
     * @brief Starts the timer with a specified time interval in milliseconds.
     * @param time_ms Time interval in milliseconds for the timer to run.
     */
    void start(unsigned long time_ms)
    {
        startTime = millis(); // Store the current time at the start
        interval = time_ms;   // Store the provided interval
    }

    /**
     * @brief Starts the timer without specifying an interval (interval will be 0).
     */
    void start()
    {
        startTime = millis(); // Store the current time at the start
        interval = 0;         // Set interval to zero
    }

    /**
     * @brief Checks if the timer has expired based on the previously set interval.
     * @return true if the timer has expired, false otherwise.
     */
    bool isExpired()
    {
        unsigned long currentTime = millis();
        return (currentTime - startTime >= interval); // Check if the interval has passed
    }

    /**
     * @brief Checks if the timer has expired for a custom interval passed as an argument.
     * @param interval_ms The custom time interval in milliseconds.
     * @return true if the custom interval has passed, false otherwise.
     */
    bool isExpired(long interval_ms)
    {
        unsigned long currentTime = millis();
        return (currentTime - startTime >= interval_ms); // Check if the custom interval has passed
    }
};

#endif