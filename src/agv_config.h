#ifndef __AGV_CONFIG_H
	#define __AGV_CONFIG_H



//#define AGV_HOSTNAME "agv_brX"

//#define AGV_API_KEY  "b26280992796"
//#define AGV_API_PROTECTED false

enum AGV_Status {
    AGV_OK = 0,        // Status OK
    AGV_ERROR = -1,    // Fehlerstatus
    AGV_WARNING = -2   // Warnstatus
};




const int AGV_PIN_SYSTEM_RESET_BUTTON = 33;  // GPIO-Pin, an dem der Taster hängt


/****************************************************************
****                  PIN assignments
****************************************************************/


// LEFT STEPPER
const int AGV_PIN_MOTL_ENABLE = 25;
const int AGV_PIN_MOTL_DIR = 26;
const int AGV_PIN_MOTL_STEP = 27;

// RIGHT STEPPER
const int AGV_PIN_MOTR_ENABLE = 14;
const int AGV_PIN_MOTR_DIR = 12;
const int AGV_PIN_MOTR_STEP = 13;


const int AGV_PIN_LED_R = 16; //0;
const int AGV_PIN_LED_G = 0; // 4;
const int AGV_PIN_LED_B = 4; // 16;


const int AGV_PIN_ROTARY_PINA = 18;
const int AGV_PIN_ROTARY_PINB = 19;
const int AGV_PIN_ROTARY_SW = 5;

#define ROTARY_INVERT_DIR false    // true or false



const int AGV_PIN_BUZZER = 17;

/***************************************************************/
/*****                 LCD Settings                     ********/
/***************************************************************/

#define LCD_NUM_COLS 16
#define LCD_NUM_ROWS  2

#define LCD_ADDRESS01 0x3F
#define LCD_ADDRESS02 0x27

#define LCD_I2C_ADDRESS LCD_ADDRESS02

#define LCD_NUMOFCOLS  16
#define LCD_NUMOFROWS 2

/***************************************************************/
/*****              Serial Communication                ********/
/***************************************************************/

#define SERIAL_BAUDRATE 115200


#endif