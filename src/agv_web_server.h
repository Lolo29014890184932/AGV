
#ifndef __AGV_WEB_H
	#define __AGV_WEB_H

#ifdef ESP32
  #include <WiFi.h>
  #include <AsyncTCP.h>
#else
  #include <ESP8266WiFi.h>
  #include <ESPAsyncTCP.h>
#endif
#include <ESPAsyncWebServer.h>


#define HTTP_STATUS_OK_200 200
#define HTTP_STATUS_CREATED_201 201
#define HTTP_STATUS_BAD_REQUEST_400 400
#define HTTP_STATUS_UNAUTHORIZED_401 401
#define HTTP_STATUS_FORBIDDEN_403 403
#define HTTP_STATUS_NOT_FOUND_404 404
#define HTTP_STATUS_METHOD_NOT_ALLOWED_405 405
#define HTTP_STATUS_INTERNAL_SERVER_ERROR_500 500
#define HTTP_STATUS_SERVICE_UNAVAILABLE_503 503



extern String restAPIRootUrl;
extern AsyncWebServer server;


void agv_init_web_server();


#endif