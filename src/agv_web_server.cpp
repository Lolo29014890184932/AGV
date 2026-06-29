#include <Arduino.h>
#include <LittleFS.h>

#include "agv_globals.h"
#include "agv_config.h"

#include "agv_web_server.h"
#include "web/restapi/agv_web_restapi.h"
#include "web/gui/agv_web_gui.h"

String restAPIRootUrl("/api");

AsyncWebServer server(80);

void notFound(AsyncWebServerRequest *request)
{
  request->send(404, "text/plain", "Not found");
}

void agv_init_web_server()
{

  // funktioniert nicht !!!!!!!!!!!!!!!!!!! mbedtls_md5_starts kann nicht gelinkt werden
  // brx, 2024-05-26, Funktioniert nur wenn man das GitHub-Rep direkt verwendet,
  //                  dort wurde der Fehler behoben.
  // platformio.ini:  https://github.com/me-no-dev/ESPAsyncWebServer.git

  // server.serveStatic("/assets/css/tabler.min.css", LittleFS, "/assets/css/tabler.min.css.gz")
  //     .setCacheControl("max-age=86400")

server.on("/assets/css/tabler.min.css", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse(LittleFS, "/assets/css/tabler.min.css.gz", "text/css");
    response->addHeader("Content-Encoding", "gzip");
    response->addHeader("Cache-Control", "max-age=86400");
    request->send(response);
});


server.on("/assets/js/tabler.min.js", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse(LittleFS, "/assets/js/tabler.min.js.gz", "application/javascript");
    response->addHeader("Content-Encoding", "gzip");
    response->addHeader("Cache-Control", "max-age=86400");
    request->send(response);
});

server.on("/assets/js/jquery-3.7.1.min.js", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse(LittleFS, "/assets/js/jquery-3.7.1.min.js.gz", "application/javascript");
    response->addHeader("Content-Encoding", "gzip");
    response->addHeader("Cache-Control", "max-age=86400");
    request->send(response);
});

server.on("/assets/js/qrcode.min.js", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse(LittleFS, "/assets/js/qrcode.min.js.gz", "application/javascript");
    response->addHeader("Content-Encoding", "gzip");
    response->addHeader("Cache-Control", "max-age=86400");
    request->send(response);
});

  // server.serveStatic("/assets/js/tabler.min.js", LittleFS, "/assets/js/tabler.min.js.gz").setCacheControl("max-age=86400");
  // server.serveStatic("/assets/js/jquery-3.7.1.min.js", LittleFS, "/assets/js/jquery-3.7.1.min.js.gz").setCacheControl("max-age=86400");
  // server.serveStatic("/assets/js/qrcode.min.js", LittleFS, "/assets/js/qrcode.min.js.gz").setCacheControl("max-age=86400");

  server.serveStatic("/assets/", LittleFS, "/assets/")
      .setCacheControl("max-age=2");
  ;

  server.onNotFound(notFound);

  agv_web_add_restAPIRoutes();

  agv_web_add_webgui();

  server.begin();
}