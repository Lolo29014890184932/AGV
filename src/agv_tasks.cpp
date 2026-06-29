

#include "agv_led.h"
#include "agv_whereIsMyAGV.h"
#include "agv_buzzer.h"
#include "agv_stepper.h"
#include "agv_lcdPageMng.h"
#include "agv_rotary.h"
#include "agv_infoPage.h"
#include "agv_wifi.h"
#include "agv_pwm.h"
#include "agv_accuSense.h"
#include "agv_lineFollower.h"
#include "utils/agv_logging.h"

#define RUN_STEPPER_CONTROLLER true
#define RUN_STEPPER_CONTROLLER_TEST false

#define RUN_LED_CONTROLLER true
#define RUN_LED_CONTROLLER_TEST false

#define RUN_ROTARY_CONTROLLER true

#define RUN_BUZZER_CONTROLLER true
#define RUN_BUZZER_CONTROLLER_TEST false

#define RUN_SERVICE_WHEREISMYAGV true

#define RUN_LCD_CONTROLLER true

#define RUN_INFOPAGE_CONTROLLER true


#define RUN_NETWORKPAGE_CONTROLLER true


#define RUN_PWM_CONTROLLER_TEST false
#define RUN_PWM_CONTROLLER true

#define RUN_ACCUSENSING true

#define RUN_LINE_FOLLOWER true

// void printTaskInfo();

TaskHandle_t taskHandle[30];
int numOfTasks = 0;

// Überprüfen, wie viel Stack verfügbar bleibt
void checkTaskStack()
{

  while (1)
  {
        logger::info("Tasks", "------------ Task Infos -------------------------------");

      for(int taskIdx = 0; taskIdx <numOfTasks; taskIdx++ )
      {
        logger::info("Tasks", String(pcTaskGetName(taskHandle[taskIdx])));
        UBaseType_t stackLeft = uxTaskGetStackHighWaterMark(taskHandle[taskIdx]);
        logger::info("Tasks", String("   remaining Stack: ") + String(stackLeft));
      }
    delay(5000);
  }
}

void agv_startTasks()
{

  /********************************************************************************
   *                           LED Controller Tasks
   ********************************************************************************/

  if (RUN_LED_CONTROLLER)
  {

    xTaskCreate(task_ledController,
                            "LED Controller Task",
                            3000,
                            NULL,
                            1, // priority
                            &taskHandle[numOfTasks]); // Pin to Core 1
    numOfTasks++;
  }

  if (RUN_LED_CONTROLLER_TEST)
  {
    xTaskCreate(task_ledControllerTest,
                            "Test-Sequenz for LED Controller Task",
                            3000,
                            NULL,
                            1, // priority
                            &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  /********************************************************************************
   *                      Network Service, Where is my AGV?
   ********************************************************************************/

  if (RUN_SERVICE_WHEREISMYAGV)
  {
    xTaskCreate(task_whereIsMyAGVNotifier,
                            "Where ist my AGV network service",
                            5000,
                            NULL,
                            1, // priority
                            &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  /* ------------------------------------------------------------------------------
       BUZZER  Controller Tasks
     ------------------------------------------------------------------------------*/

  if (RUN_BUZZER_CONTROLLER)
  {
    xTaskCreate(task_buzzerController,
                            "Buzzer Controller Task",
                            2000,
                            NULL,
                            1,
                            &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  if (RUN_BUZZER_CONTROLLER_TEST)
  {
    xTaskCreate(task_buzzerControllerTest,
                            "Buzzer Controller Test",
                            2000,
                            NULL,
                            1,
                            &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  /********************************************************************************
   *                        stepper controller tasks
   ********************************************************************************/

  if (RUN_STEPPER_CONTROLLER)
  {
    xTaskCreate(task_stepperController,
                            "Stepper Task",
                            3000,
                            NULL,
                            1,
                            &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  if (RUN_STEPPER_CONTROLLER_TEST)
  {
    xTaskCreate(task_stepperControllerTest,
                "Stepper Task Test",
                2000,
                NULL,
                1,
                &taskHandle[numOfTasks]);
  }

  /********************************************************************************
   *                        LCD controller tasks
   ********************************************************************************/

  if (RUN_LCD_CONTROLLER)
  {
    xTaskCreate(task_LCDUpdate,
                "LCD Update Task",
                3000,
                NULL,
                1,
                &taskHandle[numOfTasks]);
    numOfTasks++;
  }

  /********************************************************************************
   *                        rotary controller tasks
   ********************************************************************************/

  if (RUN_ROTARY_CONTROLLER)
  {
    // xTaskCreatePinnedToCore(task_rotaryController,
    //             "Rotary Controller Task",
    //             10000,
    //             NULL,
    //             1,
    //             NULL,
    //             0);

    xTaskCreate(task_rotaryController,    // Die Funktion, die die Task ausführt
                "Rotary Controller Task", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }

  /********************************************************************************
   *                        info/welcome Page controller tasks
   ********************************************************************************/

  if (RUN_INFOPAGE_CONTROLLER)
  {

    xTaskCreate(task_infoPageController,    // Die Funktion, die die Task ausführt
                "info page controller", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }



  /********************************************************************************
   *                     network/wifi info  Page controller tasks
   ********************************************************************************/

  if (RUN_NETWORKPAGE_CONTROLLER)
  {

    xTaskCreate(task_wifiPageController,    // Die Funktion, die die Task ausführt
                "network page controller", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }



  /********************************************************************************
   *                     pwm  controller tasks
   ********************************************************************************/



  if (RUN_PWM_CONTROLLER)
  {

    xTaskCreate(task_pwmController,    // Die Funktion, die die Task ausführt
                "pwm controller", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }

  if (RUN_PWM_CONTROLLER_TEST)
  {

    xTaskCreate(task_pwmControllerTest,    // Die Funktion, die die Task ausführt
                "pwm controller - test", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }



  /********************************************************************************
   *                     pwm  controller tasks
   ********************************************************************************/



  if (RUN_ACCUSENSING)
  {

    xTaskCreate(task_accuSense,    // Die Funktion, die die Task ausführt
                "accu sensing", // Name der Task
                2000,                     // Stackgröße in Worten
                NULL,                     // Parameter, die der Task übergeben werden
                1,                        // Priorität der Task
                &taskHandle[numOfTasks]                      // Task-Handle (kann NULL sein, wenn nicht benötigt)
   );
    numOfTasks++;
  }

  /********************************************************************************
   *                     line follower task
   ********************************************************************************/

  if (RUN_LINE_FOLLOWER)
  {

    xTaskCreate(agv_task_lineFollower,
                "line f0llower",
                2000,
                NULL,
                1,
                &taskHandle[numOfTasks]
   );
    numOfTasks++;
  }

  //checkTaskStack();
}

