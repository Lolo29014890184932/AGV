#ifndef __AGV_WEB_RESTAPI_UTILS_H
#define __AGV_WEB_RESTAPI_UTILS_H

#include <ArduinoJson.h>

class JsonResponse
{
public:
    static String createErrorResponse(int statusCode, const String &error, const String &message);
    static String createDataResponse(const JsonObject &data);
};

bool api_is_access_denied(AsyncWebServerRequest *request);

bool api_content_no_json_type(AsyncWebServerRequest *request);
bool api_content_length_zero(AsyncWebServerRequest *request);

bool api_parseJsonBodyOrFail(
    AsyncWebServerRequest *request,
    const uint8_t *data, size_t len, size_t total,
    JsonDocument &doc // <- außen bereitgestellt (RAM unter Kontrolle)
);

bool api_hasRequiredKey(AsyncWebServerRequest* request, JsonVariant doc, const char* requiredKeys[], size_t keyCount);


#endif // JSONRESPONSE_H