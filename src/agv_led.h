#ifndef __AGV_LED_H
	#define __AGV_LED_H


#include "agv_config.h"

enum LedColor {LED_COLOR_WHITE = 0,
               LED_COLOR_RED = 1,
               LED_COLOR_GREEN = 2,
               LED_COLOR_BLUE = 3,
               LED_COLOR_CYAN = 4,
               LED_COLOR_MAGENTA = 5,
               LED_COLOR_YELLOW = 6
               }; 

const float LED_MIN_FREQUENCY = 0.1;
const float LED_MAX_FREQUENCY = 10.0;


void agv_init_LedController();


void agv_ledOn(LedColor color);

void agv_ledOff();

void agv_ledFlashOnce(LedColor color, unsigned long duration_ms);

void agv_ledFlashInfinite(LedColor color, float blinkFreq_Hz);

void agv_ledFlashNTimes(LedColor color, float blinkFreq_Hz, int nTimes);



/* Tasks */
void task_ledController(void *pvParameters);

void task_ledControllerTest(void *pvParameters);

#endif