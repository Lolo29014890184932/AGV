
#ifndef __AGV_ESP32_H
	#define __AGV_ESP32_H

#include <Arduino.h>
#include "esp_system.h"
#include "esp_spi_flash.h"
#include "esp_partition.h"



int agv_esp32_freeRamMemory() ;

void agv_esp32_print_task_info();
void agv_esp32_print_system_info();

#endif