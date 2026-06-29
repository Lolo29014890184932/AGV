#include "../../agv_web_server.h"
#include "agv_web_restapi_utils.h"
#include "agv_web_restapi_tof.h"
#include "agv_tof.h"
#include "utils/agv_logging.h"

// external sensor instance declared in main.cpp
extern TimeOfLight tofSensor;

void __handleTofGetRequest(AsyncWebServerRequest *request);

void agv_web_add_routes_tof()
{
    String base = String(restAPIRootUrl) + "/agv/tof";

    String entryPointDist = base + "/distance";
    server.on(entryPointDist.c_str(), HTTP_GET, __handleTofGetRequest);

    String entryPointEnable = base + "/enable";
    server.on(entryPointEnable.c_str(), HTTP_GET, __handleTofEnableGetRequest);
    server.on(entryPointEnable.c_str(), HTTP_POST,
              [](AsyncWebServerRequest *request) {},
              NULL, __handleTofEnablePostRequest);

    String entryPointInfo = base + "/info";
    server.on(entryPointInfo.c_str(), HTTP_GET, __handleTofInfoGetRequest);
}

void __handleTofGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    logger::debug("RestAPI", "ToF: /agv/tof/distance");

    TimeOfLightData data = tofSensor.readDistance();

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    if (data.valid)
    {
        jsonData["distance_mm"] = data.distance_mm;
        jsonData["timestamp_ms"] = data.timestamp_ms;
        jsonData["enabled"] = tofSensor.isEnabled();
        jsonData["status"] = "ok";
    }
    else
    {
        jsonData["distance_mm"] = nullptr;
        jsonData["enabled"] = tofSensor.isEnabled();
        jsonData["status"] = "error";
    }

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(200, "application/json", jsonResponse);
}


void __handleTofEnableGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    logger::debug("RestAPI", "ToF: /agv/tof/enable GET");

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["enabled"] = tofSensor.isEnabled();

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(200, "application/json", jsonResponse);
}

void __handleTofEnablePostRequest(AsyncWebServerRequest *request,
    uint8_t *data, size_t len, size_t index, size_t total)
{
    if (!api_is_access_denied(request))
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
        String err = JsonResponse::createErrorResponse(400, "Invalid Value",
            "The 'enable' key must be of type bool.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", err);
        return;
    }

    bool en = doc["enable"].as<bool>();
    tofSensor.setEnabled(en);

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["enabled"] = tofSensor.isEnabled();

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(HTTP_STATUS_OK_200, "application/json", jsonResponse);
}

void __handleTofInfoGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    logger::debug("RestAPI", "ToF: /agv/tof/info GET");

    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();
    jsonData["name"] = "ToF Distance";
    char hexAddr[5];
    sprintf(hexAddr, "0x%02X", tofSensor.getI2CAddress());
    jsonData["i2c_address"] = String(hexAddr);
    jsonData["type"] = "VL53L0X";

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(200, "application/json", jsonResponse);
}