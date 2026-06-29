#ifndef __AGV_GLOBALS_H
	#define __AGV_GLOBALS_H

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

extern SemaphoreHandle_t i2c_semaphore;

void init_i2c_semaphore(void);

#endif