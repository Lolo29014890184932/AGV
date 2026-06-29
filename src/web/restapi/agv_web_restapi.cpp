#include <Arduino.h>

#include <ArduinoJson.h>

#include "../../agv_config.h"
#include "../../agv_globals.h"

#include "../../agv_web_server.h"

#include "agv_web_restapi.h"


#include "agv_web_restapi_buzzer.h"
#include "agv_web_restapi_info.h"
#include "agv_web_restapi_stepper.h"
#include "agv_web_restapi_pwm.h"
#include "agv_web_restapi_common.h"
#include "agv_web_restapi_wifi.h"
#include "agv_web_restapi_nve.h"
#include "agv_web_restapi_whereIsMyAGV.h"
#include "agv_web_restapi_led.h"
#include "agv_web_restapi_lineFollower.h"
#include "agv_web_restapi_i2c.h"
#include "agv_web_restapi_tof.h"


void agv_web_add_restAPIRoutes()
{
    agv_web_add_routes_info();
    agv_web_add_routes_buzzer();
    agv_web_add_routes_i2c();
    agv_web_add_routes_tof();
    agv_web_add_routes_stepper();
    agv_web_add_routes_pwm();
    agv_web_add_routes_common();
    agv_web_add_routes_wifi();
    agv_web_add_routes_nve();
    agv_web_add_routes_whereIsMyAGV();
    agv_web_add_routes_led();
    agv_web_add_routes_lineFollower();
}
