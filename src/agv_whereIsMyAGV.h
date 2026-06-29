#ifndef __AGV_WHEREISMYAGV_H
	#define  __AGV_WHEREISMYAGV_H

#include <Arduino.h>
#include "agv_config.h"

#define UPDATE_RATE_MS 50000



void agv_init_whereIsMyAGV();


void agv_whereIsMyAGV_enable();
void agv_whereIsMyAGV_disable();
bool agv_whereIsMyAGV_isEnabled();

String agv_whereIsMyAGV_getSecret();
String agv_whereIsMyAGV_getGroup();
void agv_whereIsMyAGV_updateSecret(String secret);
void agv_whereIsMyAGV_updateGroup(String group);



void task_whereIsMyAGVNotifier(void *pvParameters);


#endif


