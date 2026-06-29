#ifndef __ROTARY_H
#define __ROTARY_H

#include <Arduino.h>

extern QueueHandle_t agv_rotaryEventQueue;

#define ROT_FWD 0
#define ROT_BWD 1
//#define ROT_PRESSED 2
#define ROT_RELEASED 3

typedef struct
{
   int prevStateSW;
} RotaryStatus;

typedef struct
{
   int eventType;
   //unsigned long pressedReleasedDelay_ms;
} RotaryEvent;

void agv_initRotaryController();
void task_rotaryController(void *pvParameters);

#endif
