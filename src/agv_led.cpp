

#include "Arduino.h"
#include "agv_led.h"
#include "freertos/task.h"
#include "utils/agv_utils.h"

#include "utils/softtimer.h"
#include "utils/agv_logging.h"

#define LED_TEST_DELAY_BLINKDELAY 1000

#define LED_QUEUE_SIZE 10

const unsigned long MAX_TIME_MS = 0xFFFFFFFF;     // größte unsigned long zahl im 4Byte Rahmen
const unsigned long MAX_COUNT_VALUE = 0xFFFFFFFF; // größte unsigned long zahl im 4Byte Rahmen

// 2D array for LED colors: [7 rows (colors)][3 columns (R, G, B)]
const int agv_ledColors[7][3] = {
    {1, 1, 1}, // White (R=1, G=1, B=1)
    {1, 0, 0}, // Red (R=1, G=0, B=0)
    {0, 1, 0}, // Green (R=0, G=1, B=0)
    {0, 0, 1}, // Blue (R=0, G=0, B=1)
    {0, 1, 1}, // Cyan (R=0, G=1, B=1)
    {1, 0, 1}, // Magenta (R=1, G=0, B=1)
    {1, 1, 0}  // Yellow (R=1, G=1, B=0)
};

SoftTimer myTimer; // Erstelle einen SoftTimer

enum LEDStates
{
  LED_STATE_IDLE,
  LED_STATE_WAIT_FOR_ON,
  LED_STATE_WAIT_FOR_OFF,
  LED_STATE_TURN_ON,
  LED_STATE_TURN_OFF,
  LED_STATE_STOPP,
  LED_STATE_START
};

enum LEDMode
{
  LED_TURNON,
  LED_TURNOFF,
  LED_FLASHONCE,
  LED_BLINKNTIMES,
  LED_BLINKCONTINUOUSLY
};

typedef struct
{
  LEDMode modus = LED_TURNOFF;
  LedColor color = LED_COLOR_WHITE;
  unsigned long halfPeriodTime_ms = 0;
  unsigned long numOfFlashes = 0;
} LEDModeInfo;

typedef struct
{
  LEDStates currState = LED_STATE_IDLE;
  bool restartController = false;
  unsigned int currFlashCounter = 0;
} LEDControlStates;

typedef struct
{
  QueueHandle_t ledModeQueue;       // Queue to handle different buzzer modes
  LEDModeInfo activeMode;           // Currently active buzzer mode
  LEDControlStates controllerState; // Current state of the buzzer controller
} LEDController;

LEDController ledCtrl;

void __runStateController();
void __loadNewValues();
bool __queueHasNewElement();
void __queueNextMode(LEDModeInfo &newModeInfo);

void __setON();
void __setOFF();

/*********************************************************************
 *    Public functions
 *********************************************************************/

void agv_init_LedController()
{
  pinMode(AGV_PIN_LED_R, OUTPUT);
  pinMode(AGV_PIN_LED_G, OUTPUT);
  pinMode(AGV_PIN_LED_B, OUTPUT);

  digitalWrite(AGV_PIN_LED_R, 0);
  digitalWrite(AGV_PIN_LED_G, 0);
  digitalWrite(AGV_PIN_LED_B, 0);

  ledCtrl.activeMode.modus = LED_TURNOFF;
  ledCtrl.ledModeQueue = xQueueCreate(LED_QUEUE_SIZE, sizeof(LEDModeInfo));

  agv_ledOff();
}

void task_ledControllerTest(void *pvParameters)
{
  while (1)
  {
    agv_ledOff();
    vTaskDelay(LED_TEST_DELAY_BLINKDELAY / portTICK_PERIOD_MS) ;

    for(int  idx = 0; idx<=6; idx++)
    {
       agv_ledOn((LedColor) idx);
       vTaskDelay(LED_TEST_DELAY_BLINKDELAY / portTICK_PERIOD_MS) ;
    }
  }
}

void task_ledController(void *pvParameters)
{
  while (1)
  {
    if (__queueHasNewElement())
      __loadNewValues();

    __runStateController();

    vTaskDelay(2);
  }
}

void agv_ledOn(LedColor color)
{
  LEDModeInfo nextMode;

  nextMode.color = color;
  nextMode.numOfFlashes = 1;
  nextMode.halfPeriodTime_ms = MAX_TIME_MS;
  nextMode.modus = LED_TURNON;

  __queueNextMode(nextMode);
}

void agv_ledOff()
{
  LEDModeInfo nextMode;

  nextMode.modus = LED_TURNOFF;

  __queueNextMode(nextMode);
}

void agv_ledFlashInfinite(LedColor color, float blinkFreq_Hz)
{
  LEDModeInfo nextMode;

  nextMode.color = color;
  nextMode.numOfFlashes = MAX_COUNT_VALUE;
  nextMode.halfPeriodTime_ms = 500.0 / MAX(MIN(LED_MAX_FREQUENCY, blinkFreq_Hz), LED_MIN_FREQUENCY);
  nextMode.modus = LED_BLINKCONTINUOUSLY;

  __queueNextMode(nextMode);
}

void agv_ledFlashOnce(LedColor color, unsigned long duration_ms)
{
  LEDModeInfo nextMode;

  nextMode.color = color;
  nextMode.numOfFlashes = 1;
  nextMode.halfPeriodTime_ms = duration_ms;
  nextMode.modus = LED_FLASHONCE;

  __queueNextMode(nextMode);
}

void agv_ledFlashNTimes(LedColor color, float blinkFreq_Hz, int nTimes)
{
  LEDModeInfo nextMode;

  nextMode.color = color;
  nextMode.numOfFlashes = nTimes;
  nextMode.halfPeriodTime_ms = 500.0 / MAX(MIN(LED_MAX_FREQUENCY, blinkFreq_Hz), LED_MIN_FREQUENCY);
  nextMode.modus = LED_BLINKNTIMES;

  __queueNextMode(nextMode);
}

/*********************************************************************
 *    Private helper functions
 *********************************************************************/

void __queueNextMode(LEDModeInfo &newModeInfo)
{
  // Versuche, das Objekt zur Queue hinzuzufügen (warte maximal 10 Ticks)
  if (xQueueSendToBack(ledCtrl.ledModeQueue, &newModeInfo, 10) != pdPASS)
  {
    // Fehlerbehandlung, falls das Objekt nicht zur Queue hinzugefügt werden konnte
    logger::error("LED", "Konnte das Objekt nicht zur Queue hinzufügen.");
  }

  // Gib die Anzahl der Elemente in der Queue aus
  // UBaseType_t queueSize = uxQueueMessagesWaiting(buzCtrl.buzzerModeQueue);
  // Serial.print("BuzzerQueue: currentElements: ");
  // Serial.println(queueSize);
}

bool __queueHasNewElement()
{
  return uxQueueMessagesWaiting(ledCtrl.ledModeQueue) > 0;
}

void __runStateController()
{
  if (ledCtrl.controllerState.currState == LED_STATE_IDLE)
  {

    if (ledCtrl.controllerState.restartController)
    {
      ledCtrl.controllerState.restartController = false;
      ledCtrl.controllerState.currState = LED_STATE_START;
    }
    else
      ledCtrl.controllerState.currState = LED_STATE_IDLE;
  }
  if (ledCtrl.controllerState.currState == LED_STATE_START)
  {

    if (ledCtrl.activeMode.modus == LED_TURNOFF)
    {
      __setOFF();
      ledCtrl.controllerState.currState = LED_STATE_IDLE;
    }
    else
    {
      __setON();
      ledCtrl.controllerState.currFlashCounter++;
      myTimer.start();
      ledCtrl.controllerState.currState = LED_STATE_WAIT_FOR_OFF;
    }
  }
  else if (ledCtrl.controllerState.currState == LED_STATE_STOPP)
  {
    __setOFF();
    ledCtrl.controllerState.currState = LED_STATE_IDLE;
  }
  else if (ledCtrl.controllerState.currState == LED_STATE_WAIT_FOR_ON)
  {
    if (myTimer.isExpired(ledCtrl.activeMode.halfPeriodTime_ms))
    {
      ledCtrl.controllerState.currState = LED_STATE_TURN_ON;
    }
  }
  else if (ledCtrl.controllerState.currState == LED_STATE_WAIT_FOR_OFF)
  {
    if (myTimer.isExpired(ledCtrl.activeMode.halfPeriodTime_ms))
    {
      ledCtrl.controllerState.currState = LED_STATE_TURN_OFF;
    }
  }
  else if (ledCtrl.controllerState.currState == LED_STATE_TURN_ON)
  {
    __setON();
    myTimer.start();
    ledCtrl.controllerState.currFlashCounter++;
    ledCtrl.controllerState.currState = LED_STATE_WAIT_FOR_OFF;
  }
  else if (ledCtrl.controllerState.currState == LED_STATE_TURN_OFF)
  {
    if (ledCtrl.controllerState.currFlashCounter < ledCtrl.activeMode.numOfFlashes)
    {
      __setOFF();
      myTimer.start();
      ledCtrl.controllerState.currState = LED_STATE_WAIT_FOR_ON;
    }
    else
    {
      ledCtrl.controllerState.currState = LED_STATE_STOPP;
    }
  }
}

void __loadNewValues()
{
  LEDModeInfo nextLedMode;

  if (xQueueReceive(ledCtrl.ledModeQueue, (void *)&nextLedMode, 10) == pdPASS)
  {
    ledCtrl.controllerState.restartController = false;

    __setOFF();
    ledCtrl.activeMode.color = nextLedMode.color;

    ledCtrl.activeMode.modus = nextLedMode.modus;
    ledCtrl.activeMode.halfPeriodTime_ms = nextLedMode.halfPeriodTime_ms;
    ledCtrl.activeMode.numOfFlashes = nextLedMode.numOfFlashes;

    ledCtrl.controllerState.currFlashCounter = 0;
    ledCtrl.controllerState.currState = LED_STATE_IDLE;
    ledCtrl.controllerState.restartController = true;
  }
  else
  {
    logger::error("LED", "Error: Konnte kein Objekt aus der Queue entnehmen.");
    return;
  }
}

void __setON()
{
  // Access the RGB values from the agv_ledColors array based on the current LED color
  int redValue = agv_ledColors[ledCtrl.activeMode.color][0];
  int greenValue = agv_ledColors[ledCtrl.activeMode.color][1];
  int blueValue = agv_ledColors[ledCtrl.activeMode.color][2];

  // Set the pins for the red, green, and blue LEDs based on the color values
  digitalWrite(AGV_PIN_LED_R, redValue);
  digitalWrite(AGV_PIN_LED_G, greenValue);
  digitalWrite(AGV_PIN_LED_B, blueValue);
}

void __setOFF()
{
  digitalWrite(AGV_PIN_LED_R, 0);
  digitalWrite(AGV_PIN_LED_G, 0);
  digitalWrite(AGV_PIN_LED_B, 0);
}
