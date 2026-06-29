
#include "agv_globals.h"



SemaphoreHandle_t i2c_semaphore = NULL;

 void init_i2c_semaphore(void)
{
	if (i2c_semaphore == NULL) {
		i2c_semaphore = xSemaphoreCreateBinary();
		if (i2c_semaphore != NULL) {
			xSemaphoreGive(i2c_semaphore); // start in available state
		}
	}
}