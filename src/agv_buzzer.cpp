
/*
 * File: agv_buzzer.h
 * Author(s):
 *       Robert Berger
 * Date: 04.06.2024
 * Description: Header file for the Buzzer Controller functionality.
 *              This file contains the definitions and declarations for
 *              functions and structures used to control a buzzer with
 *              an ESP32. The buzzer can be controlled in different modes
 *              like on/off, single beep, and multiple beeps.
 *
 * Usage:
 *   This header file should be included in a project where buzzer
 *   control is required using an ESP32. The corresponding implementation
 *   is in the agv_buzzer.cpp file.
 *
 * Example:
 *   #include "agv_buzzer.h"
 *   agv_buzzerOn(1000);  // Turns the buzzer on at 1000 Hz
 *
 * License:
 *   This software is copyrighted. All rights reserved.
 *   The usage of this software is governed under the terms of the
 *   Creative Commons Attribution-NonCommercial-NoDerivatives (CC BY-NC-ND)
 *   License. A copy of the license can be found in the root directory
 *   of the software.
 */

#include <Arduino.h>
#include "agv_config.h"
#include "utils/agv_utils.h"
#include "utils/softtimer.h"
#include "utils/agv_logging.h"
#include "agv_buzzer.h"

/********************************************************************************
 *                      macro definitions and constant definitions
 * ****************************************************************************/


#define BUZZER_TEST_DELAY_MS 1000

const unsigned long MAX_TIME_MS = 0xFFFFFFFF;     // größte unsigned long zahl im 4Byte Rahmen
const unsigned long MAX_COUNT_VALUE = 0xFFFFFFFF; // größte unsigned long zahl im 4Byte Rahmen

// PWM settings for the buzzer
const int RESOLUTION = 8;
const int BUZZER_PWM_CHANNEL = 1; // Low-Speed Channel

SoftTimer myBuzzerTimer; // Erstelle einen SoftTimer

#define BUZZER_QUEUE_SIZE 10

/********************************************************************************
 *                     user-defined data types
 * ****************************************************************************/

// Buzzer state enumeration for the controller state machine
enum BuzzerStates
{
   BUZZER_STATE_IDLE,
   BUZZER_STATE_WAIT_FOR_ON,
   BUZZER_STATE_WAIT_FOR_OFF,
   BUZZER_STATE_TURN_ON,
   BUZZER_STATE_TURN_OFF,
   BUZZER_STATE_STOPP,
   BUZZER_STATE_START
};

// Buzzer mode enumeration to control different buzzer behaviors
enum BuzzerMode
{
   BUZZER_ON,
   BUZZER_OFF,
   BUZZER_BEEPONCE,
   BUZZER_BEEPNTIMES,
   BUZZER_BEEPIFINITE
};

// Structure to define the properties of a buzzer mode
typedef struct
{
   BuzzerMode modus = BUZZER_OFF;       // Mode of the buzzer (ON, OFF, BEEP, etc.)
   unsigned int toneFrequency_Hz = 0;   // Frequency of the buzzer tone in Hertz
   unsigned long halfPeriodTime_ms = 0; // Duration of half a beep cycle in milliseconds
   unsigned long numOfBeeps = 0;        // Number of beeps in the current mode
} BuzzerModeInfo;

// Structure to store the current states of the buzzer controller
typedef struct
{
   BuzzerStates currState = BUZZER_STATE_IDLE; // Current state of the state machine
   bool restartController = false;             // Flag to start/restart the controller
   unsigned int currBeepCounter = 0;           // Counter for the number of beeps
} BuzzerControlStates;

// Structure for the buzzer controller with state and mode information
typedef struct
{
   QueueHandle_t buzzerModeQueue;       // Queue to handle different buzzer modes
   BuzzerModeInfo activeMode;           // Currently active buzzer mode
   BuzzerControlStates controllerState; // Current state of the buzzer controller
} BuzzerController;

// Global instance of the BuzzerController
BuzzerController buzCtrl;

/********************************************************************************
 *                       function prototypes
 * ****************************************************************************/

void __buzzerRunStateController();
void __buzzerLoadNewValues();
bool __buzzerQueueHasNewElement();
void __queueNextMode(BuzzerModeInfo &newModeInfo);
inline void __toneOFF();
inline void __toneON();

// Initializes the buzzer and sets up the PWM channel
void agv_initBuzzer()
{
   ledcSetup(BUZZER_PWM_CHANNEL, 500, RESOLUTION);
   ledcAttachPin(AGV_PIN_BUZZER, BUZZER_PWM_CHANNEL);

   buzCtrl.activeMode.modus = BUZZER_OFF;
   buzCtrl.buzzerModeQueue = xQueueCreate(BUZZER_QUEUE_SIZE, sizeof(BuzzerModeInfo));

   agv_buzzerOff();
}

/********************************************************************************
 *                            public functions
 * ****************************************************************************/

// Turns the buzzer off
void agv_buzzerOff()
{
   BuzzerModeInfo nextMode;

   nextMode.modus = BUZZER_OFF;

   __queueNextMode(nextMode);
}

// Turns the buzzer on with a specific frequency
void agv_buzzerOn(unsigned int toneFrequency_Hz)
{
   BuzzerModeInfo nextMode;

   nextMode.toneFrequency_Hz = MAX(MIN(BUZZER_MAX_FREQUENCY, toneFrequency_Hz), BUZZER_MIN_FREQUENCY);
   nextMode.numOfBeeps = 1;
   nextMode.halfPeriodTime_ms = MAX_TIME_MS;
   nextMode.modus = BUZZER_ON;

   __queueNextMode(nextMode);
}

// Beeps the buzzer once with a specific frequency and duration
void agv_buzzerBeepOnce(unsigned int toneFrequency_Hz, unsigned long duration_ms)
{
   BuzzerModeInfo nextMode;

   nextMode.toneFrequency_Hz = MAX(MIN(BUZZER_MAX_FREQUENCY, toneFrequency_Hz), BUZZER_MIN_FREQUENCY);
   nextMode.numOfBeeps = 1;
   nextMode.halfPeriodTime_ms = duration_ms;
   nextMode.modus = BUZZER_BEEPONCE;

   __queueNextMode(nextMode);
}

// Beeps the buzzer a specified number of times with a specific frequency
void agv_buzzerBeepNTimes(unsigned int toneFrequency_Hz, double beepFrequency, int numOfBeeps)
{
   BuzzerModeInfo nextMode;

   nextMode.toneFrequency_Hz = MAX(MIN(BUZZER_MAX_FREQUENCY, toneFrequency_Hz), BUZZER_MIN_FREQUENCY);
   nextMode.numOfBeeps = numOfBeeps;
   nextMode.halfPeriodTime_ms = 500.0 / MAX(MIN(BUZZER_MAX_BEEP_FREQUENCY, beepFrequency), BUZZER_MIN_BEEP_FREQUENCY);
   nextMode.modus = BUZZER_BEEPNTIMES;

   __queueNextMode(nextMode);
}

// Continuously beeps the buzzer with a specified frequency
void agv_buzzerBeepInfinite(unsigned int toneFrequency, double beepFrequency)
{
   BuzzerModeInfo nextMode;

   nextMode.toneFrequency_Hz = MAX(MIN(BUZZER_MAX_FREQUENCY, toneFrequency), BUZZER_MIN_FREQUENCY);
   nextMode.numOfBeeps = MAX_COUNT_VALUE;
   nextMode.halfPeriodTime_ms = 500.0 / MAX(MIN(BUZZER_MAX_BEEP_FREQUENCY, beepFrequency), BUZZER_MIN_BEEP_FREQUENCY);
   nextMode.modus = BUZZER_BEEPIFINITE;

   __queueNextMode(nextMode);
}

// Task for testing the buzzer controller functionality
void task_buzzerControllerTest(void *pvParameters)
{
   while (1)
   {

        //vTaskDelay(10000 / portTICK_PERIOD_MS);

            vTaskDelay(100);

            agv_buzzerBeepInfinite(800,1);

            //agv_buzzerBeepNTimes(200,0.8,5);

            vTaskDelay(10000 / portTICK_PERIOD_MS) ;

            agv_buzzerOff();

            vTaskDelay(3000 / portTICK_PERIOD_MS) ;

            agv_buzzerOff();

            vTaskDelay(BUZZER_TEST_DELAY_MS / portTICK_PERIOD_MS) ;


            agv_buzzerOn(400);
            vTaskDelay(BUZZER_TEST_DELAY_MS / portTICK_PERIOD_MS) ;

            agv_buzzerOff();
            vTaskDelay(BUZZER_TEST_DELAY_MS / portTICK_PERIOD_MS) ;


            agv_buzzerBeepOnce(2000,5000);
            vTaskDelay(70000 / portTICK_PERIOD_MS) ;

            agv_buzzerOff();
            vTaskDelay(BUZZER_TEST_DELAY_MS / portTICK_PERIOD_MS) ;



            agv_buzzerOn(3000);
            vTaskDelay(1);
            delay(BUZZER_TEST_DELAY_MS);

            agv_buzzerOn(1500);
            vTaskDelay(1);
            delay(BUZZER_TEST_DELAY_MS);

            agv_buzzerOff();
            vTaskDelay(1);
            delay(BUZZER_TEST_DELAY_MS);


            agv_buzzerBeepInfinite(300,1);
            vTaskDelay(1);
            delay(BUZZER_TEST_DELAY_MS);

            agv_buzzerBeepInfinite(1500,6);
            vTaskDelay(1);
            delay(BUZZER_TEST_DELAY_MS);

            vTaskDelay(2);

   }
}

// Main task for managing the buzzer controller state machine
void task_buzzerController(void *pvParameters)
{
   while (1)
   {
      if (__buzzerQueueHasNewElement())
         __buzzerLoadNewValues();

      __buzzerRunStateController();

      vTaskDelay(2);
   }
}

/********************************************************************************
 *                            private functions
 * ****************************************************************************/

void __queueNextMode(BuzzerModeInfo &newModeInfo)
{
   // Versuche, das Objekt zur Queue hinzuzufügen (warte maximal 10 Ticks)
   if (xQueueSendToBack(buzCtrl.buzzerModeQueue, &newModeInfo, 10) != pdPASS)
   {
      // Fehlerbehandlung, falls das Objekt nicht zur Queue hinzugefügt werden konnte
      logger::error("Buzzer", "Konnte das Objekt nicht zur Queue hinzufügen.");
   }

   // Gib die Anzahl der Elemente in der Queue aus
   // UBaseType_t queueSize = uxQueueMessagesWaiting(buzCtrl.buzzerModeQueue);
   // Serial.print("BuzzerQueue: currentElements: ");
   // Serial.println(queueSize);
}

bool __buzzerQueueHasNewElement()
{
   return uxQueueMessagesWaiting(buzCtrl.buzzerModeQueue) > 0;
}

void __buzzerLoadNewValues()
{
   BuzzerModeInfo nextBuzzerMode;

   if (xQueueReceive(buzCtrl.buzzerModeQueue, (void *)&nextBuzzerMode, 10) == pdPASS)
   {
      buzCtrl.controllerState.restartController = false;

      __toneOFF();
      buzCtrl.activeMode.modus = nextBuzzerMode.modus;
      buzCtrl.activeMode.toneFrequency_Hz = nextBuzzerMode.toneFrequency_Hz;
      buzCtrl.activeMode.halfPeriodTime_ms = nextBuzzerMode.halfPeriodTime_ms;
      buzCtrl.activeMode.numOfBeeps = nextBuzzerMode.numOfBeeps;

      buzCtrl.controllerState.currBeepCounter = 0;
      buzCtrl.controllerState.currState = BUZZER_STATE_IDLE;
      buzCtrl.controllerState.restartController = true;
      // Serial.println("Loading next mode info");
   }
   else
   {
      //Serial.println("Error: Buzzer: Konnte kein Objekt aus der Queue entnehmen.");
      return;
   }
}

void __buzzerRunStateController()
{
   if (buzCtrl.controllerState.currState == BUZZER_STATE_IDLE)
   {

      if (buzCtrl.controllerState.restartController)
      {
         // Serial.println("restartController ....");

         buzCtrl.controllerState.restartController = false;

         buzCtrl.controllerState.currState = BUZZER_STATE_START;
      }
      else
         buzCtrl.controllerState.currState = BUZZER_STATE_IDLE;
   }
   if (buzCtrl.controllerState.currState == BUZZER_STATE_START)
   {

      if (buzCtrl.activeMode.modus == BUZZER_OFF)
      {
         // Serial.println("BUZZER_STATE_START: __toneOFF  ");

         __toneOFF();
         buzCtrl.controllerState.currState = BUZZER_STATE_IDLE;
      }
      else
      {
         // Serial.println("BUZZER_STATE_START: __toneON  ");
         __toneON();
         buzCtrl.controllerState.currBeepCounter++;
         myBuzzerTimer.start();

         buzCtrl.controllerState.currState = BUZZER_STATE_WAIT_FOR_OFF;
      }
   }
   else if (buzCtrl.controllerState.currState == BUZZER_STATE_STOPP)
   {
      // Serial.println("BUZZER_STATE_STOPP: __toneOFF  ");

      __toneOFF();
      buzCtrl.controllerState.currState = BUZZER_STATE_IDLE;
   }
   else if (buzCtrl.controllerState.currState == BUZZER_STATE_WAIT_FOR_ON)
   {
      if (myBuzzerTimer.isExpired(buzCtrl.activeMode.halfPeriodTime_ms))
      {
         // Serial.println("BUZZER_STATE_WAIT_FOR_ON: SOFTTIMER_EXPIRED  ");

         buzCtrl.controllerState.currState = BUZZER_STATE_TURN_ON;
      }
   }
   else if (buzCtrl.controllerState.currState == BUZZER_STATE_WAIT_FOR_OFF)
   {
      if (myBuzzerTimer.isExpired(buzCtrl.activeMode.halfPeriodTime_ms))
      {
         // Serial.println("BUZZER_STATE_WAIT_FOR_OFF: SOFTTIMER_EXPIRED  ");

         buzCtrl.controllerState.currState = BUZZER_STATE_TURN_OFF;
      }
   }
   else if (buzCtrl.controllerState.currState == BUZZER_STATE_TURN_ON)
   {
      // Serial.println("BUZZER_STATE_TURN_ON: __toneON  ");

      __toneON();
      myBuzzerTimer.start();
      buzCtrl.controllerState.currBeepCounter++;
      buzCtrl.controllerState.currState = BUZZER_STATE_WAIT_FOR_OFF;
   }
   else if (buzCtrl.controllerState.currState == BUZZER_STATE_TURN_OFF)
   {

      if (buzCtrl.controllerState.currBeepCounter < buzCtrl.activeMode.numOfBeeps)
      {
         // Serial.println("BUZZER_STATE_TURN_OFF: __toneOFF  ");

         __toneOFF();
         myBuzzerTimer.start();
         buzCtrl.controllerState.currState = BUZZER_STATE_WAIT_FOR_ON;
      }
      else
      {
         buzCtrl.controllerState.currState = BUZZER_STATE_STOPP;
         // Serial.println("BUZZER_STATE_TURN_OFF: goto BUZZER_STATE_STOPP  ");
      }
   }
}

inline void __toneOFF()
{
   ledcWriteTone(BUZZER_PWM_CHANNEL, 0);
}

inline void __toneON()
{
   ledcWriteTone(BUZZER_PWM_CHANNEL, buzCtrl.activeMode.toneFrequency_Hz);
}
