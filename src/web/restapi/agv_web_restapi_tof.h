#ifndef AGV_WEB_RESTAPI_TOF_H
#define AGV_WEB_RESTAPI_TOF_H

#include <Arduino.h>
#include "agv_tof.h" // TimeOfLight sensor class

void agv_web_add_routes_tof();

// internal handlers for enable
void __handleTofEnableGetRequest(AsyncWebServerRequest *request);
void __handleTofEnablePostRequest(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total);

// internal handler for info
void __handleTofInfoGetRequest(AsyncWebServerRequest *request);


#endif // AGV_WEB_RESTAPI_TOF_H