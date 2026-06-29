
#ifndef __AGV_PWM_H
   #define __AGV_PWM_H

const bool SERVOS_DEFAULT_ENABLED = true;
const int  SERVO_DEFAULT_NUM_OF_ACTIVE_CHANNELS = 2;
const int  SERVO_MIN_CHANNELS = 1;
const int  SERVO_MAX_CHANNELS = 16;


const int  SERVO_MIN_LIMIT = 0;
const int  SERVO_MAX_LIMIT = 180;
const int  SERVO_MIN_FULL_SWEEP_TIME_MS = 10;
const int  SERVO_MAX_FULL_SWEEP_TIME_MS = 10000;

const int  SERVO_DEFAULT_MIN = 0;
const int  SERVO_DEFAULT_MAX = 180;
const int  SERVO_DEFAULT_START_POS = 90;
const int  SERVO_DEFAULT_FULL_SWEEP_TIME = 200;

void agv_initPWM();

void agv_pwmSetPosition(int ch, int newPosition);

int agv_pwmSetStartPosition(int ch, int newPosition);
int agv_pwmGetStartPosition(int ch);

int agv_pwmGetCurrentPosition(int ch);

void agv_pwmEnable(int enable);
int agv_pwmIsEnabled();

int agv_pwmGetActiveServos();
int agv_pwmSetActiveServos(int numServos);

int agv_pwmSetFullSweepTime(int ch, int newFullSweepTime_ms);
int agv_pwmGetFullSweepTime(int ch);

void agv_pwmSetLimits(int ch, int newMin, int newMax);

int agv_pwmSetMinLimit(int ch, int newMin);
int agv_pwmGetMinLimit(int ch);

int agv_pwmSetMaxLimit(int ch, int newMax);
int agv_pwmGetMaxLimit(int ch);


void task_pwmController(void *pvParameters);
void task_pwmControllerTest(void *pvParameters);


#endif