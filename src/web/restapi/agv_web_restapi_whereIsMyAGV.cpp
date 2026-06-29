

#include "../../agv_web_server.h"

#include "agv_web_restapi_buzzer.h"
#include "agv_web_restapi_utils.h"
#include "utils/agv_logging.h"
#include "agv_whereIsMyAGV.h"

void __handleWhereIsMyAGVEnable_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleWhereIsMyAGVSettings_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleWhereIsMyAGVStatus_JSONGet(AsyncWebServerRequest *request);



void  agv_web_add_routes_whereIsMyAGV()
{

    String entryPoint1 = String(restAPIRootUrl) + "/agv/whereIsMyAGV/enable";
    server.on(entryPoint1.c_str(),  HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleWhereIsMyAGVEnable_JSONPost);

    String entryPoint2 = String(restAPIRootUrl) + "/agv/whereIsMyAGV/settings";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleWhereIsMyAGVSettings_JSONPost);

    String entryPoint3 = String(restAPIRootUrl) + "/agv/whereIsMyAGV/status";
    server.on(entryPoint3.c_str(), HTTP_GET, __handleWhereIsMyAGVStatus_JSONGet);


}



void __handleWhereIsMyAGVStatus_JSONGet(AsyncWebServerRequest *request)
{
    logger::debug("RestAPI", "WhereIsMyAGV: /agv/whereIsMyAGV/status");

    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    jsonRespDataObj["enable"] = agv_whereIsMyAGV_isEnabled();
    jsonRespDataObj["group"] = agv_whereIsMyAGV_getGroup();
    jsonRespDataObj["secret"] = agv_whereIsMyAGV_getSecret();

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);

}

void __handleWhereIsMyAGVEnable_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "WhereIsMyAGV: /agv/whereIsMyAGV/enable");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // proof list of keys
    const char *requiredKeys[] = {"enable"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["enable"].is<bool>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'enable' key must be of type bool.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    bool enable = doc["enable"].as<bool>();

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden

    if (enable)
        agv_whereIsMyAGV_enable();
    else
        agv_whereIsMyAGV_disable();

    jsonRespDataObj["enable"] = agv_whereIsMyAGV_isEnabled();

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleWhereIsMyAGVSettings_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    Serial.println("RestApi url: /agv/whereIsMyAGV/settings");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // proof list of keys
    const char *requiredKeys[] = {"group","secret"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["group"].is<String>() || !doc["secret"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'group' key must be of type String and 'secret' must be of type String.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

   String group = doc["group"].as<String>();
   String secret = doc["secret"].as<String>();

   // group muss mind estens 3 Zeichen lang sein
   if (group.length() < 3)
   {
       String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'group' value must be at least 3 characters long.");
       request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
       return;
   }

    agv_whereIsMyAGV_updateGroup(group);
    agv_whereIsMyAGV_updateSecret(secret);

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
   jsonRespDataObj["group"] = agv_whereIsMyAGV_getGroup();
   jsonRespDataObj["secret"] = agv_whereIsMyAGV_getSecret();

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);

}
