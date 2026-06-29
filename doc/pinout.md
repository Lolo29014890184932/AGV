## ESP32 DevKitC V4 - Pinout


|     ****     | **PWM Ch.** | **Timer** | **AGV Usage**  | ****Links**** | ****Rechts**** | **AGV Usage** | **PWM Ch.** | **Timer** |
|:------------:|:-----------:|:---------:|:--------------:|:-------------:|:--------------:|:-------------:|:-----------:|:---------:|
|              |     ---     |    ---    |      ---       |      3V3      |      GND       |      ---      |     ---     |    ---    |
|              |     ---     |    ---    |      ---       |      EN       |     GPIO23     |      ---      |      X      |     1     |
| Input Only!! |     ---     |    ---    |      ---       |    GPIO36     |     GPIO22     |    I2C SCL    |      X      |     1     |
| Input Only!! |     ---     |    ---    |      ---       |    GPIO39     |     GPIO01     |    I2C SDA    |             |     0     |
| Input Only!! |     ---     |    ---    |      ---       |    GPIO34     |     GPIO03     |    PWM-CH0    |             |     0     |
| Input Only!! |     ---     |    ---    |      ---       |    GPIO35     |     GPIO21     |    PWM-CH1    |      X      |     1     |
|              |      X      |           | ADC ACCU SENSE |    GPIO32     |      GND       |      ---      |     ---     |    ---    |
|              |      X      |           |   SWITCH S1    |    GPIO33     |     GPIO19     |  ROTARY_PINB  |      X      |     2     |
|              |      X      |     1     |    MOTL_EN     |    GPIO25     |     GPIO18     |  ROTARY_PINA  |      X      |     2     |
|              |      X      |     2     |    MOTL_DIR    |    GPIO26     |     GPIO05     |   ROTARY_SW   |      X      |     2     |
|              |      X      |     3     |   MOTL_STEP    |    GPIO27     |     GPIO17     |    BUZZER     |      X      |     3     |
|              |      X      |     0     |    MOTR_EN     |    GPIO14     |     GPIO16     |     LED_R     |      X      |     3     |
|              |      X      |     1     |    MOTR_DIR    |    GPIO12     |     GPIO04     |     LED_B     |      X      |     0     |
|              |     ---     |    ---    |      ---       |      GND      |     GPIO00     |     LED_G     |             |           |
|              |      X      |     0     |   MOTR_STEP    |    GPIO13     |     GPIO02     |               |      X      |     1     |
|              |             |           |                |     GPIO9     |     GPIO15     |               |      X      |     1     |
|              |             |           |                |    GPIO10     |     GPIO08     |               |             |           |
|              |             |           |                |    GPIO11     |     GPIO07     |               |             |           |
|              |     ---     |    ---    |      ---       |      5V       |     GPIO06     |               |             |           |





## PWM - Time, PIN Assignments: 


   * ESP32 Recommend only the following pins 2,4,12-19,21-23,25-27,32-33


| GPIO-Pin | LEDC-Kanal | Gruppe | Timer |                     |
|----------|------------|--------|-------|---------------------|
| GPIO 2   | 0          | 0      | 0     |                     |
| GPIO 2   | 1          | 0      | 0     |                     |
| GPIO 4   | 0          | 0      | 0     | AGV_PIN_LED_B       |
| GPIO 4   | 1          | 0      | 0     | AGV_PIN_LED_B       |
| GPIO 18  | 2          | 0      | 1     | AGV_PIN_ROTARY_PINA |
| GPIO 18  | 3          | 0      | 1     | AGV_PIN_ROTARY_PINA |
| GPIO 19  | 2          | 0      | 1     | AGV_PIN_ROTARY_PINB |
| GPIO 19  | 3          | 0      | 1     | AGV_PIN_ROTARY_PINB |
| GPIO 12  | 4          | 0      | 2     | AGV_PIN_MOTR_DIR    |
| GPIO 12  | 5          | 0      | 2     | AGV_PIN_MOTR_DIR    |
| GPIO 13  | 4          | 0      | 2     | AGV_PIN_MOTR_STEP   |
| GPIO 13  | 5          | 0      | 2     | AGV_PIN_MOTR_STEP   |
| GPIO 5   | 6          | 0      | 3     | AGV_PIN_ROTARY_SW   |
| GPIO 5   | 7          | 0      | 3     | AGV_PIN_ROTARY_SW   |
| GPIO 21  | 14         | 1      | 3     | i2c                 |
| GPIO 22  | 15         | 1      | 3     | i2c                 |
| GPIO 15  | 8          | 1      | 0     |                     |
| GPIO 15  | 9          | 1      | 0     |                     |
| GPIO 22  | 14         | 1      | 3     | i2c                 |
| GPIO 21  | 15         | 1      | 3     | i2c                 |
