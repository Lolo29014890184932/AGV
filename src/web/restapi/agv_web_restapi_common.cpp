

#include "../../agv_web_server.h"
#include "agv_web_restapi_utils.h"
#include "agv_web_restapi_pwm.h"
#include "utils/agv_utils.h"
#include "agv_pwm.h"
#include "agv_led.h"
#include "agv_buzzer.h"

void __handleCommonRestart(AsyncWebServerRequest *request);
void __handleCommongIdentity_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleCommonPing(AsyncWebServerRequest *request);

void agv_web_add_routes_common()
{

    String entryPoint_identify = String(restAPIRootUrl) + "/agv/common/identify";
    server.on(entryPoint_identify.c_str(), HTTP_POST, 
            [](AsyncWebServerRequest* request) { /* empty callback */ }, 
            NULL, 
            __handleCommongIdentity_JsonPost);

    String entryPoint_restart = String(restAPIRootUrl) + "/agv/common/restart";
    server.on(entryPoint_restart.c_str(), HTTP_POST, __handleCommonRestart);

    String entryPoint_ping = String(restAPIRootUrl) + "/agv/common/ping";
    server.on(entryPoint_ping.c_str(), HTTP_GET, __handleCommonPing);

}


void __handleCommonPing(AsyncWebServerRequest *request)
{

    if (api_is_access_denied(request))
    {
        return;
    }
  
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: GET/agv/common/ping");

    jsonData["message"] = "pong";

   
    String jsonResponse = JsonResponse::createDataResponse(jsonData);   

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleCommongIdentity_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    if (api_is_access_denied(request))
        return;
    else if(api_content_no_json_type(request))
        return;
    else if(api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
          return; // Fehler wude schon gesendet; einfach aussteigen


    // proof list of keys
    const char* requiredKeys[] = {"mode"};
     size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    
    //***********************Werte aus JSON-Dokument auslesen  ********************************/ 


    // doc["mode"] darf nur die werte beep, flash oder beepFlash enthalten  
    String mode = doc["mode"].as<String>();
    if (mode != "beep" && mode != "flash" && mode != "beepFlash")
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'mode' key must be one of the following values: 'beep', 'flash', 'beepFlash'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;   
    }


    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: POST /agv/common/identify");
    Serial.print("Received mode: ");
    Serial.println(mode);

    if(mode == "beep" || mode == "beepFlash")
       agv_buzzerBeepNTimes(1000,1,5);

    if(mode == "flash" || mode == "beepFlash")
       agv_ledFlashNTimes(LED_COLOR_MAGENTA, 1, 5);

    jsonData["mode"] = mode;

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleCommonRestart(AsyncWebServerRequest *request)
{

    if (api_is_access_denied(request))
    {
        return;
    }

  
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: POST /agv/common/restart");

   
    String jsonResponse = JsonResponse::createDataResponse(jsonData);


    agv_ledFlashNTimes(LED_COLOR_RED, 2, 6);

    delay(3400);

    // Restart the ESP32
    ESP.restart();

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


