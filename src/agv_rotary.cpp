#include <Arduino.h>
#include <agv_rotary.h>
#include <agv_buzzer.h>
#include "utils/agv_utils.h"
#include "agv_config.h"
#include "agv_lcdPageMng.h"

#define ROTARYEVENTQUEUE_SIZE 10

#define ROTARAYCONTROL_TASK_LOOP_DELAY 100

#define QUEUEOVF_BEEPFREQU 1000
#define QUEUEOVF_BEEPDURATION 100

#define SOFT_ROT_DEBOUNCE_DELAY_MS 100
#define SOFT_SW_DEBOUNCE_DELAY_MS 1000

QueueHandle_t agv_rotaryEventQueue;

RotaryStatus rotaryStatus;

void __ISR_RotaryRW1();
void __ISR_RotarySW();

void agv_initRotaryController()
{

  agv_rotaryEventQueue = xQueueCreate(ROTARYEVENTQUEUE_SIZE, sizeof(RotaryEvent));

  pinMode(AGV_PIN_ROTARY_SW, INPUT_PULLUP);
  pinMode(AGV_PIN_ROTARY_PINA, INPUT_PULLUP);
  pinMode(AGV_PIN_ROTARY_PINB, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(AGV_PIN_ROTARY_PINA), __ISR_RotaryRW1, RISING);
  attachInterrupt(digitalPinToInterrupt(AGV_PIN_ROTARY_SW), __ISR_RotarySW, FALLING);

  rotaryStatus.prevStateSW = digitalRead(AGV_PIN_ROTARY_SW);
}

void task_rotaryController(void *pvParameters)
{
  RotaryEvent newEvent;

  while (1)
  {
    if (xQueueReceive(agv_rotaryEventQueue, (void *)&newEvent, 0) == pdTRUE)
    {
      if (newEvent.eventType == ROT_FWD)
      {
        agv_pageManager->oneRowDown();
       // Serial.println("+");
      }
      else if (newEvent.eventType == ROT_BWD)
      {
        agv_pageManager->oneRowUp();
       // Serial.println("-");
      }
      else if (newEvent.eventType == ROT_RELEASED)
      {
      //  Serial.println("X");
        agv_pageManager->setNextPageActive();
      }
    }

    vTaskDelay(ROTARAYCONTROL_TASK_LOOP_DELAY / portTICK_PERIOD_MS);
  }
}

void IRAM_ATTR __ISR_RotaryRW1()
{
  RotaryEvent newEvent;
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  static long lastMillisDeboucing_ms = millis();

  if ((millis() - lastMillisDeboucing_ms) < SOFT_ROT_DEBOUNCE_DELAY_MS)
    return;
  else
    lastMillisDeboucing_ms = millis();

  int rw2State = digitalRead(AGV_PIN_ROTARY_PINB);
  if (rw2State == XOR(ROTARY_INVERT_DIR, LOW))
  {
    newEvent.eventType = ROT_FWD;
  }
  else
  {
    newEvent.eventType = ROT_BWD;
  }
  //Serial.println("*");

  if (xQueueSendFromISR(agv_rotaryEventQueue, (void *)&newEvent, &xHigherPriorityTaskWoken) == pdFALSE)
  {
    agv_buzzerBeepOnce(QUEUEOVF_BEEPFREQU, QUEUEOVF_BEEPDURATION);
  };
}

void IRAM_ATTR __ISR_RotarySW()
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  static unsigned long lastMillisDeboucing_ms = millis();

  if ((millis() - lastMillisDeboucing_ms) < SOFT_SW_DEBOUNCE_DELAY_MS)
    return;
  else
    lastMillisDeboucing_ms = millis();

  RotaryEvent newEvent;
  newEvent.eventType = ROT_RELEASED;

  if (xQueueSendFromISR(agv_rotaryEventQueue, (void *)&newEvent, &xHigherPriorityTaskWoken) == pdFALSE)
  {
    agv_buzzerBeepOnce(QUEUEOVF_BEEPFREQU, QUEUEOVF_BEEPDURATION);
  };
}
