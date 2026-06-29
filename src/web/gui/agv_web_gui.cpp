
#include <Arduino.h>
#include <LittleFS.h>

#include <ArduinoJson.h>

#include "../../agv_config.h"
#include "../../agv_web_server.h"

void agv_web_add_webgui()
{

        server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/index.html", "text/html"); });

        server.on("/motion", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/motion.html", "text/html"); });

        server.on("/joystick", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/joystick.html", "text/html"); });

        server.on("/settings", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.html", "text/html"); });

        server.on("/settings.wifi", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.wifi.html", "text/html"); });

        server.on("/settings.qr", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.qr.html", "text/html"); });

        server.on("/settings.pwm", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.pwm.html", "text/html"); });

        server.on("/settings.nve", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.nve.html", "text/html"); });

        server.on("/settings.esp32", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.esp32.html", "text/html"); });

        server.on("/settings.i2c", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.i2c.html", "text/html"); });

        server.on("/settings.sensors", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.sensors.html", "text/html"); });

        server.on("/settings.partitions", HTTP_GET, [](AsyncWebServerRequest *request)
                  { request->send(LittleFS, "/web/settings.partitions.html", "text/html"); });

}
