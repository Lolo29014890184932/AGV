#include <Arduino.h>

#include "utils/agv_utils.h"
#include "agv_config.h"

#include "agv_stepper.h"
#include "agv_led.h"
#include "agv_lcdPageMng.h"

StepperControl stpCtrl;

#define TESTDELAY_MS 10000

void __isrHandleMovement(void);
void __isrVelocityMode();
void __isrPositionMode();

int __trajectoryPlanner(int stepperIdx, long newPos, double percVelocity, double percAccelation);

void __displayMotorStatus();
void __handleEmergencyStop();

// Timer-Variablen
hw_timer_t *timer = NULL;

void agv_initSteppers()
{

   pinMode(AGV_PIN_MOTR_ENABLE, OUTPUT);
   pinMode(AGV_PIN_MOTR_DIR, OUTPUT);
   pinMode(AGV_PIN_MOTR_STEP, OUTPUT);

   pinMode(AGV_PIN_MOTL_ENABLE, OUTPUT);
   pinMode(AGV_PIN_MOTL_DIR, OUTPUT);
   pinMode(AGV_PIN_MOTL_STEP, OUTPUT);

   digitalWrite(AGV_PIN_MOTR_ENABLE, LOW);
   digitalWrite(AGV_PIN_MOTL_ENABLE, LOW);

   agv_stepperEnable(false);

   stpCtrl.stepper[STEPPER_L].pin_Dir = AGV_PIN_MOTL_DIR;
   stpCtrl.stepper[STEPPER_L].pin_Enable = AGV_PIN_MOTL_ENABLE;
   stpCtrl.stepper[STEPPER_L].pin_Step = AGV_PIN_MOTL_STEP;
   stpCtrl.stepper[STEPPER_L].fwrdVal = AGV_MOTL_DIR_FWD;

   stpCtrl.stepper[STEPPER_R].pin_Dir = AGV_PIN_MOTR_DIR;
   stpCtrl.stepper[STEPPER_R].pin_Enable = AGV_PIN_MOTR_ENABLE;
   stpCtrl.stepper[STEPPER_R].pin_Step = AGV_PIN_MOTR_STEP;
   stpCtrl.stepper[STEPPER_R].fwrdVal = AGV_MOTR_DIR_FWD;

   // Timer-Initialisierung
   long interruptDelay_us = 1000000 / STEPPER_INTERRUPT_FREQUENCY; // Zeit zwischen den Interrupts in Mikrosekunden
   timer = timerBegin(1, 80, true);                                // Timer 0, Prescaler von 80 (für 1 MHz Basistakt), true für aufsteigende Zählweise

   // Timer-Interrupt-Handler anhängen
   timerAttachInterrupt(timer, &__isrHandleMovement, true); // Der Handler wird an den Timer angehängt (positive Flanke)

   // Timer-Alarm setzen
   timerAlarmWrite(timer, interruptDelay_us, true); // Timer Alarm für interruptDelay_us µs, true für Wiederholung

   // Timer aktivieren
   timerAlarmEnable(timer); // Timer startet den Alarm
}

void task_stepperControllerTest(void *pvParameters)
{

   agv_stepperEnable(true);

   while (1)
   {

      vTaskDelay(TESTDELAY_MS / portTICK_PERIOD_MS);
      continue;

      agv_stepperSetVelocityBothPerc(20, 20);

      vTaskDelay(TESTDELAY_MS / portTICK_PERIOD_MS);

      agv_stepperSetVelocityBothPerc(0, 0);

      while (agv_steppersAreMoving())
      {
         TickType_t xLastWakeTime = xTaskGetTickCount();
         vTaskDelayUntil(&xLastWakeTime, 200 / portTICK_PERIOD_MS);
      }

      agv_stepperSetVelocityBothPerc(100, 100);

      vTaskDelay(TESTDELAY_MS / portTICK_PERIOD_MS);

      agv_stepperSetVelocityBothPerc(0, 0);

      while (agv_steppersAreMoving())
      {
         TickType_t xLastWakeTime = xTaskGetTickCount();
         vTaskDelayUntil(&xLastWakeTime, 200 / portTICK_PERIOD_MS);
      }
   }
}

void task_stepperController(void *pvParameters)
{
   agv_stepperSetVelocityBothPerc(0, 0);
   // agv_stepperEnable(true);

   while (1)
   {
      __handleEmergencyStop();
      __displayMotorStatus();
      // agv_stepperKeepAlive();
      vTaskDelay(pdMS_TO_TICKS(500));

      continue;
   }
}

int agv_stepperSetMaxVelocityPerc(double maxVelocityPercentage)
{
   if (agv_steppersAreMoving())
      return AGV_ERROR;

   maxVelocityPercentage = MAX(MIN(100.0, maxVelocityPercentage), 1);

   stpCtrl.velocMax_radpSec = maxVelocityPercentage * 0.01 * STEPPER_MAX_VELOCITY_RAD_PER_SEC;
   return AGV_OK;
}

double agv_stepperGetMaxVelocity_radPerSec()
{
   return stpCtrl.velocMax_radpSec;
}

int agv_stepperSetMaxAccelerationPerc(double maxAccelerationPercentage)
{
   if (agv_steppersAreMoving())
      return AGV_ERROR;

   maxAccelerationPercentage = MAX(MIN(100.0, maxAccelerationPercentage), 1);

   stpCtrl.accelMax_radpSec2 = maxAccelerationPercentage * 0.01 * STEPPER_MAX_ACCELERATION_RAD_PER_SEC2;
   stpCtrl.accelMax_spTs2 = stpCtrl.accelMax_radpSec2 / (stpCtrl.alpha_radpStep * STEPPER_INTERRUPT_FREQUENCY * STEPPER_INTERRUPT_FREQUENCY);
   return AGV_OK;
}

double agv_stepperGetMaxAcceleration_radPerSec2()
{
   return stpCtrl.accelMax_radpSec2;
}

int agv_stepperKeepAlive()
{
   if (stpCtrl.isEmergencyStop)
      return AGV_ERROR;

   stpCtrl.lastActivityTimestamp_ms = millis();

   return AGV_OK;
}

void agv_stepperUnlock()
{
   stpCtrl.lastActivityTimestamp_ms = millis();
   stpCtrl.isEmergencyStop = false;
   agv_stepperEnable(true);
   agv_ledOff();
}

void agv_stepperEmergencyModeEnabled(bool enabled)
{
   agv_stepperKeepAlive(); // do one alive kick!
   stpCtrl.emergencyStopModeEnabled = enabled;
}

void agv_stepperSetEmergencyDelay(unsigned long delay_ms)
{
   stpCtrl.emergencyStopDelay_ms = delay_ms;
}

void agv_stepperSetAutoOffDelay(unsigned long delay_ms)
{
   stpCtrl.stepperAutoOffDelay_ms = MAX(delay_ms, stpCtrl.emergencyStopDelay_ms + 2000);
}

void __handleEmergencyStop()
{
   // if we have still a emergencyStop there is nothing to handle
   if (stpCtrl.isEmergencyStop)
      return;

   if (stpCtrl.emergencyStopModeEnabled)
   {
      unsigned long tDiff = millis() - stpCtrl.lastActivityTimestamp_ms;

      if (tDiff > stpCtrl.stepperAutoOffDelay_ms)
      {
         agv_stepperEnable(false);
         agv_ledOn(LED_COLOR_BLUE);
         stpCtrl.isEmergencyStop = true;
      }
      else if (tDiff > stpCtrl.emergencyStopDelay_ms)
      {
         agv_stepperSetVelocityBothPerc(0, 0);
         agv_ledFlashInfinite(LED_COLOR_BLUE, 3);
      }
   }
}
void __displayMotorStatus()
{

   int rowIdx = 0;

   LCDPage *lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::STEPPER);

   if (lcdPage == nullptr)
      return;

   if (agv_steppersAreMoving())
      if (stpCtrl.motionMode == MOTION_MODE_VEL)
         lcdPage->setText(0, 13, "VEL");
      else
         lcdPage->setText(0, 13, "POS");
   else
      lcdPage->setText(0, 13, "IDL");

   rowIdx++;
   lcdPage->setInt(rowIdx, 0, stpCtrl.stepper[STEPPER_L].currPositionN_steps, 8);
   lcdPage->setInt(rowIdx, 8, stpCtrl.stepper[STEPPER_R].currPositionN_steps, 8);



   rowIdx++;
   lcdPage->setText(rowIdx,0,"velMax:");
   lcdPage->setDouble(rowIdx,7,stpCtrl.velocMax_radpSec ,9,6);

   rowIdx++;
   lcdPage->setText(rowIdx,0,"accMax:");
   lcdPage->setDouble(rowIdx,7,stpCtrl.accelMax_radpSec2 ,9,6);

   rowIdx++;
   lcdPage->setText(rowIdx,0,"isrMax:");
   lcdPage->setInt( rowIdx,9,stpCtrl.telemetry.isrMaxTime_us,7);

   rowIdx++;
   lcdPage->setText(rowIdx,0,"isrMin:");
   lcdPage->setInt(rowIdx,9,stpCtrl.telemetry.isrMinTime_us,7);

   rowIdx++;
   lcdPage->setText(rowIdx,0,"isrLast:");
   lcdPage->setInt( rowIdx,9,stpCtrl.telemetry.isrLastTime_us,7);

}

void agv_stepperEnable(bool enable)
{
   if (enable == true)
   {
      digitalWrite(AGV_PIN_MOTR_ENABLE, LOW);
      digitalWrite(AGV_PIN_MOTL_ENABLE, LOW);
   }
   else
   {
      digitalWrite(AGV_PIN_MOTR_ENABLE, HIGH);
      digitalWrite(AGV_PIN_MOTL_ENABLE, HIGH);
   }
}

int agv_steppersAreMoving()
{
   if (stpCtrl.motionMode == MOTION_MODE_IDLE)
      return 0;
   else
      return 1;
}

int agv_stepperResetPositions()
{
   if (agv_steppersAreMoving())
      return AGV_ERROR;

   stpCtrl.stepper[STEPPER_L].currPositionN_steps = 0;
   stpCtrl.stepper[STEPPER_L].velMode.currPosition_steps = 0;
   stpCtrl.stepper[STEPPER_R].currPositionN_steps = 0;
   stpCtrl.stepper[STEPPER_R].velMode.currPosition_steps = 0;
   return AGV_OK;
}

int agv_stepperMoveRelativeBoth(long leftRelMove_stps, long rightRelMove_stps)
{
   if (stpCtrl.motionMode != MOTION_MODE_IDLE)
      return AGV_ERROR;

   long leftNewPos = agv_stepperGetCurrentPos(STEPPER_L) + leftRelMove_stps;
   long rightNewPos = agv_stepperGetCurrentPos(STEPPER_R) + rightRelMove_stps;

   return agv_stepperMoveAbsBoth(leftNewPos, rightNewPos);
}

int agv_stepperMoveAbsBoth(long leftNewPos, long rightNewPos)
{
   if (stpCtrl.motionMode != MOTION_MODE_IDLE)
      return AGV_ERROR;

   stpCtrl.motionMode = MOTION_MODE_POS_PLANNING;

   __trajectoryPlanner(STEPPER_R, rightNewPos, 100, 100);
   __trajectoryPlanner(STEPPER_L, leftNewPos, 100, 100);

   stpCtrl.motionMode = MOTION_MODE_POS;

   return AGV_OK;
}

int __trajectoryPlanner(int stepperIdx, long newPos, double percVelocity, double percAccelation)
{

   float vStart_radPerSec = 0; // start velocity for the trajectory;
   float m = 1;                // ratio   acc/decc, we use equal ramp slope
   float Ttotal_sec;
   float TAccel_sec;
   float veloc_radPerSec;

   percVelocity = MAX(MIN(100.0, percVelocity), 1);
   percAccelation = MAX(MIN(100.0, percAccelation), 1);

   float accel_radPerSec2 = stpCtrl.accelMax_radpSec2 * percVelocity * 0.01;
   float velocMax_radPerSec = stpCtrl.velocMax_radpSec * percAccelation * 0.01;

   // start calulcations

   long stepsToMove = newPos - stpCtrl.stepper[stepperIdx].currPositionN_steps;

   stpCtrl.stepper[stepperIdx].posMode.dir = stepsToMove > 0 ? POSMODE_DIR_FWRD : POSMODE_DIR_BWRD;

   stepsToMove = abs(stepsToMove);
   float s_rad = stepsToMove * stpCtrl.alpha_radpStep;
   Ttotal_sec = sqrt(pow2(vStart_radPerSec * (1 + m) / accel_radPerSec2) +
                     2 * s_rad * (1 + m) / accel_radPerSec2) -
                vStart_radPerSec * (1 + m) /
                    accel_radPerSec2; // N_steps = round(s/alpha_radPerStep);
   TAccel_sec = Ttotal_sec / (1 + m);
   veloc_radPerSec =
       vStart_radPerSec +
       accel_radPerSec2 *
           TAccel_sec; // tDecel_sec = (T-TAccel_sec); tvConst_sec = 0;
   if (veloc_radPerSec <= velocMax_radPerSec)
   { // TRIANGULAR PROFILE

      stpCtrl.stepper[stepperIdx].posMode.Naccel_steps =
          (int)(stepsToMove / (1 + m));

      stpCtrl.stepper[stepperIdx].posMode.Ndecel_steps =
          stepsToMove - stpCtrl.stepper[stepperIdx].posMode.Naccel_steps;
      stpCtrl.stepper[stepperIdx].posMode.NconstV_steps = 0;
      // printf("    %d\n", (int)stpCtrl.stepper[stepperIdx].posMode.Naccel_steps
      // );
   }
   else
   { // TRAPEZOIDAL PROFILE
      veloc_radPerSec = velocMax_radPerSec;
      TAccel_sec = (velocMax_radPerSec - vStart_radPerSec) / accel_radPerSec2;
      Ttotal_sec = (1 + m) * TAccel_sec;

      // ss - is tha part of movement in the phases of acceleration and
      // deceleration only
      float ss = vStart_radPerSec * Ttotal_sec +
                 accel_radPerSec2 * pow2(Ttotal_sec) / (2 * (1 + m));

      // np_steps - number of steps on the movement ss
      long np_steps = int(ss / stpCtrl.alpha_radpStep);
      Ttotal_sec =
          (1 + m) * TAccel_sec +
          (s_rad - ss) /
              veloc_radPerSec; // tvConst_sec = (s_rad-ss)/veloc_radPerSec;
                               // tDecel_sec = T - TAccel_sec - tvConst_sec;
      stpCtrl.stepper[stepperIdx].posMode.Naccel_steps = int(np_steps / (m + 1));
      stpCtrl.stepper[stepperIdx].posMode.Ndecel_steps =
          np_steps - stpCtrl.stepper[stepperIdx].posMode.Naccel_steps;
      stpCtrl.stepper[stepperIdx].posMode.NconstV_steps =
          stepsToMove -
          np_steps; // NconstV_steps - number of steps in the phase v=const.
   }
   // vStart_spTs [steps/0.1ms] - the start speed,
   // Accel_spTs2[steps/(0.1ms)^2]-acceleration,
   // Decel_spTs2-deceleration
   stpCtrl.stepper[stepperIdx].posMode.vStart_spTs =
       vStart_radPerSec / stpCtrl.alpha_radpStep / STEPPER_INTERRUPT_FREQUENCY;
   stpCtrl.stepper[stepperIdx].posMode.Accel_spTs2 =
       accel_radPerSec2 / stpCtrl.alpha_radpStep / STEPPER_INTERRUPT_FREQUENCY /
       STEPPER_INTERRUPT_FREQUENCY;
   stpCtrl.stepper[stepperIdx].posMode.Decel_spTs2 =
       -stpCtrl.stepper[stepperIdx].posMode.Accel_spTs2 / m;

   /* if(false)
    {
       Serial2.print("\n\nSTEPPER: "); Serial2.println(stepperIdx);
       Serial2.print("   NconstV_steps: "); Serial2.println(stpCtrl.stepper[stepperIdx].posMode.NconstV_steps);
       Serial2.print("   Naccel_steps: "); Serial2.println(stpCtrl.stepper[stepperIdx].posMode.Naccel_steps);
       Serial2.print("   Ndecel_steps: "); Serial2.println(stpCtrl.stepper[stepperIdx].posMode.Ndecel_steps);


    }
  */

   // stpCtrl.stepper[stepperIdx].posMode.velocity_stepsPerTs =
   //     stpCtrl.stepper[stepperIdx].posMode.vStart_spTs;
   //  position_steps = 0;

   // stpCtrl.stepper[stepperIdx].currPosition_steps = stpCtrl.stepper[stepperIdx].currPositionN_steps;

   stpCtrl.stepper[stepperIdx].currVelocity_spTs = 0;
   stpCtrl.stepper[stepperIdx].posMode.stepsMoved = 0;
   stpCtrl.stepper[stepperIdx].posMode.stepsMovedN = 0;
   stpCtrl.stepper[stepperIdx].posMode.stepsToMoveN = abs(stepsToMove); // has to be a pos. value

   if (stepsToMove == 0)
      stpCtrl.stepper[stepperIdx].stepperState = STEPPER_POS_DONE;
   else
      stpCtrl.stepper[stepperIdx].stepperState = STEPPER_POS_MOVE;

   return AGV_OK;
}

void agv_stepperSetVelocitySinglePerc(int stepperNr, double percentage)
{
   // restrict to intervall -100 <= percentage <= 100

   int isVelocityModeAllowed = (stpCtrl.motionMode == MOTION_MODE_VEL || stpCtrl.motionMode == MOTION_MODE_IDLE);
   if (!isVelocityModeAllowed)
      return;

   if (stepperNr < 0 || stepperNr >= NUM_OF_STEPPERS)
      return;

   percentage = MAX(MIN(100.0, percentage), -100.0);

   /*
    stpCtrl.stepper[stepperNr].targetVelocity_radpSec = stpCtrl.velocMax_radpSec*percentage/100.0;
    stpCtrl.stepper[stepperNr].targetVelocity_spTs = stpCtrl.stepper[stepperNr].targetVelocity_radpSec /
                                                                (stpCtrl.alpha_radpStep * STEPPER_INTERRUPT_FREQUENCY);
   */

   stpCtrl.stepper[stepperNr].velMode.targetVelocity_spTs = (stpCtrl.velocMax_radpSec * percentage / 100.0) /
                                                            (stpCtrl.alpha_radpStep * STEPPER_INTERRUPT_FREQUENCY);

   stpCtrl.motionMode = MOTION_MODE_VEL;
}

void agv_stepperSetVelocityBothPerc(double percLeft, double percRight)
{

   // restrict to intervall -100 <= percentage <= 100
   agv_stepperSetVelocitySinglePerc(STEPPER_L, percLeft);
   agv_stepperSetVelocitySinglePerc(STEPPER_R, percRight);
   stpCtrl.motionMode = MOTION_MODE_VEL;
}

double agv_stepperGetCurrentVelocity(int stepperNr)
{
   if (stepperNr < 0 || stepperNr >= NUM_OF_STEPPERS)
      return 0;
   return stpCtrl.stepper[stepperNr].currVelocity_spTs * (stpCtrl.alpha_radpStep * STEPPER_INTERRUPT_FREQUENCY);
}

long agv_stepperGetCurrentPos(int stepperNr)
{
   if (stepperNr < 0 || stepperNr >= NUM_OF_STEPPERS)
      return 0;
   return stpCtrl.stepper[stepperNr].currPositionN_steps;
}

MOTIONMODE agv_stepperGetMotionMode()
{
   return stpCtrl.motionMode;
}

void IRAM_ATTR __isrHandleMovement()
{

   unsigned long start = micros();

   if (stpCtrl.isEmergencyStop)
      return;

   if (stpCtrl.motionMode == MOTION_MODE_VEL)
      __isrVelocityMode();
   else if (stpCtrl.motionMode == MOTION_MODE_POS)
      __isrPositionMode();

   stpCtrl.telemetry.isrLastTime_us = micros() - start;
   stpCtrl.telemetry.isrMinTime_us = MIN(stpCtrl.telemetry.isrMinTime_us, stpCtrl.telemetry.isrLastTime_us);
   stpCtrl.telemetry.isrMaxTime_us = MAX(stpCtrl.telemetry.isrMaxTime_us, stpCtrl.telemetry.isrLastTime_us);
}

void __isrPositionMode()
{
   StepperInfo *pStepper;

   double currAccel_spTs2;

   // Serial2.print("*");
   for (int stpIdx = 0; stpIdx < NUM_OF_STEPPERS; stpIdx++)
   {

      // Serial2.print("S"); Serial2.print(stpIdx);Serial2.print(":\n");

      pStepper = &stpCtrl.stepper[stpIdx];
      if (pStepper->stepperState == STEPPER_POS_MOVE)
      {

         if (pStepper->posMode.stepsMovedN >= pStepper->posMode.stepsToMoveN)
         {
            // Serial2.print("D");
            // we have moved all steps
            pStepper->stepperState = STEPPER_POS_DONE;
            continue;
         }
         else if (pStepper->posMode.stepsMovedN >= (pStepper->posMode.Naccel_steps + pStepper->posMode.NconstV_steps))
         { // 3. phase -> deccel
            // Serial2.print("C3");

            currAccel_spTs2 = pStepper->posMode.Decel_spTs2;
         }
         else if (pStepper->posMode.stepsMovedN >= pStepper->posMode.Naccel_steps)
         { // 2. phase -> const velocity
           // Serial2.print("C2");

            currAccel_spTs2 = 0;
         }
         else
         { // 1. phase -> accell
           // Serial2.print("C1");

            currAccel_spTs2 = pStepper->posMode.Accel_spTs2;
         }

         pStepper->currVelocity_spTs += currAccel_spTs2;
         pStepper->posMode.stepsMoved += abs(pStepper->currVelocity_spTs);

         if (pStepper->posMode.stepsMoved >= (pStepper->posMode.stepsMovedN + 1))
         {
            // Move one step
            pStepper->posMode.stepsMovedN++;
            if (pStepper->posMode.dir == POSMODE_DIR_FWRD)
            {
               digitalWrite(pStepper->pin_Dir, pStepper->fwrdVal);
               digitalWrite(pStepper->pin_Step, HIGH);
               digitalWrite(pStepper->pin_Step, LOW);
               pStepper->currPositionN_steps++;
            }
            else
            {
               digitalWrite(pStepper->pin_Dir, !pStepper->fwrdVal);
               digitalWrite(pStepper->pin_Step, HIGH);
               digitalWrite(pStepper->pin_Step, LOW);
               pStepper->currPositionN_steps--;
            }
         }
      }
   }

   int countNotMovingSteppers = 0;
   for (int i = 0; i < NUM_OF_STEPPERS; i++)
      if (stpCtrl.stepper[i].stepperState == STEPPER_POS_DONE)
         countNotMovingSteppers++;

   if (countNotMovingSteppers == NUM_OF_STEPPERS || stpCtrl.abortMotion)
   {
      stpCtrl.motionMode = MOTION_MODE_IDLE;
      for (int i = 0; i < NUM_OF_STEPPERS; i++)
      {
         stpCtrl.stepper[i].currVelocity_spTs = 0;

         // if next mode is velocity mode, update values before
         stpCtrl.stepper[i].velMode.currPosition_steps = stpCtrl.stepper[i].currPositionN_steps;
      }
      stpCtrl.abortMotion = false;
   }
}

int agv_stepperAbortMotion()
{
   stpCtrl.abortMotion = true;
   return AGV_OK;
}

void __isrVelocityMode(void)
{
   double EPSILON = 1e-4;

   for (int i = 0; i < NUM_OF_STEPPERS; i++)
   {
      double vDiff = abs(stpCtrl.stepper[i].currVelocity_spTs - stpCtrl.stepper[i].velMode.targetVelocity_spTs);

      if (stpCtrl.stepper[i].currVelocity_spTs < stpCtrl.stepper[i].velMode.targetVelocity_spTs &&
          vDiff > EPSILON)
      {
         stpCtrl.stepper[i].currVelocity_spTs += stpCtrl.accelMax_spTs2;
         stpCtrl.stepper[i].stepperState = STEPPER_VEL_ACC;
      }
      else if (stpCtrl.stepper[i].currVelocity_spTs > stpCtrl.stepper[i].velMode.targetVelocity_spTs &&
               vDiff > EPSILON)
      {
         stpCtrl.stepper[i].currVelocity_spTs -= stpCtrl.accelMax_spTs2;
         stpCtrl.stepper[i].stepperState = STEPPER_VEL_DEC;
      }
      else if (stpCtrl.stepper[i].velMode.targetVelocity_spTs == 0.0)
      {
         stpCtrl.stepper[i].currVelocity_spTs = stpCtrl.stepper[i].velMode.targetVelocity_spTs;
         stpCtrl.stepper[i].stepperState = STEPPER_VEL_NULL;
      }
      else
      {
         stpCtrl.stepper[i].currVelocity_spTs = stpCtrl.stepper[i].velMode.targetVelocity_spTs;
         stpCtrl.stepper[i].stepperState = STEPPER_VEL_CONSTVEL;
      }

      if (stpCtrl.stepper[i].stepperState == STEPPER_VEL_NULL)
         continue;

      stpCtrl.stepper[i].velMode.currPosition_steps += stpCtrl.stepper[i].currVelocity_spTs;

      if (stpCtrl.stepper[i].currVelocity_spTs >= 0 &&
          (stpCtrl.stepper[i].velMode.currPosition_steps - stpCtrl.stepper[i].currPositionN_steps) >= 1)
      {
         digitalWrite(stpCtrl.stepper[i].pin_Dir, stpCtrl.stepper[i].fwrdVal);
         digitalWrite(stpCtrl.stepper[i].pin_Step, HIGH);
         digitalWrite(stpCtrl.stepper[i].pin_Step, LOW);
         stpCtrl.stepper[i].currPositionN_steps++;
      }
      else if (stpCtrl.stepper[i].currVelocity_spTs < 0 &&
               (stpCtrl.stepper[i].currPositionN_steps - stpCtrl.stepper[i].velMode.currPosition_steps) >= 1)
      {
         digitalWrite(stpCtrl.stepper[i].pin_Dir, !stpCtrl.stepper[i].fwrdVal);
         digitalWrite(stpCtrl.stepper[i].pin_Step, HIGH);
         digitalWrite(stpCtrl.stepper[i].pin_Step, LOW);
         stpCtrl.stepper[i].currPositionN_steps--;
      }
   }

   int countNotMovingSteppers = 0;
   for (int i = 0; i < NUM_OF_STEPPERS; i++)
      if (stpCtrl.stepper[i].stepperState == STEPPER_VEL_NULL)
         countNotMovingSteppers++;

   if (countNotMovingSteppers == NUM_OF_STEPPERS || stpCtrl.abortMotion)
   {
      stpCtrl.motionMode = MOTION_MODE_IDLE;
      stpCtrl.abortMotion = false;
      for (int i = 0; i < NUM_OF_STEPPERS; i++)
      {
         stpCtrl.stepper[i].velMode.targetVelocity_spTs = 0.0;
         stpCtrl.stepper[i].currVelocity_spTs = 0.0;
      }
   }
}
