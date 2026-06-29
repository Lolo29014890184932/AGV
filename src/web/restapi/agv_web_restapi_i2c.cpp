#include "../../agv_web_server.h"
#include "agv_web_restapi_utils.h"
#include "agv_web_restapi_i2c.h"
#include "agv_i2cScanner.h"
#include "utils/agv_logging.h"

void __handleI2CGetRequest(AsyncWebServerRequest *request);

void agv_web_add_routes_i2c()
{
    String entryPoint = String(restAPIRootUrl) + "/agv/i2c/scan";
    server.on(entryPoint.c_str(), HTTP_GET, __handleI2CGetRequest);
}

void __handleI2CGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    logger::debug("RestAPI", "I2C: /agv/i2c/scan");

    // Perform I2C scan
    agv_i2c_scanForDevices();

    // Create JSON response
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    jsonData["devicesFound"] = i2cInfo.devicesFound;
    JsonArray jsonDevices = jsonData["devices"].to<JsonArray>();

    // Add each discovered device to response
    for (uint8_t i = 0; i < i2cInfo.devicesFound; i++)
    {
        uint8_t address = i2cInfo.i2cAddressList[i];
        JsonObject device = jsonDevices.add<JsonObject>();

        device["index"] = i + 1;
        device["address_dec"] = address;

        char hexAddr[5];
        sprintf(hexAddr, "0x%02X", address);
        device["address_hex"] = String(hexAddr);
        device["name"] = String("Device ") + String(i + 1);
    }

    String jsonResponse = JsonResponse::createDataResponse(jsonData);
    request->send(200, "application/json", jsonResponse);
}

