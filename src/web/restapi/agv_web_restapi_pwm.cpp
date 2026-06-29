

#include "../../agv_web_server.h"
#include "agv_web_restapi_utils.h"
#include "agv_web_restapi_pwm.h"
#include "utils/agv_utils.h"
#include "utils/agv_logging.h"
#include "agv_pwm.h"

void __handlePwmChannelSetPosition_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handlePwmChannelSetLimits_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handlePwmChannelSetStartPosition_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handlePwmChannelSetFullSweepTime_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);

void __handlePwmEnable_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handlePwmSetActiveServos_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handlePwmSettings_JsonGet(AsyncWebServerRequest *request);

void agv_web_add_routes_pwm()
{

    // Serial.println("Adding REST API route: /agv/pwm/channel/setPosition");
    String entryPoint1 = String(restAPIRootUrl) + "/agv/pwm/channel/setPosition";
    server.on(entryPoint1.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmChannelSetPosition_JsonPost);

    // Serial.println("Adding REST API route: /agv/pwm/channel/setLimits");
    String entryPoint2 = String(restAPIRootUrl) + "/agv/pwm/channel/setLimits";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmChannelSetLimits_JsonPost);

    // Serial.println("Adding REST API route: /agv/pwm/enable");
    String entryPoint3 = String(restAPIRootUrl) + "/agv/pwm/enable";
    server.on(entryPoint3.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmEnable_JsonPost);

    // Serial.println("Adding REST API route: /agv/pwm/settings");
    String entryPoint4 = String(restAPIRootUrl) + "/agv/pwm/settings";
    server.on(entryPoint4.c_str(), HTTP_GET, __handlePwmSettings_JsonGet);

    // Serial.println("Adding REST API route: /agv/pwm/setActiveServos");
    String entryPoint5 = String(restAPIRootUrl) + "/agv/pwm/setActiveServos";
    server.on(entryPoint5.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmSetActiveServos_JsonPost);

    // Serial.println("Adding REST API route: /agv/pwm/channel/setStartPosition");
    String entryPoint6 = String(restAPIRootUrl) + "/agv/pwm/channel/setStartPosition";
    server.on(entryPoint6.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmChannelSetStartPosition_JsonPost);

    // Serial.println("Adding REST API route: /agv/pwm/channel/setFullSweepTime");
    String entryPoint7 = String(restAPIRootUrl) + "/agv/pwm/channel/setFullSweepTime";
    server.on(entryPoint7.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handlePwmChannelSetFullSweepTime_JsonPost);
}

void __handlePwmChannelSetFullSweepTime_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/channel/setFullSweepTime");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // prüfe ob sensors module enabled sind
    if (!agv_pwmIsEnabled())
    {
        String errorResponse = JsonResponse::createErrorResponse(403, "Forbidden", "The PWM module is not enabled. Enable it first before setting servo sweep time.");
        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return;
    }

    // proof list of keys
    const char *requiredKeys[] = {"channel", "fullSweepTime_ms"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    int channel = doc["channel"].as<int>();
    int fullSweepTime_ms = doc["fullSweepTime_ms"].as<int>();

    // channel must be in range
    if (channel < 0 || channel >= agv_pwmGetActiveServos())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'channel' value must be between 0 and " + String(agv_pwmGetActiveServos() - 1) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // fullSweepTime_ms must be positive
    if (fullSweepTime_ms < SERVO_MIN_FULL_SWEEP_TIME_MS || fullSweepTime_ms > SERVO_MAX_FULL_SWEEP_TIME_MS)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'fullSweepTime_ms' value must be between " + String(SERVO_MIN_FULL_SWEEP_TIME_MS) + " and " + String(SERVO_MAX_FULL_SWEEP_TIME_MS) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    agv_pwmSetFullSweepTime(channel, fullSweepTime_ms);
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["channel"] = channel;
    jsonData["fullSweepTime_ms"] = fullSweepTime_ms;
    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}



void __handlePwmChannelSetStartPosition_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/channel/setStartPosition");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // prüfe ob sensors module enabled sind
    if (!agv_pwmIsEnabled())
    {
        String errorResponse = JsonResponse::createErrorResponse(403, "Forbidden", "The PWM module is not enabled. Enable it first before setting servo positions.");
        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return;
    }

    // proof list of keys
    const char *requiredKeys[] = {"channel", "startPos"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    int channel = doc["channel"].as<int>();
    int startPos = doc["startPos"].as<int>();

    // channel must be in range
    if (channel < 0 || channel >= agv_pwmGetActiveServos())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'channel' value must be between 0 and " + String(agv_pwmGetActiveServos() - 1) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // position must be in range
    if (startPos < agv_pwmGetMinLimit(channel) || startPos > agv_pwmGetMaxLimit(channel))
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'startPos' value must be between " + String(agv_pwmGetMinLimit(channel)) + " and " + String(agv_pwmGetMaxLimit(channel)) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    agv_pwmSetStartPosition(channel, startPos);
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["channel"] = channel;
    jsonData["startPos"] = startPos;
    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}



void __handlePwmChannelSetLimits_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/channel/setLimits");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // prüfe ob sensors module enabled sind
    if (!agv_pwmIsEnabled())
    {
        String errorResponse = JsonResponse::createErrorResponse(403, "Forbidden", "The PWM module is not enabled. Enable it first before setting servo limits.");
        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return;
    }

    // proof list of keys
    const char *requiredKeys[] = {"channel", "min", "max"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    int channel = doc["channel"].as<int>();
    int min = doc["min"].as<int>();
    int max = doc["max"].as<int>();

    // channel must be in range
    if (channel < 0 || channel >= agv_pwmGetActiveServos())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'channel' value must be between 0 and " + String(agv_pwmGetActiveServos() - 1) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // min must be in range
    if (min < SERVO_MIN_LIMIT || min > SERVO_MAX_LIMIT)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'min' value must be between " + String(SERVO_MIN_LIMIT) + " and " + String(SERVO_MAX_LIMIT) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // max must be in range
    if (max < SERVO_MIN_LIMIT || max > SERVO_MAX_LIMIT)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'max' value must be between " + String(SERVO_MIN_LIMIT) + " and " + String(SERVO_MAX_LIMIT) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // min must be less than max
    if (min >= max)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'min' value must be less than the 'max' value.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int oldStartPos = agv_pwmGetStartPosition(channel);

    // put sart position in range of new min/max
    agv_pwmSetLimits(channel, min, max);
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();


    jsonData["channel"] = channel;
    jsonData["min"] = min;
    jsonData["max"] = max;
    jsonData["startPos"] = agv_pwmGetStartPosition(channel);
    jsonData["coerced_startPos"] = oldStartPos != agv_pwmGetStartPosition(channel);

    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handlePwmSetActiveServos_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    Serial.println("RestApi url: /agv/pwm/setActiveServos");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // prüfe ob sensors module enabled sind
    if (!agv_pwmIsEnabled())
    {
        String errorResponse = JsonResponse::createErrorResponse(403, "Forbidden", "The PWM module is not enabled. Enable it first before setting active servos.");
        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return;
    }

    // proof list of keys
    const char *requiredKeys[] = {"activeServos"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // activeServos, must be of type array
    if (!doc["activeServos"].is<int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'activeServos' key must be of type integer.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int activeServosCount = doc["activeServos"].as<int>();

    // must be in rang SERVO_MIN_CHANNELS..SERVO_MAX_CHANNELS
    if (activeServosCount < SERVO_MIN_CHANNELS || activeServosCount > SERVO_MAX_CHANNELS)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'activeServos' size must be between " + String(SERVO_MIN_CHANNELS) + " and " + String(SERVO_MAX_CHANNELS) + ".");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    // JSON-Antwort senden
    agv_pwmSetActiveServos(activeServosCount);
    // return current active servos
    jsonData["activeServos"] = agv_pwmGetActiveServos();
    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handlePwmSettings_JsonGet(AsyncWebServerRequest *request)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/settings");

    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // Fülle das JSON-Dokument mit den PWM-Einstellungen
    jsonData["enabled"] = agv_pwmIsEnabled() == 1 ? true : false;
    jsonData["activeServos"] = agv_pwmGetActiveServos();
    jsonData["maxServos"] = SERVO_MAX_CHANNELS;

    // key defaults with all servo default values
    jsonData["servoDefaults"]["min"] = SERVO_DEFAULT_MIN;
    jsonData["servoDefaults"]["max"] = SERVO_DEFAULT_MAX;
    jsonData["servoDefaults"]["startPos"] = SERVO_DEFAULT_START_POS;
    jsonData["servoDefaults"]["fullSweepTime_ms"] = SERVO_DEFAULT_FULL_SWEEP_TIME;


    jsonData["limits"]["minPos"] = SERVO_MIN_LIMIT;
    jsonData["limits"]["maxPos"] = SERVO_MAX_LIMIT;
    jsonData["limits"]["min_fullSweepTime_ms"] = 1;
    jsonData["limits"]["max_fullSweepTime_ms"] = SERVO_MAX_FULL_SWEEP_TIME_MS;


    JsonArray servoArray = jsonData["servos"].to<JsonArray>();
    for (int i = 0; i < agv_pwmGetActiveServos(); i++)
    {
        JsonObject servoObj = servoArray.add<JsonObject>();
        servoObj["channel"] = i;
        servoObj["min"] = agv_pwmGetMinLimit(i);
        servoObj["max"] = agv_pwmGetMaxLimit(i);
        servoObj["startPos"] = agv_pwmGetStartPosition(i);
        servoObj["currentPos"] = agv_pwmGetCurrentPosition(i);
        servoObj["fullSweepTime_ms"] = agv_pwmGetFullSweepTime(i);
    }

    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handlePwmEnable_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/enable");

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

    // enable must be of type bool
    if (!doc["enable"].is<bool>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'enable' key must be of type bool.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // enable auslesen
    bool enable = doc["enable"].as<bool>();

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    agv_pwmEnable(enable);

    // return true/false status of enabled
    jsonData["enabled"] = agv_pwmIsEnabled() == 1 ? true : false;

    // JSON-Antwort senden
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handlePwmChannelSetPosition_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug("RestAPI", "PWM: /agv/pwm/channel/setPosition");

    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // prüfe ob sensors module enabled sind
    if (!agv_pwmIsEnabled())
    {
        String errorResponse = JsonResponse::createErrorResponse(403, "Forbidden", "The PWM module is not enabled. Enable it first before setting active servos.");
        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return;
    }

    // proof list of keys
    const char *requiredKeys[] = {"channel", "newPosition"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // channel and newPosition, must be of type int
    if (!doc["channel"].is<int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'channel' key must be of type int.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    if (!doc["newPosition"].is<int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'newPosition' key must be of type int.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // channel und newPosition auslesen
    int channel = doc["channel"].as<int>();
    double newPosition = doc["newPosition"].as<int>();

    // channel must be betwenn 0 and (SERVO_MAX_CHANNELS-1)
    if (channel < 0 || channel >= agv_pwmGetActiveServos())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'channel' value is out of range.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // newPosition must be between 0 and 180
    if (newPosition < 0 || newPosition > 180)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'newPosition' value is out of range.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    // korrigiere newPosition, falls ausserhalb der min/max Werte

    int correctedNewPosition = MIN(MAX(agv_pwmGetMinLimit(channel), newPosition), agv_pwmGetMaxLimit(channel));

    agv_pwmSetPosition(channel, correctedNewPosition);



    // Daten dem JSON-Dokument hinzufügen
    jsonData["channel"] = channel;
    jsonData["newPosition"] = correctedNewPosition;
    jsonData["coerced"] = !(correctedNewPosition == newPosition);

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}
