#ifndef __AGV_INFOPAGE_H
	#define __AGV_INFOPAGE_H



void task_infoPageController(void *pvParameters);

  
int  agv_info_setName( char* agvName);
int  agv_info_setIPAddress(int idx, char* ipAddress);

#endif