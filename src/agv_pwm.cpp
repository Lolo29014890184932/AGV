

#include "Arduino.h"
#include "agv_pwm.h"
#include <ESP32Servo.h>
#include "agv_config.h"
#include "agv_globals.h"
#include "agv_pwm.h"
#include "utils/agv_utils.h"
#include "utils/agv_logging.h"
#include <cmath> // Für die Funktion ceil()
#include "agv_nvs.h"

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// called this way, it uses the default address 0x40
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// Konstanten für den Servo-Betrieb

const float PWM_TASK_LOOP_DELAY_MS = 50.0;
const float PWM_FREQU_HZ = 50.0;

const float PWM_PULSE_STEPS = 4096;

// Settings for SG90 - Servo
const float SERVO_MIN_PULSEWIDTH_US = 550.0;  // Minimum, Servowinkel 0°
const float SERVO_MAX_PULSEWIDTH_US = 2400.0; // Maximum, Servowinkel 180°

const float SERVO_MIN_PULSE = SERVO_MIN_PULSEWIDTH_US * 1e-6 * PWM_FREQU_HZ * PWM_PULSE_STEPS;
const float SERVO_MAX_PULSE = SERVO_MAX_PULSEWIDTH_US * 1e-6 * PWM_FREQU_HZ * PWM_PULSE_STEPS;

typedef struct
{
  int minValue;
  int maxValue;
  int targetPosValue;
  int currentPosValue;
  int stepsPerTime_Tick;
  int fullSweepTime_ms;
} agv_servoChannel_t;

typedef struct
{
  int enabled;
  int activeServos;
  agv_servoChannel_t servos[SERVO_MAX_CHANNELS];
} agv_servoControl_t;

agv_servoControl_t servoControl;

void __setServoAngle(uint8_t channel, float angle);
void __calc_allStepsPerTimeValues();
void __calc_stepsPerTimeValues(int ch);

void __init_pwm_nvs()
{
  // Hier können NVS-Initialisierungen für PWM/Servos vorgenommen werden, falls erforderlich
  // ag
  // schreibe die daten agv_servoChannel_t servos[NUM_SERVO_CHANNELS];
  // mit agv_nvs in den nvs bereich "pwm"

  agv_nvs.initialSetBool("pwm.enabled", SERVOS_DEFAULT_ENABLED);
  agv_nvs.initialSetInt("pwm.actServos", SERVO_DEFAULT_NUM_OF_ACTIVE_CHANNELS);

  // max key length is 15 characters
  for (int idx = 0; idx < SERVO_MAX_CHANNELS; idx++)
  {
    String prefix = "pwm.s" + String(idx) + ".";
    agv_nvs.initialSetInt(prefix + "min", SERVO_DEFAULT_MIN);
    agv_nvs.initialSetInt(prefix + "max", SERVO_DEFAULT_MAX);
    agv_nvs.initialSetInt(prefix + "start", SERVO_DEFAULT_START_POS);
    agv_nvs.initialSetInt(prefix + "fst", SERVO_DEFAULT_FULL_SWEEP_TIME);
  }
}

void __load_nvs_pwmSettings()
{
  // Hier können NVS-Ladefunktionen für PWM/Servos vorgenommen werden, falls erforderlich
  servoControl.enabled = agv_nvs.getBool("pwm.enabled", SERVOS_DEFAULT_ENABLED);
  servoControl.activeServos = agv_nvs.getInt("pwm.actServos", SERVO_DEFAULT_NUM_OF_ACTIVE_CHANNELS);

  for (int idx = 0; idx < SERVO_MAX_CHANNELS; idx++)
  {
    String prefix = "pwm.s" + String(idx) + ".";
    servoControl.servos[idx].minValue = agv_nvs.getInt(prefix + "min", SERVO_DEFAULT_MIN);
    servoControl.servos[idx].maxValue = agv_nvs.getInt(prefix + "max", SERVO_DEFAULT_MAX);
    servoControl.servos[idx].targetPosValue = agv_nvs.getInt(prefix + "start", SERVO_DEFAULT_START_POS);
    servoControl.servos[idx].fullSweepTime_ms = agv_nvs.getInt(prefix + "fst", SERVO_DEFAULT_FULL_SWEEP_TIME);
    servoControl.servos[idx].currentPosValue = servoControl.servos[idx].targetPosValue + 1; // erwungen, damit der Servo sich beim Start bewegt
  }
  __calc_allStepsPerTimeValues();
}

void __calc_allStepsPerTimeValues()
{
  for (int ch = 0; ch < servoControl.activeServos; ch++)
  {
    __calc_stepsPerTimeValues(ch);
  }
}

void __calc_stepsPerTimeValues(int ch)
{
  float angleRange = servoControl.servos[ch].maxValue - servoControl.servos[ch].minValue;
  servoControl.servos[ch].stepsPerTime_Tick = ceil(angleRange * PWM_TASK_LOOP_DELAY_MS / servoControl.servos[ch].fullSweepTime_ms);
}

void agv_initPWM()
{

  // agv_nvs.clearAllKeysWithPrefix("pwm.");

  __init_pwm_nvs();

  __load_nvs_pwmSettings();

  // indiv settings for channel 0
  agv_pwmSetMinLimit(0, 60);
  agv_pwmSetMaxLimit(0, 180);
  agv_pwmSetFullSweepTime(0, 10);
  agv_pwmSetStartPosition(0, 80);

  // indiv settings for channel 1
  agv_pwmSetMinLimit(1, 00);
  agv_pwmSetMaxLimit(1, 180);
  agv_pwmSetFullSweepTime(1, 3000);
  agv_pwmSetStartPosition(1, 180);

  pwm.begin();
  pwm.setPWMFreq(PWM_FREQU_HZ);
}

void agv_pwmSetPosition(int ch, int newPosition)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return;

  servoControl.servos[ch].targetPosValue = MIN(MAX(newPosition, servoControl.servos[ch].minValue), servoControl.servos[ch].maxValue);
}

void agv_pwmSetLimits(int ch, int newMin, int newMax)
{
  // check min max values
  if (ch < 0 || ch >= servoControl.activeServos)
    return;
  if (newMin < SERVO_MIN_LIMIT || newMin >= newMax || newMax > SERVO_MAX_LIMIT)
    return;

  // set new min/max
  agv_pwmSetMinLimit(ch, newMin);
  agv_pwmSetMaxLimit(ch, newMax);

  // adjust start position to be in new min/max range
  int startPos = agv_pwmGetStartPosition(ch);
  int correctedStartPos = MIN(MAX(startPos, newMin), newMax);
  agv_pwmSetStartPosition(ch, correctedStartPos);
}


int agv_pwmSetStartPosition(int ch, int newPosition)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  // fehler wenn newPosition ausserhalb der min/max liegt
  if (newPosition < servoControl.servos[ch].minValue || newPosition > servoControl.servos[ch].maxValue)
    return AGV_ERROR;

  agv_nvs.setInt("pwm.s" + String(ch) + ".start", newPosition);

  return AGV_OK;
}

int agv_pwmSetFullSweepTime(int ch, int newFullSweepTime_ms)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  // pos and smaller then SERVO_MAX_FULL_SWEEP_TIME_MS
  if (newFullSweepTime_ms <= SERVO_MIN_FULL_SWEEP_TIME_MS || newFullSweepTime_ms > SERVO_MAX_FULL_SWEEP_TIME_MS)
    return AGV_ERROR;

  servoControl.servos[ch].fullSweepTime_ms = newFullSweepTime_ms;
  __calc_stepsPerTimeValues(ch);

  agv_nvs.setInt("pwm.s" + String(ch) + ".fst", newFullSweepTime_ms);

  return AGV_OK;
}

int agv_pwmSetMinLimit(int ch, int newMin)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  // muss zwischen SERVO_MIN_LIMIT und maxValue liegen, return AGV_ERROR otherwise

  if (newMin < SERVO_MIN_LIMIT || newMin > servoControl.servos[ch].maxValue)
    return AGV_ERROR;

  servoControl.servos[ch].minValue = newMin;

  // Sicherstellen, dass die Zielposition innerhalb der neuen Grenzen liegt
  servoControl.servos[ch].targetPosValue = MIN(MAX(servoControl.servos[ch].targetPosValue, newMin), servoControl.servos[ch].maxValue);

  agv_nvs.setInt("pwm.s" + String(ch) + ".min", newMin);

  return AGV_OK;
}

int agv_pwmSetMaxLimit(int ch, int newMax)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  // muss zwischen SERVO_MIN_LIMIT und maxValue liegen, return AGV_ERROR otherwise

  if (newMax < servoControl.servos[ch].minValue || newMax > SERVO_MAX_LIMIT)
    return AGV_ERROR;

  servoControl.servos[ch].maxValue = newMax;

  // Sicherstellen, dass die Zielposition innerhalb der neuen Grenzen liegt
  servoControl.servos[ch].targetPosValue = MIN(MAX(servoControl.servos[ch].targetPosValue, servoControl.servos[ch].minValue), newMax);

  agv_nvs.setInt("pwm.s" + String(ch) + ".max", newMax);
  return AGV_OK;
}

int agv_pwmSetActiveServos(int numServos)
{
  if (numServos < SERVO_MIN_CHANNELS || numServos > SERVO_MAX_CHANNELS)
    return AGV_ERROR;

  servoControl.activeServos = MIN(MAX(numServos, SERVO_MIN_CHANNELS), SERVO_MAX_CHANNELS);

  // save to nvs
  agv_nvs.setInt("pwm.actServos", servoControl.activeServos);
  return AGV_OK;
}

int agv_pwmSetEnabled(bool enabled)
{
  servoControl.enabled = enabled;

  // save to nvs
  agv_nvs.setBool("pwm.enabled", servoControl.enabled);
  return AGV_OK;
}

void agv_pwmEnable(int enable)
{
  servoControl.enabled = enable;

  // save to nvs
  agv_nvs.setBool("pwm.enabled", servoControl.enabled);
}

int agv_pwmIsEnabled()
{
  return servoControl.enabled;
}

int agv_pwmGetActiveServos()
{
  return servoControl.activeServos;
}

int agv_pwmGetStartPosition(int ch)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  return agv_nvs.getInt("pwm.s" + String(ch) + ".start", SERVO_DEFAULT_START_POS);
}

int agv_pwmGetCurrentPosition(int ch)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  return servoControl.servos[ch].currentPosValue;
}

int agv_pwmGetMinLimit(int ch)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  return servoControl.servos[ch].minValue;
}

int agv_pwmGetMaxLimit(int ch)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  return servoControl.servos[ch].maxValue;
}

int agv_pwmGetFullSweepTime(int ch)
{
  if (ch < 0 || ch >= servoControl.activeServos)
    return AGV_ERROR;

  return servoControl.servos[ch].fullSweepTime_ms;
}

void __disableAllServos()
{
  for (int ch = 0; ch < servoControl.activeServos; ch++)
  {
    pwm.setPWM(ch, 0, 0); // Disable servo by setting pulse to 0
  }
}

void task_pwmController(void *pvParameters)
{
  while (1)
  {
    if (!servoControl.enabled)
    {

        xSemaphoreTake( i2c_semaphore  , portMAX_DELAY );
      __disableAllServos();
        xSemaphoreGive( i2c_semaphore);

      vTaskDelay(PWM_TASK_LOOP_DELAY_MS / portTICK_PERIOD_MS);
      continue;
    }

    for (int idx = 0; idx < servoControl.activeServos; idx++)
    {
      // logger::debug("PWM", "*");

      if (servoControl.servos[idx].targetPosValue != servoControl.servos[idx].currentPosValue)
      {
        if (servoControl.servos[idx].targetPosValue > servoControl.servos[idx].currentPosValue)
          servoControl.servos[idx].currentPosValue = MIN(servoControl.servos[idx].currentPosValue + servoControl.servos[idx].stepsPerTime_Tick, servoControl.servos[idx].targetPosValue);
        else
          servoControl.servos[idx].currentPosValue = MAX(servoControl.servos[idx].currentPosValue - servoControl.servos[idx].stepsPerTime_Tick, servoControl.servos[idx].targetPosValue);
        // logger::debug("PWM", "X");


        xSemaphoreTake( i2c_semaphore  , portMAX_DELAY );
        __setServoAngle(idx, servoControl.servos[idx].currentPosValue); // Bewegt Servo an Kanal 1
        xSemaphoreGive( i2c_semaphore);

      }
    }
    vTaskDelay(PWM_TASK_LOOP_DELAY_MS / portTICK_PERIOD_MS);
  }
}

void task_pwmControllerTest(void *pvParameters)
{
  while (1)
  {
    vTaskDelay(5000 / portTICK_PERIOD_MS);

    agv_pwmSetPosition(0, 80);
    agv_pwmSetPosition(1, 180);

    vTaskDelay(5000 / portTICK_PERIOD_MS);
    agv_pwmSetPosition(0, 180);
    agv_pwmSetPosition(1, 0);
  }
}

// Funktion, um den Servowinkel zu setzen
void __setServoAngle(uint8_t channel, float angle)
{
  if (angle < 0)
    angle = 0;
  if (angle > 180)
    angle = 180;
  int pulse = map(angle, 0, 180, SERVO_MIN_PULSE, SERVO_MAX_PULSE);
  pwm.setPWM(channel, 0, pulse);
}
