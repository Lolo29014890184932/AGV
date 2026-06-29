#ifndef __AGV_STEPPER_H
	#define __AGV_STEPPER_H

//--------------------------------------------------------------------------


#define AGV_MOTL_DIR_FWD 1
#define AGV_MOTL_DIR_REV 0


#define AGV_MOTR_DIR_FWD 0
#define AGV_MOTR_DIR_REV 1

#define NUM_OF_STEPPERS 2

//--------------------------------------------------------------------------

#define STEPPER_STEPS_PER_REV 1600 //3200  // 1.8 grad/steps + 16-fach substepping
#define STEPPER_INTERRUPT_FREQUENCY 5000 //interrupt frequency 5kHz

#define STEPPER_L 0
#define STEPPER_R 1


#define POSMODE_DIR_FWRD 0
#define POSMODE_DIR_BWRD 1


#define STEPPER_MAX_VELOCITY_RAD_PER_SEC 3*PI  // max velocity 3*PI;
#define STEPPER_MAX_ACCELERATION_RAD_PER_SEC2 4*PI   // max accelleration 4*PI; 

#define STEPPER_EMERGENCY_STOP_ENABLED false
#define STEPPER_EMERGENCY_STOP_DELAY_MS 5000UL
#define STEPPER_AUTOOFF_DELAY_MS 20000UL   // must be always greater then STEPPER_EMERGENCY_STOP_DELAY_MS


enum STEPPERSTATE:uint8_t {
                  STEPPER_VEL_NULL,
                  STEPPER_VEL_ACC,
                  STEPPER_VEL_DEC,
                  STEPPER_VEL_CONSTVEL,
                  STEPPER_POS_MOVE,   // moving the trajectory
                  STEPPER_POS_DONE    // trajectory done
                };

enum MOTIONMODE : uint8_t {
  MOTION_MODE_IDLE=0,
  MOTION_MODE_VEL=1,
  MOTION_MODE_POS=2,
  MOTION_MODE_POS_PLANNING=3
};


typedef struct {
  uint8_t dir;
  long stepsToMoveN = 0;
  long stepsMovedN = 0;
  double stepsMoved = 0;
  long Naccel_steps = 0;
  long Ndecel_steps = 0;
  long NconstV_steps = 0;
  double vStart_spTs = 0;
  double Accel_spTs2 = 0;
  double Decel_spTs2 = 0;
  //double velocity_stepsPerTs = 0;
} PosModeState;


typedef struct {
 // double targetVelocity_radpSec = 0;
   double currPosition_steps = 0;
   double targetVelocity_spTs = 0;
} VelModeState;

typedef struct {
  uint8_t pin_Enable;
  uint8_t pin_Step;
  uint8_t pin_Dir;
  uint8_t fwrdVal;

  PosModeState posMode;
  VelModeState velMode;
  
  double currVelocity_spTs = 0;
  long   currPositionN_steps;
  STEPPERSTATE stepperState = STEPPER_VEL_NULL;

} StepperInfo;



typedef struct 
{
  unsigned long isrMinTime_us=1000000;
  unsigned long isrLastTime_us=0;
  unsigned long isrMaxTime_us=0;
} StepperTelemetryData;


typedef struct
{
  /* emergengy mode variables */
  unsigned long lastActivityTimestamp_ms;
  bool    emergencyStopModeEnabled = STEPPER_EMERGENCY_STOP_ENABLED;
  bool    isEmergencyStop = false;
  unsigned long emergencyStopDelay_ms = STEPPER_EMERGENCY_STOP_DELAY_MS;
  unsigned long stepperAutoOffDelay_ms = STEPPER_AUTOOFF_DELAY_MS;

  bool    abortMotion = false;
  /* Stepper info */
  int     numOfSteppers = NUM_OF_STEPPERS;
  float   velocMax_radpSec = STEPPER_MAX_VELOCITY_RAD_PER_SEC;   
  float   accelMax_radpSec2 = STEPPER_MAX_ACCELERATION_RAD_PER_SEC2;
  double  alpha_radpStep = TWO_PI / STEPPER_STEPS_PER_REV;
  double  accelMax_spTs2 = accelMax_radpSec2 / (alpha_radpStep * STEPPER_INTERRUPT_FREQUENCY * STEPPER_INTERRUPT_FREQUENCY);
  StepperInfo stepper[NUM_OF_STEPPERS];
  MOTIONMODE motionMode = MOTION_MODE_IDLE;

  StepperTelemetryData telemetry;
} StepperControl;



extern StepperControl stpCtrl;


void agv_initSteppers();
void agv_stepperEnable(bool enable); // api entry point implemented


// general settings
int  agv_stepperSetMaxVelocityPerc(double maxVelocityPercentage);  // api entry point implemented
int  agv_stepperSetMaxAccelerationPerc(double maxAccelerationPercentage);

double agv_stepperGetMaxVelocity_radPerSec();
double agv_stepperGetMaxAcceleration_radPerSec2();


int agv_steppersAreMoving();  // api entry point implemented
int agv_stepperResetPositions(); // api entry point implemented

// position mode
int agv_stepperMoveAbsBoth(long leftNewPos, long rightNewPos);
int agv_stepperMoveRelativeBoth(long leftRelMove_stps, long rightRelMove_stps);

// velocity mode
void agv_stepperSetVelocitySinglePerc(int stepperNr, double percentage);// api entry point implemented
void agv_stepperSetVelocityBothPerc(double percLeft, double percRight);// api entry point implemented


int agv_stepperAbortMotion();// api entry point implemented

void agv_stepperUnlock();
int  agv_stepperKeepAlive();
void agv_stepperEmergencyModeEnabled(bool enabled);
void agv_stepperSetEmergencyDelay(unsigned long delay_ms);
void agv_stepperSetAutoOffDelay(unsigned long delay_ms);

double agv_stepperGetCurrentVelocity(int stepperNr);  // api entry point implemented
long   agv_stepperGetCurrentPos(int stepperNr);  // api entry point implemented

MOTIONMODE agv_stepperGetMotionMode(); // api entry point implemented


/* Tasks */
void task_stepperController(void *pvParameters);
void task_stepperControllerTest(void *pvParameters);


#endif /* __AGV_STEPPER_H */