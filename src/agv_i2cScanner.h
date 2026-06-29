
#ifndef __AGV_I2CSCANNER_H
	#define __AGV_I2CSCANNER_H

#include <Arduino.h>

#define I2C_ADDRESSBUFFERSIZE 4


typedef struct 
  {
     int i2cAddressList[I2C_ADDRESSBUFFERSIZE];
     int devicesFound = 0;
  } 
  agv_i2cInfo_t;

extern agv_i2cInfo_t i2cInfo;

bool agv_i2c_isExistingAddress(uint8_t i2c_address);
void agv_i2c_scanForDevices();
void agv_i2c_printDevices();

#endif