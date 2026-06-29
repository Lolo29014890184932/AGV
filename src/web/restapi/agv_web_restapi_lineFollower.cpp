#include "agv_web_server.h"

#include "web/restapi/agv_web_restapi_lineFollower.h"
#include "web/restapi/agv_web_restapi_utils.h"
#include "agv_lineFollower.h"

#include "utils/agv_logging.h"


const String ENDPOINT_SENSORS = "/agv/linefollower/sensors";

const String ENDPOINT_SETTINGS = "/agv/linefollower/settings";
const String ENDPOINT_ENABLE = "/agv/linefollower/enable";
const String ENDPOINT_SAMPLE_DELTA_TIME = "/agv/linefollower/setSampleDeltaTime";
const String ENDPOINT_INFO = "/agv/linefollower/info";

void __handleLineFollowerSensors(AsyncWebServerRequest *request);
void __handleLineFollowerSettings(AsyncWebServerRequest *request);
void __handleLineFollowerEnable(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total);
void __handleLineFollowerSampleDeltaTime(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total);
void __handleLineFollowerInfo(AsyncWebServerRequest *request);

bool __isRequestValid(AsyncWebServerRequest *request);

void  agv_web_add_routes_lineFollower()
{
    String entryPoint_raw = String(restAPIRootUrl) + ENDPOINT_SENSORS;
    server.on(entryPoint_raw.c_str(), HTTP_GET, __handleLineFollowerSensors);

    String entryPoint_settings = String(restAPIRootUrl) + ENDPOINT_SETTINGS;
    server.on(entryPoint_settings.c_str(), HTTP_GET, __handleLineFollowerSettings);

    String entryPoint_enable = String(restAPIRootUrl) + ENDPOINT_ENABLE;
    server.on(entryPoint_enable.c_str(), HTTP_POST,
        [](AsyncWebServerRequest *request) { /* empty callback */ },
        NULL, __handleLineFollowerEnable);

    String entryPoint_sampleDeltaTime = String(restAPIRootUrl) + ENDPOINT_SAMPLE_DELTA_TIME;
    server.on(entryPoint_sampleDeltaTime.c_str(), HTTP_POST,
        [](AsyncWebServerRequest *request) { /* empty callback */ },
        NULL, __handleLineFollowerSampleDeltaTime);

    String entryPoint_info = String(restAPIRootUrl) + ENDPOINT_INFO;
    server.on(entryPoint_info.c_str(), HTTP_GET, __handleLineFollowerInfo);

    logger::info(__FILE__, "REST API routes added.");
}

void __handleLineFollowerSensors(AsyncWebServerRequest *request)
{
    logger::debug(__FILE__, "Requested: '" + ENDPOINT_SENSORS + "'");

    if (api_is_access_denied(request))
        return;

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["timestamp_ms"] = agv_lineFollowerControl.timestamp_ms;

    JsonArray sensors = jsonData["sensors"].to<JsonArray>();
    for(int i = 0; i < agv_lineFollowerControl.lengthData; i++)
    {
        sensors.add(agv_lineFollowerControl.data[i]);
    }
    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    logger::debug(__FILE__, "Response (json): '" + jsonResponse + "'");

    request->send(200, "application/json", jsonResponse);
}


void __handleLineFollowerEnable(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug(__FILE__, "Requested: '" + ENDPOINT_ENABLE + "'");

    if (!__isRequestValid(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return;

    const char *requiredKeys[] = {"enable"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return;

    if (!doc["enable"].is<bool>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400,
            "Invalid Value", "The 'enable' key must be of type bool.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    bool enable = doc["enable"].as<bool>();
    agv_lineFollower_enable(enable);

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["enabled"] = agv_lineFollower_isEnabled();
    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}


void __handleLineFollowerSampleDeltaTime(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total)
{
    logger::debug(__FILE__, "Requested: '" + ENDPOINT_SAMPLE_DELTA_TIME + "'");

    if (!__isRequestValid(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return;

    const char *requiredKeys[] = {"sampleDeltaTime"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return;

    if (!doc["sampleDeltaTime"].is<u_int>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400,
            "Invalid Value", "The 'sampleDeltaTime' key must be of type unsigned integer.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    uint32_t sampleDeltaTime = doc["sampleDeltaTime"].as<u_int>();
    agv_lineFollower_setSampleDeltaTime(sampleDeltaTime);

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["sampleDeltaTime"] = agv_lineFollower_getSampleDeltaTime();
    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

bool __isRequestValid(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return false;
    else if (api_content_no_json_type(request))
        return false;
    else if (api_content_length_zero(request))
        return false;

    return true;
}

void __handleLineFollowerSettings(AsyncWebServerRequest *request)
{
    logger::debug(__FILE__, "Requested: '" + ENDPOINT_SETTINGS + "'");

    if (api_is_access_denied(request))
        return;

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    jsonData["enabled"] = agv_lineFollower_isEnabled() ? true : false;
    jsonData["sampleDeltaTime"] = agv_lineFollower_getSampleDeltaTime();

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handleLineFollowerInfo(AsyncWebServerRequest *request)
{
    logger::debug(__FILE__, "Requested: '" + ENDPOINT_INFO + "'");

    if (api_is_access_denied(request))
        return;

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["name"] = "Line Follower";
    char hexAddr[5];
    sprintf(hexAddr, "0x%02X", agv_lineFollower_getI2CAddress());
    jsonData["i2c_address"] = String(hexAddr);
    jsonData["sensor_count"] = 5;

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}