#include "agv_lineFollower.h"
#include "agv_nvs.h"
#include "agv_config.h"

#include <Wire.h>
#include <Arduino.h>

void __readRawSensorValues();
void __convertRaw2Data();
void __printData();
void __printRaw();
void __delayTask();
void __initNVS();


agv_line_follower_t agv_lineFollowerControl = {
    .addr = LINE_FOLLOWER_I2C_ADDR,
    .lengthData = LINE_FOLLOWER_LENGTH_DATA,
    .lengthRaw = LINE_FOLLOWER_LENGTH_RAW,
    .enabled = LINE_FOLLOWER_ENABLED_DEFAULT,
    .sampleDeltaTime_ms = LINE_FOLLOWER_SAMPLE_DELTA_T_DEFAULT,
    .timestamp_ms = 0,
    .data = {0},
    .raw = {0}
};

void agv_init_lineFollower()
{
  logger::info(__FILE__, "Init ...");
  __initNVS();
}

int agv_lineFollower_enable(bool enable)
{
  logger::info(__FILE__, "Enable: '" + String(enable) + "'");
  agv_lineFollowerControl.enabled = enable;
  agv_nvs.setBool(AGV_NVS_KEY_LINE_FOLLOWER_ENABLED, enable);
  return AGV_OK;
}

bool agv_lineFollower_isEnabled()
{
  return agv_lineFollowerControl.enabled;
}

int agv_lineFollower_setSampleDeltaTime(uint32_t sampleDeltaTime_ms)
{
  logger::info(__FILE__, "Sample Delta Time: '" + String(sampleDeltaTime_ms) + "'");
  agv_lineFollowerControl.sampleDeltaTime_ms = sampleDeltaTime_ms;
  agv_nvs.setInt(AGV_NVS_KEY_LINE_FOLLOWER_SAMPLE_DELTA_T, sampleDeltaTime_ms);
  return AGV_OK;
}

void agv_task_lineFollower(void *parameter)
{
  while (true)
  {
    if (agv_lineFollower_isEnabled())
    {
      __readRawSensorValues();
      __convertRaw2Data();
      __printData();
    }
    __delayTask();
  }
}

void __readRawSensorValues()
{
  Wire.beginTransmission(agv_lineFollowerControl.addr);
  uint8_t ret = Wire.endTransmission(true);
  if (ret != 0)
  {
    logger::debug(__FILE__, "Transmission failed with code="+ret);
    return;
  }

  delayMicroseconds(500);

  uint8_t length = Wire.requestFrom(
      agv_lineFollowerControl.addr,
      agv_lineFollowerControl.lengthRaw);
  if (length != agv_lineFollowerControl.lengthRaw)
  {
    logger::warning(__FILE__,
      "Request failed. Invalid length of data (" + String(length) + ")");
    return;
  }

  agv_lineFollowerControl.timestamp_ms = millis();
  for (size_t i = 0; i < agv_lineFollowerControl.lengthRaw; i++)
  {
    agv_lineFollowerControl.raw[i] = Wire.read();
  }
}

void __convertRaw2Data()
{
  for (size_t i = 0; i < agv_lineFollowerControl.lengthData; i++)
  {
    uint16_t high_byte = (uint16_t)agv_lineFollowerControl.raw[i*2] << 8;
    uint16_t low_byte = (uint16_t)agv_lineFollowerControl.raw[2*i + 1];
    agv_lineFollowerControl.data[i] = high_byte | low_byte;
  }
}

void __printData()
{
  String msg = "Data: ";
  for (size_t i = 0; i < agv_lineFollowerControl.lengthData; i++)
  {
    msg += "\t" + String(agv_lineFollowerControl.data[i]);
  }
  logger::debug(__FILE__, msg);
}

void __printRaw()
{
  String msg = "Raw: ";
  for (size_t i = 0; i < agv_lineFollowerControl.lengthRaw; i++)
  {
    msg += "\t" + String(agv_lineFollowerControl.raw[i]);
  }
  logger::debug(__FILE__, msg);
}

void __delayTask()
{
  vTaskDelay(agv_lineFollowerControl.sampleDeltaTime_ms / portTICK_PERIOD_MS);
}

void __initNVS()
{
  agv_nvs.initialSetBool(
    AGV_NVS_KEY_LINE_FOLLOWER_ENABLED,
    LINE_FOLLOWER_ENABLED_DEFAULT);

  agv_nvs.initialSetInt(
    AGV_NVS_KEY_LINE_FOLLOWER_SAMPLE_DELTA_T,
    LINE_FOLLOWER_SAMPLE_DELTA_T_DEFAULT);
}

uint32_t agv_lineFollower_getSampleDeltaTime()
{
  return agv_lineFollowerControl.sampleDeltaTime_ms;
}

uint16_t agv_lineFollower_getI2CAddress()
{
  return agv_lineFollowerControl.addr;
}