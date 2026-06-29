#ifndef __AGV_LINE_FOLLOWER_H
#define __AGV_LINE_FOLLOWER_H

#include <stdint.h>
#include <WString.h>
#include "utils/agv_logging.h"

const uint16_t  LINE_FOLLOWER_I2C_ADDR = 17;
const uint8_t   LINE_FOLLOWER_LENGTH_DATA = 5;
const uint8_t   LINE_FOLLOWER_LENGTH_RAW = 10;

const uint32_t  LINE_FOLLOWER_SAMPLE_DELTA_T_DEFAULT = 200; // milliseconds
const bool      LINE_FOLLOWER_ENABLED_DEFAULT = false;

const String AGV_NVS_KEY_LINE_FOLLOWER_ENABLED = "lf.enabled";
const String AGV_NVS_KEY_LINE_FOLLOWER_SAMPLE_DELTA_T = "lf.sample_dt";


typedef struct
{
  const uint16_t addr;
  const uint8_t lengthData;
  const uint8_t lengthRaw;

  bool enabled;
  uint32_t sampleDeltaTime_ms;
  unsigned long timestamp_ms;
  uint16_t data[LINE_FOLLOWER_LENGTH_DATA];
  uint8_t raw[LINE_FOLLOWER_LENGTH_RAW];

} agv_line_follower_t;

// declaration of global instance
extern agv_line_follower_t agv_lineFollowerControl;

void agv_init_lineFollower();
void agv_task_lineFollower(void *parameter);

bool agv_lineFollower_isEnabled();
int agv_lineFollower_enable(bool enable);

int agv_lineFollower_setSampleDeltaTime(uint32_t sampleDeltaTime_ms);
uint32_t agv_lineFollower_getSampleDeltaTime();

uint16_t agv_lineFollower_getI2CAddress();


#endif // __AGV_LINE_FOLLOWER_H
