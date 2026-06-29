

#include "../../agv_web_server.h"

#include "agv_web_restapi_buzzer.h"
#include "agv_web_restapi_utils.h"
#include "agv_buzzer.h"

void __handleBuzzerOff_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleBuzzerOn_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleBuzzerBeepOnce_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleBuzzerBeepInifinite_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleBuzzerBeepNTimes_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);

void  agv_web_add_routes_buzzer()
{

    String entryPoint1 = String(restAPIRootUrl) + "/agv/buzzer/off";
    server.on(entryPoint1.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleBuzzerOff_JSONPost);

    String entryPoint2 = String(restAPIRootUrl) + "/agv/buzzer/on";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleBuzzerOn_JSONPost);

    String entryPoint3 = String(restAPIRootUrl) + "/agv/buzzer/beepOnce";
    server.on(entryPoint3.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleBuzzerBeepOnce_JSONPost);

    String entryPoint4 = String(restAPIRootUrl) + "/agv/buzzer/beepInifinite";
    server.on(entryPoint4.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleBuzzerBeepInifinite_JSONPost);

    String entryPoint5 = String(restAPIRootUrl) + "/agv/buzzer/beepNTimes";
    server.on(entryPoint5.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleBuzzerBeepNTimes_JSONPost);

}


void __handleBuzzerBeepNTimes_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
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
    const char *requiredKeys[] = {"toneFrequency_Hz","beepFrequency_Hz","numOfBeeps"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["toneFrequency_Hz"].is<int>() || !doc["beepFrequency_Hz"].is<double>() || !doc["numOfBeeps"].is<int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' key must be of type int, 'beepFrequency_Hz' must be of type double, and 'numOfBeeps' must be of type int.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int toneFrequency_Hz = doc["toneFrequency_Hz"].as<int>();
    double beepFrequency_Hz = doc["beepFrequency_Hz"].as<double>();
    int numOfBeeps = doc["numOfBeeps"].as<int>();

    // Prüfe den gültigen Bereich
    if (toneFrequency_Hz < BUZZER_MIN_FREQUENCY || toneFrequency_Hz > BUZZER_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' value must be between "+String(BUZZER_MIN_FREQUENCY)+" and "+String(BUZZER_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    if (beepFrequency_Hz < BUZZER_MIN_BEEP_FREQUENCY || beepFrequency_Hz > BUZZER_MAX_BEEP_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'beepFrequency_Hz' value must be between "+String(BUZZER_MIN_BEEP_FREQUENCY)+" and "+String(BUZZER_MAX_BEEP_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // numOfBeeps must be a pos value
    if (numOfBeeps <= 0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'numOfBeeps' value must be a positive integer.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/buzzer/beepNTimes");

    agv_buzzerBeepNTimes((unsigned int)toneFrequency_Hz, beepFrequency_Hz, (unsigned int)numOfBeeps);

    jsonRespDataObj["toneFrequency_Hz"] = toneFrequency_Hz;
    jsonRespDataObj["beepFrequency_Hz"] = beepFrequency_Hz;
    jsonRespDataObj["numOfBeeps"] = numOfBeeps;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleBuzzerBeepInifinite_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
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
    const char *requiredKeys[] = {"toneFrequency_Hz","beepFrequency_Hz"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["toneFrequency_Hz"].is<int>() || !doc["beepFrequency_Hz"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' key must be of type int and 'beepFrequency_Hz' must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int toneFrequency_Hz = doc["toneFrequency_Hz"].as<int>();
    double beepFrequency_Hz = doc["beepFrequency_Hz"].as<double>();
    // Prüfe den gültigen Bereich
    if (toneFrequency_Hz < BUZZER_MIN_FREQUENCY || toneFrequency_Hz > BUZZER_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' value must be between "+String(BUZZER_MIN_FREQUENCY)+" and "+String(BUZZER_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    // beepFrequency_Hz must be in range BUZZER_MAX_BEEP_FREQUENCY and BUZZER_MIN_BEEP_FREQUENCY
    if (beepFrequency_Hz < BUZZER_MIN_BEEP_FREQUENCY || beepFrequency_Hz > BUZZER_MAX_BEEP_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'beepFrequency_Hz' value must be between "+String(BUZZER_MIN_BEEP_FREQUENCY)+" and "+String(BUZZER_MAX_BEEP_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/buzzer/beepInifinite");

    agv_buzzerBeepInfinite((unsigned int)toneFrequency_Hz, beepFrequency_Hz);

    jsonRespDataObj["toneFrequency_Hz"] = toneFrequency_Hz;
    jsonRespDataObj["beepFrequency_Hz"] = beepFrequency_Hz;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);

}


void __handleBuzzerBeepOnce_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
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
    const char *requiredKeys[] = {"toneFrequency_Hz","duration_ms"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["toneFrequency_Hz"].is<int>() || !doc["duration_ms"].is<long>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' key must be of type int and 'duration_ms' must be of type long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int toneFrequency_Hz = doc["toneFrequency_Hz"].as<int>();
    long duration_ms = doc["duration_ms"].as<long>();

    // Prüfe den gültigen Bereich
    if (toneFrequency_Hz < BUZZER_MIN_FREQUENCY || toneFrequency_Hz > BUZZER_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' value must be between "+String(BUZZER_MIN_FREQUENCY)+" and "+String(BUZZER_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // duration_ms must be positive
    if (duration_ms <= 0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'duration_ms' value must be a positive long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/buzzer/beepOnce");

    agv_buzzerBeepOnce((unsigned int)toneFrequency_Hz, (unsigned long)duration_ms);

    jsonRespDataObj["toneFrequency_Hz"] = toneFrequency_Hz;
    jsonRespDataObj["duration_ms"] = duration_ms;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleBuzzerOn_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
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
    const char *requiredKeys[] = {"toneFrequency_Hz"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["toneFrequency_Hz"].is<int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' key must be of type int.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int toneFrequency_Hz = doc["toneFrequency_Hz"].as<int>();

    // Prüfe den gültigen Bereich
    if (toneFrequency_Hz < BUZZER_MIN_FREQUENCY || toneFrequency_Hz > BUZZER_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'toneFrequency_Hz' value must be between "+String(BUZZER_MIN_FREQUENCY)+" and "+String(BUZZER_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/buzzer/on");

    agv_buzzerOn(toneFrequency_Hz);

    jsonRespDataObj["toneFrequency_Hz"] = toneFrequency_Hz;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleBuzzerOff_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {

    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/buzzer/off");

    agv_buzzerOff();

    jsonRespDataObj["status"] = "off";

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

