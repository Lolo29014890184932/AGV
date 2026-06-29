#include <Arduino.h>
#include <Wire.h>
#include <LittleFS.h>
#include "soc/rtc_wdt.h"

#include "agv_config.h"
#include "agv_globals.h"

#include "agv_web_server.h"
#include "agv_fs.h"
#include "agv_nvs.h"
#include "agv_tasks.h"
#include "agv_led.h"
#include "agv_esp32.h"
#include "agv_buzzer.h"
#include "agv_stepper.h"
#include "agv_lcdPageMng.h"
#include "agv_rotary.h"
#include "esp_task_wdt.h"
#include "agv_nvs.h"
#include "agv_pwm.h"
#include "agv_i2cScanner.h"
#include "agv_accuSense.h"
#include "agv_whereIsMyAGV.h"
#include "agv_wifi.h"
#include "agv_lineFollower.h"
#include "utils/agv_logging.h"
#include "agv_tof.h"


TimeOfLight tofSensor;

void init_fs();
void __doSystemResetIfWanted();

void setup()
{

  Serial.begin(SERIAL_BAUDRATE);

  logger::info("Main", "starting setup ...");

  // esp_task_wdt_init(10, true); // Setzt den WDT auf 10 Sekunden

  __doSystemResetIfWanted();

  agv_i2c_printDevices();

  tofSensor.begin();

  init_agv_namespace();


  init_fs();

  init_LCD();

  agv_initRotaryController();

  init_wifi();

  agv_init_web_server();

  agv_init_LedController();

  agv_initBuzzer();

  agv_initSteppers();

  // disableCore1WDT();
  // disableCore0WDT();

  agv_initPWM();

  agv_init_accuSense();

  agv_init_whereIsMyAGV();

  init_i2c_semaphore();

  agv_init_lineFollower();

  agv_startTasks();

  logger::info("Main", "setup done ...");

  // agv_nvs_printInfo();

  // agv_nvs_printNamespacesKeysAndValues();
}

void init_fs()
{
  // LittleFS initialisieren
  if (!LittleFS.begin(true))
  {
    logger::warning("Main", "LittleFS: Fehler beim Mounten ...");
    return;
  }
  else
    logger::info("Main", "LittleFS: LittleFS mounting OK ...");
}

void loop()
{
  rtc_wdt_feed();
  //Serial.println("*");
  delay(500);

  // Test ToF sensor every 2 seconds
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    TimeOfLightData data = tofSensor.readDistance();
    if (data.valid) {
      Serial.printf("Distance: %d mm\n", data.distance_mm);
    } else {
      Serial.println("Distance: invalid");
    }
    lastPrint = millis();
  }
}


void __doSystemResetIfWanted()
{

  logger::info("Main", "Reset: check if system reset....");

  const unsigned long pressDuration = 5000; // Dauer, die der Taster gedrückt gehalten werden muss (in Millisekunden)
  const unsigned long blinkInterval = 250;  // Intervall für die LED-Blinkfrequenz (250 ms für 2 Hz)

  pinMode(AGV_PIN_SYSTEM_RESET_BUTTON, INPUT_PULLUP); // Taster-Pin als Input mit Pull-Up
  pinMode(AGV_PIN_LED_R, OUTPUT);                   // LED-Pin als Output
  pinMode(AGV_PIN_LED_G, OUTPUT);                   // LED-Pin als Output
  pinMode(AGV_PIN_LED_B, OUTPUT);                   // LED-Pin als Output

  digitalWrite(AGV_PIN_LED_B, LOW);
  digitalWrite(AGV_PIN_LED_G, LOW);
  digitalWrite(AGV_PIN_LED_B, LOW);

  bool isBlinking = false;

  unsigned long startPressTime = millis();

  delay(300);

  bool isPressed = (digitalRead(AGV_PIN_SYSTEM_RESET_BUTTON) == LOW);


  bool ledStatus = false;
  // wait one second
  while (true)
  {

    isPressed = isPressed && (digitalRead(AGV_PIN_SYSTEM_RESET_BUTTON) == LOW);

    if (!isPressed)
    {
      break;
    }

    if ((millis() - startPressTime) > pressDuration)
    {
      logger::warning("Main", "Reset wird ausgeführt...");
      digitalWrite(AGV_PIN_LED_R, HIGH);

      agv_nvs.begin("agv");
      agv_nvs.resetNamespace();

      delay(3000);
      ESP.restart();
      break;
    }

    if(ledStatus)
       digitalWrite(AGV_PIN_LED_R, LOW);
    else
       digitalWrite(AGV_PIN_LED_R, HIGH);

    ledStatus = !ledStatus;

    delay(blinkInterval);

    // LED ausschalten, wenn der Taster nicht mehr gedrückt ist
    digitalWrite(AGV_PIN_LED_R, LOW);
  }

  logger::info("Main", "Reset: no system reset detected...");
}
